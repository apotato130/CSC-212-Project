#include "catalog.h"
#include "trie.h"
#include "fuzzy.h"
#include <iostream>
#include <string>
#include <unordered_map>

int main(int argc, char* argv[]) {
    const std::string catalogPath = argc > 1 ? argv[1] : "data/songs.txt";
    std::vector<Song> catalog;
    try {
        catalog = loadCatalog(catalogPath);
    } catch (const std::runtime_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    Trie titles;
    Trie artists;
    std::unordered_map<int, const Song*> songs;
    for (const Song& song : catalog) {
        songs.emplace(song.id, &song);
        titles.insert(song.title, song.id);
        artists.insert(song.artist, song.id);
    }

    std::cout << "Melodex song search\n"
              << "Enter a title prefix or type a: followed by an artist prefix.\n"
              << "Submit an empty line to exit.\n";

    constexpr std::size_t resultLimit = 10;
    std::string query;
    while (std::cout << "> " && std::getline(std::cin, query) && !query.empty()) {
        const bool searchArtist = query.compare(0, 2, "a:") == 0;
        const Trie& index = searchArtist ? artists : titles;
                std::string_view prefix(query);
        if (searchArtist) {
            prefix.remove_prefix(2);
        }

        
        
        auto results = index.autocomplete(prefix, resultLimit);
        if (results.empty()) {
            results = fuzzy::search(catalog, prefix, searchArtist, resultLimit);
            if (!results.empty()) {
                std::cout << "Possible matches:\n";
            }
        }

        if (results.empty()) {
            std::cout << "No matches.\n";
        }

        for (int id : results) {
            const Song& song = *songs.at(id);
            std::cout << song.title << " by " << song.artist << " [ID " << song.id << "]\n";
        }
    }
}