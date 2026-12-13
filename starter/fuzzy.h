#ifndef MELODEX_FUZZY_H
#define MELODEX_FUZZY_H

#include "song.h"

#include <algorithm>
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

namespace fuzzy {

inline char foldAscii(char character) {
    return character >= 'A' && character <= 'Z'
        ? static_cast<char>(character - 'A' + 'a')
        : character;
}

// Optimal string alignment distance counts adjacent swaps as one edit.
inline std::size_t distance(std::string_view left, std::string_view right) {
    std::vector<std::vector<std::size_t>> edits(
        left.size() + 1, std::vector<std::size_t>(right.size() + 1));

    for (std::size_t i = 0; i <= left.size(); ++i) {
        edits[i][0] = i;
    }
    for (std::size_t j = 0; j <= right.size(); ++j) {
        edits[0][j] = j;
    }

    for (std::size_t i = 1; i <= left.size(); ++i) {
        for (std::size_t j = 1; j <= right.size(); ++j) {
            const char a = foldAscii(left[i - 1]);
            const char b = foldAscii(right[j - 1]);
            edits[i][j] = std::min({
                edits[i - 1][j] + 1,
                edits[i][j - 1] + 1,
                edits[i - 1][j - 1] + (a != b)
            });

            if (i > 1 && j > 1 &&
                a == foldAscii(right[j - 2]) &&
                b == foldAscii(left[i - 2])) {
                edits[i][j] = std::min(edits[i][j], edits[i - 2][j - 2] + 1);
            }
        }
    }

    return edits.back().back();
}

inline std::vector<int> search(const std::vector<Song>& catalog,
                               std::string_view query, bool searchArtist,
                               std::size_t limit) {
    if (query.size() < 3 || limit == 0) {
        return {};
    }

    const std::size_t maxEdits = query.size() < 6 ? 1 : 2;
    std::vector<std::pair<std::size_t, int>> matches;

    for (const Song& song : catalog) {
        const std::string& name = searchArtist ? song.artist : song.title;
        if (name.size() > query.size() + maxEdits ||
            query.size() > name.size() + maxEdits) {
            continue;
        }

        const std::size_t score = distance(query, name);
        if (score <= maxEdits) {
            matches.emplace_back(score, song.id);
        }
    }

    std::sort(matches.begin(), matches.end());
    std::vector<int> results;
    const std::size_t count = std::min(limit, matches.size());
    for (std::size_t i = 0; i < count; ++i) {
        results.push_back(matches[i].second);
    }
    return results;
}

}

#endif