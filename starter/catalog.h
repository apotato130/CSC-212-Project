#ifndef MELODEX_CATALOG_H
#define MELODEX_CATALOG_H

#include "song.h"

#include <charconv>
#include <fstream>
#include <stdexcept>
#include <unordered_set>
#include <vector>

inline std::vector<Song> loadCatalog(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open catalog: " + path);
    }

    std::vector<Song> songs;
    std::unordered_set<int> ids;
    std::size_t lineNumber = 0;
    for (std::string line; std::getline(file, line);) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        const auto first = line.find('|');
        const auto second = line.find('|', first == std::string::npos ? first : first + 1);
        const auto location = path + ":" + std::to_string(lineNumber);
        if (first == std::string::npos || second == std::string::npos ||
            second == first + 1 || second + 1 == line.size() ||
            line.find('|', second + 1) != std::string::npos) {
            throw std::runtime_error(location + ": expected id|title|artist");
        }

        int id = 0;
        const char* end = line.data() + first;
        const auto parsed = std::from_chars(line.data(), end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end || id <= 0) {
            throw std::runtime_error(location + ": expected a positive integer song ID");
        }
        if (!ids.insert(id).second) {
            throw std::runtime_error(location + ": duplicate song ID");
        }

        songs.push_back({id, line.substr(first + 1, second - first - 1),
                        line.substr(second + 1)});
    }

    if (file.bad() || songs.empty()) {
        throw std::runtime_error("Cannot read any usable catalog entries from: " + path);
    }
    return songs;
}

#endif