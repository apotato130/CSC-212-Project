# Melodex final report

University of Rhode Island · CSC 212 Data Structures · Fall 2026

## Project goal

Melodex helps users find songs from a partial title or artist name. The
browser calls a local C++17 search API as the user types. The application
also provides a command-line interface for running the same types of
searches.

## Search design

At startup, Melodex reads a pipe-delimited catalog with a unique integer
ID, title, and artist for each record. It builds separate tries for
titles and artists. Each trie edge represents a character. A node at the
end of a complete key stores the IDs of matching songs, so two records
with the same title and artist can appear separately.

Autocomplete follows the query prefix from the root, then visits the
matching subtree in character order until it has up to ten IDs. Child
nodes are stored in an ordered `std::map`. With prefix length p and at
most d children per node, locating the prefix takes O(p log(d + 1)).
Collecting results adds work proportional to the nodes visited and IDs
returned.

If autocomplete returns no matches, Melodex can compare the query with
complete titles or artist names using optimal string alignment distance.
This edit distance counts insertions, deletions, substitutions, and
adjacent transpositions. For example, `Jole` and `Joel` are one edit
apart.

## Comparison and correctness

The provisional baseline is a sorted vector of normalized keys and song
IDs. It uses binary search to find the first candidate, then reads
consecutive prefix matches up to the result limit. Binary search makes
O(log n) key comparisons for n indexed entries, and each comparison can
inspect multiple characters.

The trie and sorted index use the same ASCII case folding, character
ordering, and result limit. Duplicate keys retain catalog insertion
order. The unit test compared ordered ID lists across 64 combinations
of search field, prefix, and limit. The benchmark also checked ordered
ID agreement on 40,000 title queries across four catalog sizes.

## Benchmark

The benchmark generated synthetic catalogs using a fixed random seed.
At each size, both indexes received the same 10,000 title queries per
trial, including full titles, short prefixes, and misses. Results are
medians from five trials. Lookup time is the median of the five
per-trial averages.

| Songs | Trie build (ms) | Sorted build (ms) | Trie lookup (ns/query) | Sorted lookup (ns/query) |
|---:|---:|---:|---:|---:|
| 1,000 | 0.461 | 0.219 | 471.387 | 207.155 |
| 10,000 | 6.171 | 3.089 | 646.772 | 299.949 |
| 50,000 | 50.666 | 21.227 | 722.433 | 579.748 |
| 100,000 | 88.540 | 52.373 | 683.429 | 704.173 |

![Index construction and prefix lookup timings](../benchmarks/timings.svg)

The sorted array built faster at every tested size. It also had lower
lookup latency at 1,000, 10,000, and 50,000 songs. At 100,000 songs,
the trie was about 21 ns per query faster in this run. The small
difference at that size warrants repeated measurements before drawing a
broader conclusion.

These timings describe synthetic title autocomplete. Memory usage,
fuzzy matching latency, and HTTP latency were outside the measurement.
The browser demo uses the separate sample catalog. Lyrics search remains
future work.

## Reproduction

From the repository root, build and run with a C++17 compiler:

    mkdir -p build
    g++ -O2 -std=c++17 benchmarks/autocomplete.cpp starter/trie.cpp -o build/autocomplete_bench
    ./build/autocomplete_bench > benchmarks/results.csv

With Matplotlib installed, run `python3 benchmarks/plot.py` to regenerate
the SVG. The repository includes the CSV and graph from the reported run.