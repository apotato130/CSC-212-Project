# Melodex — Final Project Report

University of Rhode Island | CSC 212 Data Structures | Fall 2026

## 1. Project Overview

### Team Members

- Joel Gomes — joel.gomes@uri.edu (sole active contributor to the final project)

### TA or Instructor Consultation

Professor Marco Alvarez, approximately October 28, 2026 (exact date uncertain), during the project planning stage. His feedback was that the linear-search approach was too simple, which informed the direction of the project.

### GitHub Repository

https://github.com/apotato130/CSC-212-Project

## 2. Problem

Melodex is a song search application that helps listeners find songs when they know only part of a title or artist's name. A user might remember the beginning of a song title or misspell an artist name. The goal is to show suggestions while the user types instead of requiring the entire title to be entered correctly.

A basic solution would scan the full catalog for every keystroke. A sorted array improves on that approach by using binary search to locate the first possible prefix match. Melodex explores another option: a trie, also called a prefix tree. It organizes names around shared prefixes and lets the application reach the relevant part of the index directly.

The finished project includes a C++17 command-line application and a browser interface backed by a local C++ search API. Users can search by title or artist, view matching song details, and listen to a provider-hosted preview when one is available. The repository includes a 731-track sample catalog. The synthetic benchmark uses separate, larger catalogs to test how the two indexing approaches scale.

## 3. Design

### Catalog and indexes

The catalog is stored in a text file, with each line formatted as `id|title|artist`. Each song has a unique positive integer ID. The loader checks the format, validates IDs, and rejects duplicates before building the indexes.

At startup, the application builds two tries: one indexed by title and one by artist. It also builds an unordered map that maps a song ID to the corresponding song record in the catalog. This separates the search index from the full record. The same title or artist can refer to multiple songs, and the IDs allow these records to remain distinguishable.

### Trie structure

Each trie node contains two members:

- An ordered `std::map<char, std::unique_ptr<Node>>` that maps a character to the next node.
- A vector of song IDs associated with the complete key represented by that node.

The root represents an empty prefix. Each edge represents one character. A node can represent both a complete key and a prefix of a longer key, so a complete key can have child nodes.

For example, inserting "CSC Song" and "CSC Song Reprise" shares the path for "csc song" and branches only as needed for the longer title. The shorter key stores its song IDs at its terminal node; the longer key stores its IDs further down the tree. If there are two records with the exact same title, both IDs are stored at the same terminal node rather than overwriting each other.

The map allows a node to have only the children it actually needs. It also maintains character order, so the recursive traversal returns matching keys in a consistent lexicographic order. The tradeoff is that each map entry and dynamically allocated node introduces overhead compared with a contiguous array. The unique pointers manage node ownership and release the allocated memory when the trie is destroyed.

### Insertion and autocomplete

Insertion begins at the root and visits one character at a time. Uppercase ASCII letters are converted to lowercase, so searches are case-insensitive for ASCII letters. If an edge does not yet exist, a child node is created. After the final character, the song ID is appended to the terminal node's vector.

Autocomplete uses the same normalization. It follows the query prefix from the root. If any character is missing, it returns an empty result immediately. Otherwise, it recursively visits the subtree that begins at the node for that prefix, returning terminal IDs and stopping once it reaches the requested result limit. For example, searching "csc" reaches the node for that prefix without checking unrelated song titles.

The default API and CLI result limit is ten. The browser has a shorter suggestion dropdown and a "View all results" option, which requests the larger result set. If both title and artist indexes are searched, the API merges the matching IDs and uses an unordered set to avoid displaying the same song twice.

### Typo-tolerant search

If prefix search returns no matches, Melodex runs a fuzzy search over complete titles or artist names. This is separate from the trie autocomplete algorithm. It uses optimal string alignment distance, a variation of edit distance that counts an insertion, deletion, substitution, or adjacent transposition as a single edit.

For example, the query "Jole" and the name "Joel" differ by one adjacent transposition. Queries shorter than three characters do not trigger fuzzy matching. Queries of three to five characters allow one edit; queries of six or more characters allow two. The implementation skips names whose lengths differ by more than the allowed number of edits, ranks acceptable matches by edit distance and ID, and returns up to the requested limit.

Fuzzy matching is useful for misspellings, but it scans the catalog and is more expensive than ordinary prefix search. It is therefore used as a fallback rather than for every keystroke.

### Browser and preview features

The local server receives an HTTP search request and returns JSON containing matching song IDs, titles, artists, and whether the match was a prefix or fuzzy match. The browser displays the returned records and lets the user select a song for more details. Some songs have Apple Music preview clips; these are provider-hosted and require internet access. The preview is an application feature, not part of the trie or the performance benchmark. Lyrics search was considered but was not implemented.

