#ifndef MELODEX_SORTED_INDEX_H
#define MELODEX_SORTED_INDEX_H

#include "fuzzy.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class SortedIndex {
public:
    SortedIndex(const std::vector<Song>& catalog, bool searchArtist) {
        entries.reserve(catalog.size());
        for (const Song& song : catalog) {
            const std::string& name = searchArtist ? song.artist : song.title;
            if (!name.empty()) {
                entries.push_back({normalize(name), song.id});
            }
        }

        std::stable_sort(entries.begin(), entries.end(),
                         [](const Entry& left, const Entry& right) {
                             return keyLess(left.key, right.key);
                         });
    }

    std::vector<int> autocomplete(std::string_view prefix, std::size_t limit) const {
        if (prefix.empty() || limit == 0) {
            return {};
        }

        const std::string key = normalize(prefix);
        auto entry = std::lower_bound(entries.begin(), entries.end(), key,
                                     [](const Entry& item, const std::string& target) {
                                         return keyLess(item.key, target);
                                     });

        std::vector<int> results;
        while (entry != entries.end() && results.size() < limit &&
               entry->key.compare(0, key.size(), key) == 0) {
            results.push_back(entry->id);
            ++entry;
        }
        return results;
    }

private:
    struct Entry {
        std::string key;
        int id;
    };

    static std::string normalize(std::string_view text) {
        std::string key(text);
        for (char& character : key) {
            character = fuzzy::foldAscii(character);
        }
        return key;
    }

    static bool keyLess(std::string_view left, std::string_view right) {
        // Match the trie’s std::map<char, ...> traversal order.
        return std::lexicographical_compare(
            left.begin(), left.end(), right.begin(), right.end(),
            [](char a, char b) { return a < b; });
    }

    std::vector<Entry> entries;
};

#endif