# Melodex

A C++ music search engine powered by a Trie data structure.

**University of Rhode Island | CSC 212: Data Structures | Fall 2026**

## Overview

Melodex is a music search application inspired by the search functionality of platforms such as Spotify. The goal of this project is to explore how advanced data structures can improve the efficiency of searching through music catalogs.

Melodex uses Tries to organize song titles and artist names, allowing users to retrieve matching songs by entering partial search queries.

## Features

- Song title prefix search
- Artist name prefix search
- Case-insensitive ASCII autocomplete
- Support for duplicate song titles
- Unique song identification
- Configurable search result limits
- Interactive command-line interface

## Data Structures and Algorithms

### Trie (Prefix Tree)

The primary data structure used in Melodex is a Trie. Each node represents a character in a sequence, allowing words with common prefixes to share paths through the tree.

For example, the song titles "Midnight Drive" and "Midnight Rain" share the prefix "Midnight".

The Trie implementation uses:

- `std::map` to store child nodes in character order.
- `std::unique_ptr` for automatic node memory management.
- `std::vector` to store song IDs.
- Recursive traversal to collect matching results.

### Hash Table

Melodex uses `std::unordered_map` to associate unique song IDs with their corresponding song records.

This allows matching song information to be retrieved in average constant time.

## Time Complexity

| Operation | Complexity |
|-----------|------------|
| Trie insertion | O(L log A) |
| Prefix lookup | O(P log A) |
| Song ID lookup | O(1) average |
| Autocomplete | Prefix lookup + subtree traversal |

Where:

- L = Length of the inserted string
- P = Length of the search prefix
- A = Maximum number of children per Trie node

Autocomplete performance also depends on the number of nodes visited and results returned.

## Project Structure

    CSC-212-Project/
    ├── README.md
    └── starter/
        ├── main.cpp
        ├── song.h
        ├── trie.h
        ├── trie.cpp
        └── tests/
            └── trie_test.cpp

| File | Purpose |
|------|---------|
| main.cpp | Application and search interface |
| song.h | Song data structure |
| trie.h | Trie class declaration |
| trie.cpp | Trie implementation |
| trie_test.cpp | Trie functionality tests |

## Installation

### Requirements

- Git
- C++17-compatible compiler
- G++

### Clone the Repository

```bash
git clone https://github.com/apotato130/CSC-212-Project.git
cd CSC-212-Project
```

### Compile

```bash
g++ -std=c++17 starter/main.cpp starter/trie.cpp -o melodex
```

### Run

```bash
./melodex
```

## Usage

Enter a song title prefix to retrieve matching songs.

```text
> Midnight
Midnight Drive by Luna Park [ID 100810575]
Midnight Rain by Echo Lane [ID 100810576]
```

To search by artist, use the `a:` prefix.

```text
> a:Luna
Midnight Drive by Luna Park [ID 100810575]
First Light by Luna Park [ID 100810577]
```

Searches are case-insensitive for ASCII letters and return up to ten matching songs.

Submit an empty line to exit the program.

## Testing

The project includes tests designed to verify:

- Prefix matching
- Case-insensitive searches
- Duplicate song handling
- Result limits
- Invalid and empty queries
- Separate title and artist indexes

## Development Roadmap

- [x] Implement core Trie data structure
- [x] Implement song title autocomplete
- [x] Implement artist autocomplete
- [x] Support duplicate song titles
- [x] Create interactive search interface
- [x] Write core Trie tests
- [ ] Verify unit tests
- [ ] Integrate a larger music dataset
- [ ] Implement fuzzy search using edit distance
- [ ] Implement baseline search algorithm
- [ ] Conduct performance benchmarks
- [ ] Complete final project documentation

## Project Status

Melodex is currently under active development as a final project for CSC 212 at the University of Rhode Island.

The project aims to demonstrate the practical application of data structures, algorithm efficiency, and software development principles.
