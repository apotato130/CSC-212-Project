# Melodex class demo

## Before the showcase

Start the server from the repository root. Open http://127.0.0.1:3000/
and the [benchmark graph](../benchmarks/timings.svg) in separate tabs.
Keep the CLI available as a backup. If using audio, try the clip once
on the event network and keep the volume low.

## Solo walkthrough

1. **Open with the problem.** “Melodex helps you find music from a
   partial title or artist name, even if you misspell it.”
2. **Show live search.** Type `m`, then `midnight city`. Explain that the
   browser sends the prefix to C++, which searches both tries and
   combines results by song ID. Select the track to show its cover
   and details.
3. **Show a typo.** Type `Jole`. Point to Possible matches and the Joel
   records. “When the trie finds no prefix matches, the fallback
   checks edits. Swapping the last two letters costs one edit.”
4. **Explain the baseline.** The trie follows a shared character path
   and collects IDs below it. The sorted array uses binary search to
   find the first possible match and reads consecutive matches. The
   benchmark limits both methods to ten results and compares their
   ordered IDs.
5. **Show the graph.** The sorted array built faster at every size in
   the published run. It also handled lookups faster through 50,000
   songs. At 100,000 songs the trie was about 21 ns per query faster
   in that run. Timings vary across runs and machines.

## If there is extra time

- Type `csc` and open the two `CSC Song` records to compare their IDs.
- Type `the beat` and choose View all results to show artist matching.
- Select `Midnight City` and play the optional Apple Music preview.
  The browser streams the clip and the C++ trie handles song search.
- Press Home to close the song panel and stop the preview.

## If the browser demo is interrupted

Use the CLI to show `csc`, `a:Jole`, and `unknown`. The benchmark graph
can be opened directly from the repository.
