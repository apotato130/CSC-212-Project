#include "trie.h"

namespace {
char normalize(char character) {
    if (character >= 'A' && character <= 'Z') {
        return static_cast<char>(character - 'A' + 'a');
    }
    return character;
}
}

void Trie::insert(std::string_view text, int songId) {
    if (text.empty()) {
        return;
    }

    Node* current = &root;
    for (char character : text) {
        auto& child = current->children[normalize(character)];
        if (!child) {
            child = std::make_unique<Node>();
        }
        current = child.get();
    }
    current->songIds.push_back(songId);
}

std::vector<int> Trie::autocomplete(std::string_view prefix, std::size_t limit) const {
    if (prefix.empty() || limit == 0) {
        return {};
    }

    const Node* current = &root;
    for (char character : prefix) {
        const auto child = current->children.find(normalize(character));
        if (child == current->children.end()) {
            return {};
        }
        current = child->second.get();
    }

    std::vector<int> results;
    collect(*current, limit, results);
    return results;
}

void Trie::collect(const Node& node, std::size_t limit, std::vector<int>& results) {
    for (int id : node.songIds) {
        if (results.size() == limit) {
            return;
        }
        results.push_back(id);
    }

    for (const auto& child : node.children) {
        if (results.size() == limit) {
            return;
        }
        collect(*child.second, limit, results);
    }
}