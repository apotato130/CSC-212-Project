#ifndef MELODEX_TRIE_H
#define MELODEX_TRIE_H

#include <cstddef>
#include <map>
#include <memory>
#include <string_view>
#include <vector>

class Trie {
public:
    void insert(std::string_view text, int songId);
    std::vector<int> autocomplete(std::string_view prefix, std::size_t limit) const;

private:
    struct Node {
        std::map<char, std::unique_ptr<Node>> children;
        std::vector<int> songIds;
    };

    static void collect(const Node& node, std::size_t limit, std::vector<int>& results);
    Node root;
};

#endif