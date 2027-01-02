# REPRODUCE verdict: constant-weight-codes, cell A(21,4,7)
context: fresh subagent started for the REPRODUCE role only; saw only the claim sheet and the package
verdict_utc: Sat Jan  2 15:43:17 UTC 2027

## Scope

Claim (CLAIM.md): pkg/object/A-21-4-7-6167words.txt is a binary constant-weight code, 6167 words, n = 21, w = 7, minimum distance 4, above the lower bound of the A(21,4,7) cell. No network in this role: the table bound (6161, label p) is taken from pkg/the-record-we-beat/RECORD.md, not re-fetched. The arXiv comparisons in the bank's success criterion (2608.13906, 2607.19550, newer papers) were not checked here for the same reason.

## 1. Own checker (written before opening verify-it-yourself/)

Script: mine/mycheck.py (parses lines, rejects malformed ones, stores words as Python ints, all-pairs popcount of XOR, no sampling). Output (mine/mycheck.out):

```
bytes 135748 sha256 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
lines (split on LF) 6169 trailing newline True CR present False
comment lines 1 malformed lines 0 words 6167
weight distribution {7: 6167}
distinct 6167
pairs 19012861 expected 19012861
distance distribution {4: 361978, 6: 2008844, 8: 5803160, 10: 6829704, 12: 3450909, 14: 558266}
min distance 4
Johnson bound (d=4, both recursions) 7518
column sums (coordinate weights) [2035, 2036, 2036, 2037, 2036, 2036, 2036, 2036, 2037, 2037, 2101, 2092, 2119, 2092, 2100, 2072, 2080, 2094, 2106, 1980, 1971]
RESULT OK M = 6167
```

Format: one `#` header line, then 6167 lines of exactly 21 characters from {0,1}, LF endings, no CR. 6167 > 6161 (RECORD.md), margin 6. Upper bound: mine/johnson.py gives

```
one-recursion chain: [8, 45, 202, 767, 2556, 7668]
min-both: 7518
(15, 2, 7)
(16, 3, 37, 'via A(n-1,w-1)')
(17, 3, 44, 'via A(n-1,w)')
(18, 4, 198, 'via A(n-1,w-1)')
(19, 5, 752, 'via A(n-1,w-1)')
(20, 6, 2506, 'via A(n-1,w-1)')
(21, 7, 7518, 'via A(n-1,w-1)')
```

6167 is below both 7518 and 7668, so the "must not exceed the upper bound" condition holds either way.

## 2. Package checker, run once from inside pkg/

`sh verify-it-yourself/run_checks.sh` (exit 0, 3.6 s wall here):

```
== exact check of the code against the table cell
file sha256 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
n = 21, d = 4, w = 7, words read: 6167
pairs checked: 19012861 (all of them)
distance distribution: 4:361978 6:2008844 8:5803160 10:6829704 12:3450909 14:558266
minimum distance: 4
table lower bound 6161, upper bound 7668, size 6167: margin over the lower bound 6
PASS
== planted bugs (each must be rejected)
planted bug: pair moved too close (word 1: 1 moved from position 1 to 0) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: changed weight (word 1, position 0, 0 -> 1) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: duplicated word (word 1 written over the last word) -> checker exit 1, last line FAIL (rejected, as required)
PASS
PASS
```

This is line for line identical to the block in verify-it-yourself/RECEIPTS.md, and the sha256, word count, pair count and full distance distribution agree with my own checker. Reading check_cw.py: it checks length, alphabet, weight, distinctness, every pair, d even, size == claimed and lb < M <= ub; no early exit that could pass a bad file. planted_bugs.py runs the checker without the sha argument, so the rejections come from the code checks.

## 3. Numbers in the package text

- SHA256SUMS: `shasum -a 256 -c SHA256SUMS` reports OK for all 22 listed files, exit 0; every file in pkg/ except SHA256SUMS itself is listed, and none is listed that is missing.
- Object sha256 1b62e33a... in README.md, INDEX.csv, RUN_IT_YOURSELF.md, run_checks.sh and RECEIPTS.md: matches the file. Size 135748 bytes = 74-byte header line + 6167 x 22.
- 19012861 pairs = 6167 x 6166 / 2: correct.
- RECORD.md: Content-Length 134848 equals the ETag's size field 0x20ec0 = 134848 (internally consistent; the page itself and its sha256 were not re-fetched). 6125 + 36 = 6161; the Etzion-Bitan partition sizes 9 x 17 + 3 + 9 x 1 = 165 = C(11,3). The Johnson chain 8, 45, 202, 767, 2556, 7668 is correct arithmetic for the one recursion A(n,4,w) <= floor(n/w * A(n-1,4,w-1)) (see finding 1).
- C(21,7) = 116280: correct.
- HOW_WE_FOUND_IT.md: 23 insertions for 22 removals = +1 (6165 -> 6166); 432 = order of AGL(2,3), the affine maps of a 3 x 3 block: consistent.
- rr.cpp sha256 prefix dcfb8fcc in COMMANDS.md matches SHA256SUMS and the file.
- Include lines: pfast21.cpp line 6 `#include "/inputs/src/cwlib64.hpp"`, rr.cpp and merge2.cpp `#include "cwlib.hpp"`, ils_d4.cpp has no local include; layer_scan_generic.py imports numpy and scipy.optimize.milp. All as COMMANDS.md says.
- Not checkable from the package (files not included): "The object shares 6048 words with the 6162-word code" (6162 sha 343cba4f... given, file absent); "The object holds the same 6167 words in the same order" as the search's final file sha b3ee94db... (file absent); the per-step sizes, round 3661, step 3099286; the fetch metadata and page sha in RECORD.md; whether rr.cpp matches PR #1567.