## 4. Complexity Analysis

The following notation separates the number of indexed songs from the lengths of their keys:

- n: number of indexed entries in one index.
- L: length of a key being inserted or compared (maximum key length when bounding an entire operation).
- S: total character count across all indexed keys.
- p: length of the query prefix.
- d: maximum number of children at a trie node.
- v: number of trie nodes visited while collecting matches.
- k: number of returned song IDs.
- q: length of a fuzzy query; m: length of an individual candidate name; f: number of acceptable fuzzy matches.

### Main operations

| Operation | Time complexity | Explanation |
|---|---|---|
| Trie insertion | O(L log(d + 1)) amortized | Visit one character per step; each ordered-map lookup or insertion takes logarithmic time in node degree. Appending an ID to the vector is amortized constant time. |
| Build one trie | O(S log(d + 1)) amortized | Insert every indexed key. The title and artist tries are built separately. |
| Locate a trie prefix | O(p log(d + 1)) | Follow p edges, or stop early if a character is missing. |
| Trie autocomplete | O(p log(d + 1) + v + k) | Locate the prefix, then traverse its subtree up to the requested limit. |
| Sorted-vector construction | Typically O(S + n log n · L) | Normalize all keys and stable-sort them; string comparisons may examine up to L characters. |
| Sorted-vector autocomplete | O(p + p log n + (k + 1)p) | Normalize the query, binary-search for the first candidate, and check consecutive matching prefixes. |
| Fuzzy search | O(n + sum(q · m) + f log f) | Scan all entries, skip incompatible lengths, compute edit-distance matrices for the eligible candidates, and sort acceptable matches. The sum is over candidates that pass the length filter. |
| Song lookup by ID | O(1) expected | Retrieve the full record from the unordered map. |

For ordinary ASCII text, the number of possible child characters is bounded, so the map lookup factor can be treated as a constant when analyzing the trie relative to key length. The key insight is that reaching a prefix depends on the query length, not directly on the number of indexed songs. However, collecting all matching results can still require visiting much of a subtree, especially for a common prefix. A bounded result list helps control that additional work.

### Space complexity

In the worst case, where keys share few prefixes, the trie creates O(S) nodes and edges. Shared prefixes reduce the actual number of nodes. Terminal song-ID vectors contain O(n) IDs, so one trie requires O(S + n) index space. The autocomplete output requires O(k) additional space, and recursion uses up to O(L) stack space.

The sorted vector also stores O(S + n) key and ID information. It has a different constant-factor cost: it stores entries contiguously rather than creating a separate map and node for each trie branch. Stable sorting may require additional temporary storage. No memory benchmark was run, so memory savings for either index cannot be claimed from these experiments.

One optimal string alignment comparison uses O(q · m) time and space because it fills a two-dimensional dynamic programming matrix. Candidates are processed one at a time, so the fallback's peak auxiliary space is O(q · L + f + k), including the match list and returned IDs. The catalog and ID lookup are shared application data that are separate from the individual search index.

## 5. Evaluation

### Baseline and correctness

The comparison baseline is a sorted vector of normalized strings and song IDs. It uses binary search (`std::lower_bound`) to locate the first candidate and then scans consecutive entries until the requested number of prefix matches is found or the prefix stops matching. A stable sort preserves catalog insertion order for duplicate keys.

Both indexes use the same ASCII case folding, character order, input data, and result limit. This makes the comparison about the indexing implementations rather than a difference in search behavior.

The trie tests exercise case-insensitive matching, duplicate titles and artists, result limits, missing prefixes, and empty queries. A separate test compares the ordered results from the sorted index and trie for two search fields, eight prefixes, and four result limits: 64 combinations in total. The benchmark additionally checks ordered-result agreement for 40,000 generated title queries across the four catalog sizes.

### Benchmark method

The benchmark generates synthetic catalogs using a fixed random seed of 212. For each catalog size, it constructs an index for each implementation and runs the same 10,000 title queries. The queries include complete title strings, eight-character prefixes, and unsuccessful searches. Both indexes return at most ten IDs per query.

Each size is tested five times. Construction and lookup are timed separately using `std::chrono::steady_clock`. The lookup figure is the median of five per-trial averages in nanoseconds per query, rather than the median of every individual query. The benchmark alternates lookup order between the implementations and accumulates result checksums, so the measured work includes retrieving matching IDs.

### Results

