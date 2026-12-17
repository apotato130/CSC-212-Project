# Melodex class demo

## Setup

Start the server from the repository root and open
http://127.0.0.1:3000/ in the browser. Keep `benchmarks/timings.svg`
open in a second tab. Rehearse with the checked-in `data/songs.txt`.

## Presenter 1 · Search demo · About 90 seconds

1. “Melodex finds songs when you remember only part of a title or an
   artist name. The browser sends the query to our C++ search engine.”
2. Choose Title and type `csc`. Point to the two `CSC Song` entries
   and their different IDs. Explain that the trie returns song IDs,
   which the server uses to retrieve the full records.
3. Choose Artist and type `Jole`. Point to Possible matches and the
   three Joel records. “Swapping the last two letters costs one edit,
   so the fallback can recover the intended artist.”
4. Switch to Title and type `unknown` to show the empty result.

## Presenter 2 · Data structures and results · About 90 seconds

1. “The trie follows one character at a time. Titles with the same
   prefix share a path. Once we reach the prefix, we collect up to
   ten IDs below it.”
2. “The sorted array uses binary search to jump to the first candidate
   and then reads consecutive matching entries up to the same limit.”
3. Open `benchmarks/timings.svg`. Point out that the sorted array built
   faster at every size. At 100,000 songs the trie was slightly faster
   for lookup in this run, by about 21 ns per query.
4. “We checked that both indexes returned the same ordered IDs for
   the benchmark queries. The graph measures title autocomplete on
   synthetic catalogs.”

## If the browser demo is interrupted

Use the CLI to show `csc`, `a:Jole`, and `unknown`. The benchmark graph
can be opened directly from the repository.