## 4. Maximality (maxcw.c)

Compiled only that file: `cc -O2 -o mine/maxcw pkg/how-we-built-it/maxcw.c` (exit 0, no warnings).

```
$ ./mine/maxcw pkg/object/A-21-4-7-6167words.txt 21 4 7
words 6167 candidates 116280 codewords_within_distance_below_d 0 free 0 MAXIMAL
$ ./mine/maxcw mine/first2998.txt 21 4 7        # header + first 2998 words
words 2998 candidates 116280 codewords_within_distance_below_d 0 free 22510 NOT_MAXIMAL
```

Both numbers match COMMANDS.md (0 of 116280; 22510 for the first 2998 words). Logic read: for d = 4 it marks every weight-w word one swap (distance 2) from a codeword; since distances between equal-weight words are even, a weight-7 word can be added exactly when it is neither a codeword nor marked, which is what `free` counts over all weight-7 words. Bit order (character i = bit n-1-i) does not affect the count. Independent cross-check in Python (mine/maxpy.py, set of strings, all C(21,7) words): `weight-7 words 116280 addable 0` on the object and `addable 22510` on the first 2998 words. The maximality statement in README.md is correct.

## 5. Replay statements

README.md ("No end-to-end replay of the search was run"), RUN_IT_YOURSELF.md ("No one-command rebuild is provided ... no end-to-end replay was run") and COMMANDS.md ("What was not done": no replay, start code, intermediate files and logs absent, step-1 seed not recorded, the tail-word script not kept, numpy/scipy versions not recorded) are consistent with each other and with what the package holds: the only things rerun are the object checks (run_checks.sh) and, as stated, the maxcw check. Nothing in the package claims a rerun that the contents contradict. The statements are honest.

## Findings for the package text

1. README.md, RUN_IT_YOURSELF.md, run_checks.sh comment, the-record-we-beat/RECORD.md: "the Johnson bound is 7668" / "Johnson bound 7668 (21/7 x 2556, from the chain 8, 45, 202, 767, 2556)". That chain uses only the recursion A(n,4,w) <= floor(n/w A(n-1,4,w-1)). The Johnson bound with both recursions (and complement) is 7518 (A(17,4,3) <= floor(17/14 x 37) = 44, not 45). 7668 is a valid upper bound but not the Johnson bound; it should read "an upper bound 7668 from the recursion ..." or be replaced by 7518. No effect on the claim (6167 < 7518).
2. README.md Credits: "the method that rr.cpp follows (rr.cpp itself is the contributor's own program)" versus how-we-built-it/COMMANDS.md: "`rr.cpp` is byte for byte the ruin-and-recreate program of pull request #1567". Whose PR #1567 is, and its relation to PR #1364, is not stated; the reader cannot tell whether these agree. Not checkable offline.
3. how-we-built-it/COMMANDS.md step 3: the command `pfast21 cw-21-4-7.txt cand6165all.txt ... --seed 240001` names cw-21-4-7.txt as the code file while the input column says rr-6165.txt, and the `...` elides arguments, so the step cannot be repeated as written.
4. Unverifiable from the package (stated by the package as fact, files not included): "The object shares 6048 words with the 6162-word code" (README.md) and "The object holds the same 6167 words in the same order" as the final file sha256 b3ee94db... (COMMANDS.md).

## Reasoning

Everything the claim needs that can be checked without the network holds: the file parses cleanly, has 6167 distinct words of length 21 and weight 7, every one of the 19012861 pairs is at distance >= 4 (minimum 4), the sha256 matches every place it is quoted, and 6167 exceeds the 6161 taken from RECORD.md while staying below any Johnson-type upper bound (7518 or 7668). My own checker and the package's checker agree exactly, and both agree with RECEIPTS.md. The maximality side-statement is correct, confirmed by maxcw.c and by an independent Python count, including the mutation count 22510. The replay statements are honest. The findings are text precision issues (a weaker bound labelled "the Johnson bound", an unclear provenance line for rr.cpp, one under-specified command line, two statements about files not shipped); none of them touches the validity of the object. The current table value and the arXiv comparisons were not re-read in this role and must be confirmed by a role with network access.

pass: true
