#include "catalog.h"
#include "fuzzy.h"
#include "trie.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <unordered_map>

int main(int argc, char* argv[]) {
    try {
        const auto catalog = loadCatalog(argc > 1 ? argv[1] : "data/songs.txt");
        Trie titles;
        Trie artists;
        std::unordered_map<int, const Song*> songs;
        for (const Song& song : catalog) {
            titles.insert(song.title, song.id);
            artists.insert(song.artist, song.id);
            songs.emplace(song.id, &song);
        }

        httplib::Server server;
        if (!server.set_mount_point("/", "web")) {
            std::cerr << "Run from the repository root to load web/index.html.\n";
            return 1;
        }

        server.Get("/api/search", [&](const httplib::Request& request,
                                      httplib::Response& response) {
            const auto query = request.get_param_value("q");
            const auto field = request.has_param("field")
                ? request.get_param_value("field") : "title";
            if ((field != "title" && field != "artist") || query.size() > 200) {
                response.status = 400;
                response.set_content(
                    R"({"error":"Use title or artist and a query of at most 200 bytes."})",
                    "application/json");
                return;
            }

            const bool searchArtist = field == "artist";
            const Trie& index = searchArtist ? artists : titles;
            constexpr std::size_t limit = 10;
            auto ids = index.autocomplete(query, limit);
            std::string match = "prefix";
            if (ids.empty()) {
                ids = fuzzy::search(catalog, query, searchArtist, limit);
                match = ids.empty() ? "none" : "fuzzy";
            }

            auto results = nlohmann::json::array();
            for (int id : ids) {
                const auto& song = *songs.at(id);
                results.push_back({{"id", id}, {"title", song.title}, {"artist", song.artist}});
            }
            const nlohmann::json body{{"match", match}, {"results", results}};
            response.set_content(
                body.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace),
                "application/json");
        });

        std::cout << "Melodex at http://127.0.0.1:3000/\n";
        if (!server.listen("127.0.0.1", 3000)) {
            std::cerr << "Could not listen on port 3000.\n";
            return 1;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}