# REPRODUCE verdict: constant-weight-codes, cell A(26,6,11)
context: fresh subagent started for the REPRODUCE role only; saw only the claim sheet and the package
verdict_utc: Sat Jan  2 15:44:34 UTC 2027

No network was used. Table bounds are taken from pkg/the-record-we-beat/RECORD.md (lower 13926, label Mea; upper 42017, label Mo; page fetched 2027-01-02T15:31:47Z), not re-fetched. The arXiv papers named in the bank criterion (arXiv:2608.13906, arXiv:2607.19550) were not read in this role.

## 1. Own checker, written before opening verify-it-yourself/

Script: mycheck.py (this folder). Reads the file as ASCII, requires a final newline, separates `#` lines, requires every other line to be exactly 26 characters of 0/1, stores words as Python ints (bit i = character i), checks weight with popcount, distinctness with a set, and every pair with numpy uint32 XOR + `np.bitwise_count` in blocks of 512 rows against all later rows (upper triangle only), with the pair count compared to M(M-1)/2.

```
$ /opt/homebrew/bin/python3 -I mycheck.py pkg/object/A-26-6-11-13935words.txt 26 6 11
sha256 351837d55deb8acb9e62283e4557bd32d1b8017d82c9c0249ba6230a201a27b1 bytes 376322
comment lines 1 ['# A(26,6,11) >= 13935: 13935 words, one per line, character i = coordinate i']
other lines 13935
M 13935
words with wrong weight 0
distinct 13935 duplicates 0
pairs checked 97085145 expected 97085145
distance distribution {6: 1202932, 8: 5402937, 10: 17479743, 12: 29367175, 14: 26204804, 16: 13629752, 18: 3358066, 20: 423376, 22: 16360}
minimum distance 6
RESULT OK
$ shasum -a 256 pkg/object/A-26-6-11-13935words.txt
351837d55deb8acb9e62283e4557bd32d1b8017d82c9c0249ba6230a201a27b1  pkg/object/A-26-6-11-13935words.txt
```

File size 376322 = 77-byte header line + 13935 x 27. Mutation check of my checker (copies under mut/): replacing the last word by a word at distance 4 from word 1 gave `minimum distance 4 / RESULT FAIL`; replacing the last word by a copy of word 5 gave `duplicates 1 / minimum distance 0 / RESULT FAIL`.

Against the bounds from RECORD.md: 13926 < 13935 <= 42017. Margin 9 over the lower bound; not above the upper bound. Complement cell A(26,6,15): 26 - 11 = 15, same code by complementing.

## 2. Package checker, run once from inside pkg/

Run with TMPDIR set to a scratch folder inside this folder (planted_bugs.py writes temporary copies), `python3` = /opt/homebrew/bin/python3.

```
$ cd pkg && sh verify-it-yourself/run_checks.sh
== exact check of the code against the table cell
file sha256 351837d55deb8acb9e62283e4557bd32d1b8017d82c9c0249ba6230a201a27b1
n = 26, d = 6, w = 11, words read: 13935
pairs checked: 97085145 (all of them)
distance distribution: 6:1202932 8:5402937 10:17479743 12:29367175 14:26204804 16:13629752 18:3358066 20:423376 22:16360
minimum distance: 6
table lower bound 13926, upper bound 42017, size 13935: margin over the lower bound 9
PASS
== planted bugs (each must be rejected)
planted bug: pair moved too close (word 1: 1 moved from position 0 to 11) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: changed weight (word 1, position 11, 0 -> 1) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: duplicated word (word 1 written over the last word) -> checker exit 1, last line FAIL (rejected, as required)
PASS
PASS
exit 0   real 17.69 s
```

The output is identical line for line to verify-it-yourself/RECEIPTS.md, and its distance distribution, pair count, minimum distance and sha256 are identical to my own checker's. No file under pkg/ was created or changed by the run.

## 3. Numbers in the package text

```
$ shasum -a 256 -c SHA256SUMS      -> all 21 entries OK, exit 0
files in pkg/ not listed in SHA256SUMS: SHA256SUMS itself; plus an empty directory pkg/panel/
C(26,11) = 7726160      C(13935,2) = 97085145      21*625 + 10 = 13135      0x20ec0 = 134848
```

- README/INDEX/RECEIPTS/COMMANDS: size 13935, sha256 351837d5..., 97085145 pairs, margin 9, "7 words more than" 13928, lower bound 13926 and upper bound 42017 as in RECORD.md, complement cell A(26,6,15): all consistent with what I measured.
- README "all 7726160 weight-11 words of length 26" = C(26,11). Confirmed.
- COMMANDS step 1 "13135 (21 complete orbits plus 10 short-orbit words)" under an order-625 group: 21 x 625 + 10 = 13135. Arithmetic consistent (file itself not included).
- RECORD.md: ETag "20ec0-..." encodes size 0x20ec0 = 134848, equal to the stated Content-Length. Internally consistent.
- RECEIPTS wall time 15.8 s; my run 17.7 s. Consistent.
- COMMANDS include-path statement: `grep '#include'` shows fastwindow.cpp, fastwindowz.cpp and fixedmis.cpp include "/inputs/src/cwlib64.hpp", and orb.cpp and rr.cpp include "cwlib.hpp". Confirmed.
- Groups: my groups_check.py reads groups/L26.txt and groups/TL26.txt: L has 5 distinct permutations of 26 coordinates, closed under composition, coordinate 0 fixed; TL has 25, closed, coordinate 0 fixed; L is a subset of TL. The object contains 530 complete <T,L>-orbits covering 13130 of its 13935 words (525 orbits of size 25, 5 fixed words), consistent with the "fixed invariant core" description.
- Not checkable from the package: the sha256 df95f98... of the search's final file and the statement that the object holds the same words in the same order (that file and its lineage comment line are not included); the overlap counts 13491 / 13481 / 13468 / 13199 (comparison codes not included); the sha256 values of the intermediate codes in COMMANDS steps 0-4; the byte-for-byte identity of orb.cpp and rr.cpp with pull request #1547; all statements about the live table and GitHub pull requests beyond what RECORD.md records.

