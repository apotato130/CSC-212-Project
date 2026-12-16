#include "../sorted_index.h"
#include "../trie.h"

#include <cstddef>
#include <iostream>
#include <string_view>
#include <vector>

int main() {
    const std::vector<Song> catalog{
        {30, "CSC Song Reprise", "Joel"},
        {20, "CSC Song", "Joel"},
        {10, "csc song", "JOEL"},
        {40, "Midnight Rain", "Echo Lane"},
        {50, "Midnight Drive", "Luna Park"},
        {60, "Midnight", "Luna Park"},
    };

    const std::string_view prefixes[]{
        "", "CSC", "cSc Song", "midnight", "Midnight ", "jo", "LUNA", "unknown"
    };

    for (bool searchArtist : {false, true}) {
        Trie trie;
        for (const Song& song : catalog) {
            trie.insert(searchArtist ? song.artist : song.title, song.id);
        }
        const SortedIndex sorted(catalog, searchArtist);

        for (const auto prefix : prefixes) {
            for (std::size_t limit : {0, 1, 2, 10}) {
                if (trie.autocomplete(prefix, limit) != sorted.autocomplete(prefix, limit)) {
                    std::cerr << "Mismatch for " << (searchArtist ? "artist" : "title")
                              << " prefix '" << prefix << "' at limit " << limit << '\n';
                    return 1;
                }
            }
        }
    }

    std::cout << "Sorted index and trie agree on all 64 checks.\n";
}