| Songs | Trie build (ms) | Sorted build (ms) | Trie lookup (ns/query) | Sorted lookup (ns/query) |
|---:|---:|---:|---:|---:|
| 1,000 | 0.461 | 0.219 | 471.387 | 207.155 |
| 10,000 | 6.171 | 3.089 | 646.772 | 299.949 |
| 50,000 | 50.666 | 21.227 | 722.433 | 579.748 |
| 100,000 | 88.540 | 52.373 | 683.429 | 704.173 |

![Index construction and prefix lookup timings](benchmarks/timings.svg)

### Discussion

The sorted vector constructed its index faster at every tested size and had faster average lookup times at 1,000, 10,000, and 50,000 songs. For example, at 10,000 songs, the sorted vector averaged about 300 ns per query compared with approximately 647 ns for the trie.

At 100,000 songs, the trie averaged about 683 ns while the sorted index averaged about 704 ns. The difference was around 21 ns per query, or approximately 3% lower measured latency for the trie in this run. This difference is small and does not establish that the trie is consistently faster.

The result initially seems counterintuitive because a trie can locate a prefix without binary-searching the entire catalog, while the sorted vector performs logarithmically many string comparisons. Big-O notation, however, does not describe every real cost. The sorted vector's contiguous storage can benefit from cache locality, whereas trie traversal follows pointers through dynamically allocated nodes and ordered maps. Those constant factors can be important, particularly for small data sets.

There are still reasons to consider a trie. Prefix navigation is naturally represented by paths, shared prefixes can reuse nodes, and inserting a new key does not require shifting existing sorted vector entries. The latter advantage matters more in a catalog that changes frequently than in a static catalog. However, this project does not benchmark dynamic insertion into an already constructed index, so that is a theoretical design consideration rather than a measured advantage.

For the current static catalog, the results do not justify choosing a trie solely for raw speed. Melodex uses the trie as the main advanced data structure to explore prefix-based search and the tradeoffs between theoretical and measured complexity. The sorted vector is a competitive alternative and should remain part of future evaluations.

### Limitations and reproduction

The benchmark uses synthetic title queries, not the 731-track browser catalog. It does not measure memory consumption, fuzzy matching, artist queries, or HTTP and browser latency. Build timings always construct the trie before the sorted index, so a future experiment could alternate build order as well. Repeating the experiment with additional seeds, larger catalogs, different query lengths, real song titles, and memory measurements would help make the comparison more general.

From the repository root, the benchmark can be reproduced using a C++17 compiler:

```bash
mkdir -p build
g++ -O2 -std=c++17 benchmarks/autocomplete.cpp starter/trie.cpp -o build/autocomplete_bench
./build/autocomplete_bench > benchmarks/results.csv
python3 benchmarks/plot.py
```

The last command requires Matplotlib. The repository contains the reported [CSV data](benchmarks/results.csv), [plot](benchmarks/timings.svg), and [benchmark source](benchmarks/autocomplete.cpp).

## 6. AI Usage

I used OpenAI Codex to generate much of the project code, including much of the C++ implementation, and to assist with debugging, documentation, and organizing the final report. I directed the development process, reviewed and tested the generated code, and revised the implementation instead of accepting every suggestion.

For example, I rejected the initial appearance of the application because it was too bland. I actively directed and personalized the interface through my own prompts, reviewing the results and refining its visual design to better match my vision for Melodex. During the planning stage, I also rejected the suggested project name MusicMind and selected Melodex instead. After Professor Alvarez explained that a linear-search approach was too simple, I moved away from that direction and continued with a trie-based search and sorted-vector comparison.

Another correction during development was restoring the command-line interface's `No matches.` message when both prefix and fuzzy searches return no results. This made the behavior clear to the user and is recorded in the [December 17 commit](https://github.com/apotato130/CSC-212-Project/commit/86cd960f74bebbe2a48af98eb5b427ea22e09550).

I checked the code and benchmark results against the actual implementation rather than relying on an AI-generated explanation. One important correction in the project's documentation was to avoid presenting the trie as automatically faster than the sorted vector. The measured results showed the opposite at most tested sizes, and the report preserves those results and their limitations. The report also distinguishes the trie-based prefix search from the separate catalog-scanning fuzzy search, and explains the actual edit-distance thresholds rather than treating every misspelling as a one-edit match.

The repository includes correctness tests, benchmark code, the measured data, and reproducible build instructions so the implementation and claims can be evaluated independently.

## 7. Team Contributions

I initially had a group, but communication with the other members stopped, so I completed the final project individually. I briefly discussed this situation with Professor Alvarez during the showcase. I directed the project design and development, including the C++ trie and search implementation, catalog integration, and browser interface. Codex generated much of the code; I reviewed, tested, and revised it, and personally guided the interface design through iterative prompts. I also handled benchmarking, project documentation, GitHub commits, and the showcase presentation.
