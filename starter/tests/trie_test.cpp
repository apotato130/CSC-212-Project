#include "../starter/trie.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    Trie titles;
    titles.insert("CSC Song Reprise", 3);
    titles.insert("CSC Song", 1);
    titles.insert("CSC Song", 2);
    titles.insert("Midnight Rain", 5);
    titles.insert("Midnight Drive", 4);

    assert((titles.autocomplete("cSc Song", 10) == std::vector<int>{1, 2, 3}));
    assert((titles.autocomplete("CSC", 2) == std::vector<int>{1, 2}));
    assert((titles.autocomplete("CSC", 1) == std::vector<int>{1}));
    assert((titles.autocomplete("Midnight ", 10) == std::vector<int>{4, 5}));
    assert(titles.autocomplete("Rain", 10).empty());
    assert(titles.autocomplete("", 10).empty());
    assert(titles.autocomplete("CSC", 0).empty());

    Trie artists;
    artists.insert("Joel", 1);
    artists.insert("Joel", 2);
    assert((artists.autocomplete("jo", 10) == std::vector<int>{1, 2}));
    assert(titles.autocomplete("jo", 10).empty());

    std::cout << "Trie tests passed.\n";
}