#include "song.h"
#include "trie.h"

#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    const Song catalog[]{
        {100810572, "CSC Song", "Joel"},
        {100810573, "CSC Song", "Joel"},
        {100810574, "CSC Song Reprise", "Joel"},
        {100810575, "Midnight Drive", "Luna Park"},
        {100810576, "Midnight Rain", "Echo Lane"},
        {100810577, "First Light", "Luna Park"},
    };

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
        const std::string_view prefix(query);
        const auto results = index.autocomplete(searchArtist ? prefix.substr(2) : prefix,
                                                resultLimit);

        if (results.empty()) {
            std::cout << "No matches.\n";
        }
        for (int id : results) {
            const Song& song = *songs.at(id);
            std::cout << song.title << " by " << song.artist << " [ID " << song.id << "]\n";
        }
    }
}