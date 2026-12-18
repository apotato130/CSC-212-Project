# Melodex

**University of Rhode Island · CSC 212 Data Structures · Fall 2026**

Melodex is a C++17 song search application with a browser interface and a command-line demo. Search by title or artist prefix, or try a misspelling to see possible matches. Each song has a unique ID so records with the same title and artist remain distinguishable.

## Run the browser demo

With Git, CMake 3.16 or newer, and a C++17 compiler installed, run from the repository root:

```bash
cmake -S . -B build
cmake --build build
./build/melodex_server
```

The first CMake configure downloads the pinned HTTP and JSON libraries. Once the server starts, open [Melodex](http://127.0.0.1:3000/) in your browser.

On Ubuntu or WSL without CMake, build with `g++` and `curl`:

```bash
mkdir -p build/include/nlohmann &&
curl -fsSL https://raw.githubusercontent.com/yhirose/cpp-httplib/v0.18.3/httplib.h -o build/include/httplib.h &&
curl -fsSL https://raw.githubusercontent.com/nlohmann/json/v3.11.3/single_include/nlohmann/json.hpp -o build/include/nlohmann/json.hpp &&
g++ -std=c++17 -pthread -Ibuild/include starter/server.cpp starter/trie.cpp -o build/melodex_server &&
./build/melodex_server
```

Type `csc` to see duplicate titles with distinct IDs, or `Jole` to see typo-tolerant matches for Joel. Try `the beat` and choose **View all results** to expand artist matches. Select a track to open its details, or choose **Home** to clear the search and close the track panel. Recent songs and theme preference are saved in the browser.

112 tracks include an optional Apple Music preview in the song details. Press Play to hear the provider-hosted clip. Previews require internet access, and coverage is limited to selected tracks.

## Run the command-line demo

```bash
mkdir -p build
g++ -std=c++17 starter/main.cpp starter/trie.cpp -o build/melodex
./build/melodex
```

Enter a title prefix or use `a:` for an artist query, such as `a:Jole`. Submit an empty line to exit.

## How search works

The program loads [the sample catalog](data/songs.txt) at startup. Each row contains `id|title|artist`. The C++ backend builds separate prefix tries for titles and artists. Each trie node uses an ordered map of character links, and complete keys store the matching song IDs. The browser searches both tries and merges matching song IDs. The dropdown shows up to three suggestions, with an option to reveal every match. The server looks up song records by ID and returns JSON to the browser.

If prefix search finds no results, Melodex checks complete titles or artist names using optimal string alignment distance. This counts insertions, deletions, substitutions, and adjacent swaps.

The 731-track catalog includes the December 19, 2026 Billboard Hot 100 and 500 additional tracks from Billboard’s Greatest of All Time Hot 100 and selected year-end charts from 1970 through 2010, plus a small selection of classics. Artwork comes from the Apple iTunes Search API and the corresponding Billboard chart entries. The selected-song panel requests larger Billboard artwork when available. External cover images require an internet connection. Local covers and the music-note icon provide fallbacks. Songs without a verified cover display a music note.

[Current chart snapshot](https://www.billboard.com/charts/hot-100/2026-12-19/) · [Greatest of All Time Hot 100](https://www.billboard.com/charts/greatest-hot-100-singles/) · [Billboard year-end charts](https://www.billboard.com/charts/year-end/) · [Chart data snapshot](https://github.com/mhollingshead/billboard-hot-100)

## Tests and benchmarks

[GitHub Actions](https://github.com/apotato130/CSC-212-Project/actions) builds the CLI and runs the trie and catalog checks. The sorted-array comparison test checks that both indexes return the same ordered IDs across title and artist queries and result limits.

The provisional baseline uses binary search over a sorted array, followed by a bounded scan of matching entries. In the published synthetic title benchmark, the sorted array built faster at every tested size. It also had lower lookup latency through 50,000 songs. At 100,000 songs, the trie was about 21 ns per query faster in that run.

- [Final report](docs/final-report.md)
- [Demo script](docs/demo-script.md)
- [Benchmark data](benchmarks/results.csv)
- [Benchmark graph](benchmarks/timings.svg)