## 4. Maximality (maxcw.c)

Compiled into this folder, not into pkg/: `cc -O2 -o maxcw pkg/how-we-built-it/maxcw.c` (no warnings).

```
$ ./maxcw pkg/object/A-26-6-11-13935words.txt 26 6 11
words 13935 candidates 7726160 codewords_within_distance_below_d 0 free 0 MAXIMAL
mut/dellast.txt (last word removed, 13934):   free 1 NOT_MAXIMAL
mut/delfirst.txt (first word removed, 13934): free 1 NOT_MAXIMAL
mut/first11999.txt (first 11999 words):       free 16233 NOT_MAXIMAL
mut/m1.txt (last word moved to distance 4 of word 1): codewords_within_distance_below_d 19 free 1 NOT_MAXIMAL
```

Reading the logic: for each codeword it marks every weight-w word at distance 2 (one 1 swapped with one 0) and, for d = 6, every word at distance 4 (ones i<k swapped with zeros j<l; the result x ^ e_i ^ e_k ^ e_j ^ e_l does not depend on the pairing, and the loops cover each pair of ones and each pair of zeros exactly once). It then scans all 2^26 integers, counts those of weight w, and counts as free those neither in the code nor marked. A free word is exactly a weight-11 word at distance >= 6 from every codeword, so free = 0 means no word can be added. The logic is correct. Minor robustness gaps (no check of fopen failure, line length or alphabet beyond the weight test) do not affect this object, whose format my checker validated.

Independent cross-check with my own mymax.py (numpy, bit i = character i, same neighbourhood definition written separately):

```
words 13935 weight-11 candidates 7726160 codewords within distance 2 or 4 of another 0 addable 0
words 13934 (last removed) ... addable 1
words 11999 (first 11999)  ... addable 16233
```

Both the maximality statement and the two mutation numbers in COMMANDS.md (1 and 16233) reproduce.

## 5. Replay statements

README "No end-to-end replay of the search was run", RUN_IT_YOURSELF "No one-command rebuild is provided ... The start codes and intermediate files are not included, and no end-to-end replay was run", and COMMANDS "What was not done" (no replay, no start codes/intermediates/logs, step 7 with 3 threads may not repeat) all say the same thing and do not claim more. HOW_WE_FOUND_IT.md is headed "contributor text, unverified". What was rerun is stated: the checker run (RECEIPTS) and maxcw. COMMANDS gives sha256 values only "where recorded" and steps 5-6 have none, which matches that wording. I judge the replay statements honest. The claim itself does not depend on the search history: the object verifies on its own.

## Findings for the package text

1. pkg/panel/ is an empty directory that no package file mentions (and SHA256SUMS cannot cover it). Either remove it or say what it is for.
2. how-we-built-it/COMMANDS.md: "The object holds the same 13935 words as the search's final file, in the same order, after a new header line." together with step 7 "sha256 df95f98a... the search's final file with one lineage comment line": not checkable from the package, because the final file and the text of its lineage comment line are not included. Giving the lineage line (or the sha256 of the words-only part) would make it checkable.
3. README.md: "The object shares 13491 words with our 13928-word code, 13481 with the table's 13926-word code, 13468 with the 13928-word code of #1613 and 13199 with Warren Smith's 13887-word code." (also RECORD.md "shares 13481" and "shares 13468"): not checkable from the package; none of those codes is included. Unverifiable offline, not shown wrong.
4. how-we-built-it/COMMANDS.md: "the same program reports exactly 1 addable word when one word of the object is deleted" does not say which word. True for the first and for the last word (tested); the text reads as if it held for any deleted word, which was not shown.
5. how-we-built-it/maxcw.c comment: "pairing i with the smaller zero is enough because the set {i,k} x {j,l} is the same" is hard to follow; the loops are correct (each pair of ones and each pair of zeros once). Unclear wording only.
6. INDEX.csv writes the cell as "A(26;6;11)" while every other file writes "A(26,6,11)". Presumably to avoid commas in CSV; harmless but inconsistent.
7. README.md "It also exceeds every claim on this cell in this repository" and the-record-we-beat/RECORD.md: the bank's success criterion also requires the size to exceed any value for this cell in arXiv:2608.13906 (Echols), arXiv:2607.19550 (Lysenstoen) or newer arXiv papers. No package file says those papers were checked. Unaddressed in the text; not checked in this no-network role.

## Reasoning

The claim is that a specific file is a binary constant-weight code with 13935 words, n = 26, w = 11, minimum distance 6, above the table's lower bound. My own checker, written from the definition and mutation-tested, confirms the format, all 13935 weights, distinctness and all 97085145 pairwise distances (minimum 6). The sha256 matches every place the package quotes it. The package's own checker agrees with mine exactly, as does RECEIPTS.md. Against the bounds as recorded in RECORD.md (13926 lower, 42017 upper), 13935 is a strict improvement by 9 and below the upper bound, so the "exceeding the upper bound means a bug" test is passed. The maximality statement reproduces with maxcw.c and with an independent script. Replay statements are honest. The findings above are presentation gaps and unverifiable side statements, not errors in the object or in any checked number. Two conditions fall outside this role: the live table value and the arXiv comparison were not re-read (no network), so the pass rests on RECORD.md's recorded bound.

pass: true
