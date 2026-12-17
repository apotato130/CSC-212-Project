#include "../starter/sorted_index.h"
#include "../starter/trie.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;
constexpr std::size_t limit = 10;

template<class Index>
double lookupNs(const Index& index, const std::vector<std::string>& queries,
                std::size_t& checksum) {
    const auto start = Clock::now();
    for (const auto& query : queries) {
        const auto ids = index.autocomplete(query, limit);
        checksum += ids.size();
        for (int id : ids) {
            checksum += id;
        }
    }
    return std::chrono::duration<double, std::nano>(Clock::now() - start).count()
           / queries.size();
}

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    return values[values.size() / 2];
}

int main() {
    std::mt19937 random(212);
    std::cout << "songs,trie_build_ms,sorted_build_ms,trie_ns_per_query,sorted_ns_per_query\n";
    for (int count : {1000, 10000, 50000, 100000}) {
        std::vector<Song> catalog;
        for (int id = 1; id <= count; ++id) {
            catalog.push_back({id, "Track " + std::to_string(random() % 5000)
                                   + " Mix " + std::to_string(id % 20), ""});
        }

        std::vector<std::string> queries;
        for (int i = 0; i < 10000; ++i) {
            const auto& title = catalog[random() % catalog.size()].title;
            queries.push_back(i % 5 == 0 ? "missing " + std::to_string(i)
                : title.substr(0, i % 2 == 0 ? title.size() : 8));
        }

        std::vector<double> trieBuild, sortedBuild, trieLookup, sortedLookup;
        std::size_t trieChecksum = 0;
        std::size_t sortedChecksum = 0;

        for (int trial = 0; trial < 5; ++trial) {
            const auto start = Clock::now();
            Trie trie;
            for (const auto& song : catalog) {
                trie.insert(song.title, song.id);
            }
            const auto trieEnd = Clock::now();
            const SortedIndex sorted(catalog, false);
            const auto sortedEnd = Clock::now();

            trieBuild.push_back(std::chrono::duration<double, std::milli>(trieEnd - start).count());
            sortedBuild.push_back(std::chrono::duration<double, std::milli>(sortedEnd - trieEnd).count());

            if (trial == 0) {
                for (const auto& query : queries) {
                    if (trie.autocomplete(query, limit) != sorted.autocomplete(query, limit)) {
                        std::cerr << "Result mismatch for " << query << '\n';
                        return 1;
                    }
                }
            }

            if (trial % 2 == 0) {
                trieLookup.push_back(lookupNs(trie, queries, trieChecksum));
                sortedLookup.push_back(lookupNs(sorted, queries, sortedChecksum));
            } else {
                sortedLookup.push_back(lookupNs(sorted, queries, sortedChecksum));
                trieLookup.push_back(lookupNs(trie, queries, trieChecksum));
            }
        }

        if (trieChecksum != sortedChecksum) {
            return 1;
        }
        std::cout << count << ',' << median(trieBuild) << ',' << median(sortedBuild)
                  << ',' << median(trieLookup) << ',' << median(sortedLookup) << '\n';
    }
}