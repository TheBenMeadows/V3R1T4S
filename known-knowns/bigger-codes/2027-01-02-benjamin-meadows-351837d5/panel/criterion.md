# CRITERION verdict: constant-weight-codes, cell A(26,6,11)
context: fresh subagent started for the CRITERION role only; saw only the claim sheet, the package and public pages
verdict_utc: Sat Jan  2 15:45:32 UTC 2027

## Literal conditions of the success criterion

From CLAIM.md, with (n,d,w) = (26,6,11), M = 13935:

1. An explicit list of M binary vectors of length n = 26.
2. The vectors are distinct.
3. Each has Hamming weight exactly w = 11.
4. All pairwise distances >= d = 6 (d even: yes).
5. M strictly greater than the lower bound shown at verification time in the (26,6,11) cell of https://aeb.win.tue.nl/codes/Andw.html.
6. The same against the mirror cell A(26,6,15).
7. M strictly greater than any value for this cell in arXiv:2608.13906 (Echols), arXiv:2607.19550 (Lysenstøen) or any newer arXiv paper.
8. M does not exceed the tabulated upper bound.

Bank method: independent script, words as Python ints, popcount == w, distinct, popcount(x^y) >= d over all pairs; re-fetch the page at check time; check the complement cell.

## (1) Own checker (written before reading pkg/verify-it-yourself/)

Script: mine/mycheck.py. Parses the file (skips `#` lines), requires 26 characters of 0/1 per line, stores words as ints (bit i = character i), checks weights and distinctness, then the minimum distance two ways: method A (distance >= 6 for weight-11 words iff no two words share a 9-subset of their supports; 55 subsets per word, hashed), method B (numpy uint64 XOR + `np.bitwise_count` over all pairs i<j, blocks of 1000 rows).

```
$ /opt/homebrew/bin/python3 -I mine/mycheck.py pkg/object/A-26-6-11-13935words.txt
sha256 351837d55deb8acb9e62283e4557bd32d1b8017d82c9c0249ba6230a201a27b1
comment_lines 1 bad_lines 0 words 13935
weights {11: 13935}
distinct 13935
max_bit_used 26
methodA_9subset_collisions 0
methodB_pairs 97085145 min_distance 6 dist_hist {6: 1202932, 8: 5402937, 10: 17479743, 12: 29367175, 14: 26204804, 16: 13629752, 18: 3358066, 20: 423376, 22: 16360}
0.81s user
```

97085145 = 13935*13934/2, so every pair was checked. Mutation check of my checker (planted copies, deleted after):

```
== mut_d2.txt   (word 2 replaced by a distance-2 neighbour of word 1)
methodA_9subset_collisions 36
methodB_pairs 97085145 min_distance 2 ...
== mut_wt.txt   (one bit flipped in word 5)
weights {11: 13934, 12: 1}
methodA_9subset_collisions 25
methodB_pairs 97085145 min_distance 5 ...
```

Both mutations go red. Afterwards the package's own checker was run (TMPDIR set inside FOLDER); its distance distribution is identical to mine, it prints PASS, and all three planted bugs are rejected. `shasum -a 256 -c SHA256SUMS`: every file OK.

Conditions 1-4: met.

## (2) Brouwer's table, one request

```
$ curl -sS -D andw.headers -o andw.html https://aeb.win.tue.nl/codes/Andw.html
fetch time (date -u just before): 2027-01-02T15:42:24Z
HTTP/2 200
date: Sat, 02 Jan 2027 15:42:25 GMT
content-length: 134848
last-modified: Sat, 02 Jan 2027 05:25:57 GMT
etag: "20ec0-6640f7dc215f9"
sha256 1bb9fa895b601159b2ccaffd0d79bf93dcc0314f5d4051839fe03de7bc35c553  (134848 bytes)
```

Same Last-Modified, ETag, length and sha256 as the package's RECORD.md fetch at 15:31:47Z, so the page did not change in between.

Cell read by position (mine/readcell.py): section `<a name="d6">Bounds on A(n,6,w)</a>`, first table, header `['n\\w', '4', ..., '13', '14']`, row `<th>26</th>`, 8th data cell = column w=11:

```
w= 10 source: <a href="cwc/d6/a26.6.10.9264H">9264</a><sup>Kr</sup>-28893
w= 11 source: <a href="cwc/d6/a26.6.11.13926H">13926</a><sup>Mea</sup>-42017<sup>Mo</sup>
w= 12 source: <a href="cwc/d6/a26.6.12.15754H">15754</a><sup>Smi</sup>-50169<sup>S</sup>
```

Lower bound 13926 (label Mea: "Mea: Benjamin Meadows, ..."), upper bound 42017 (label Mo: Mounits, Etzion and Litsyn, Advances of Math. in Communications 1 (2007) 173-195). 13935 > 13926, margin 9. Condition 5: met.

## (3) Mirror cell A(26,6,15)

The n=26 row has 10 data cells, w = 4..13 (w <= n/2); there is no w=15 column (the header stops at 14 and row 26 has no cell there). A(26,6,15) = A(26,6,11) by complementing every word, so the mirror cell is the same cell: lower bound 13926, upper bound 42017. The complement of the object is a 13935-word (26,6,15) code, since complementing keeps pairwise distances. Condition 6: met.

## (4) arXiv condition

One arXiv API query: `search_query=abs:"constant weight" AND abs:code*`, sorted by submission date, 60 results (total 181). The first http request at 2027-01-02T15:43:03Z came back with an empty body and was not followed (a redirect, not read); the same query was then sent once over https at 15:43:16Z: HTTP 200, 117110 bytes. Newer than July 2026 and about new constant-weight lower bounds: 2608.13906, 2610.24025, 2611.24958 (and 2607.19550 itself). The other recent hits are upper bounds (2611.00173, A(19,6,8)), classification or other topics (2612.48149, 2612.26472, 2612.10234, 2611.03682 kissing numbers with d=8, w=8).

Abstract pages, one request each, all HTTP 200 (15:43:34Z to 15:43:37Z):

- arXiv:2608.13906 (Echols, 14 Aug 2026): the abstract does not list the 124 cells, so the HTML full text was fetched once (https://arxiv.org/html/2608.13906v1, 15:43:59Z, HTTP 200). Its table parses to exactly 124 rows `n d w old new +delta`; d in {6,8,10,12,14}; the n=26 rows are (26,8,7), (26,10,8), (26,10,13), (26,8,9), (26,8,11). No (26,6,11) and no (26,6,15) row.
- arXiv:2607.19550 (Lysenstøen, 21 Jul 2026): cells A(23,6,10), A(24,6,10), A(23,6,11), A(24,6,8); ancillary files a23.6.10.2979, a23.6.11.3539, a24.6.10.4214, a24.6.8.1855. No n=26 cell.
- arXiv:2610.24025 (Dzoba, 16 Oct 2026): cells in n = 24, 27, 28, 29 (ancillary code files A24-6-12, A27-6-11/12/13, A28-6-9/10, A29-6-9/10/11). No n=26 cell.
- arXiv:2611.24958 (Iskandar, 10 Nov 2026): 13 codes, ancillary files A16_4_7, A20_4_5, A25_4_6, A29_4_5, A29_6_5, A36/38/39/44/54/55/60/62_4_5. No n=26, d=6 cell.

No arXiv value for this cell was found, so M = 13935 is strictly greater than every value found. Condition 7: met, within the reach of this one query (abstracts containing "constant weight" and "code*").

## (5) Upper bound

13935 <= 42017 (label Mo). Condition 8: met.

## (6) README scope

"## What", first sentence: "The file object/A-26-6-11-13935words.txt (sha256 351837d5...) is a list of 13935 distinct binary words of length 26, each of weight 11, with minimum Hamming distance 6 (so A(26,6,15) >= 13935 by complement), which exceeds the lower bound 13926 and does not exceed the upper bound 42017 of the A(26,6,11) cell as recorded in https://aeb.win.tue.nl/codes/Andw.html fetched at 2027-01-02T15:31:47Z (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT)."

Every part is confirmed above: sha256 prefix, count, distinctness, length, weight, minimum distance exactly 6, complement statement, lower bound 13926, upper bound 42017, and the page version (my fetch has the same Last-Modified, ETag and sha256). The second sentence (largest repository claim 13928, #1613 by Masoud Alipour, open draft) checked read-only at 2027-01-02T15:45:05Z:

```
1613  [claim] constant-weight-codes: A(26,6,11) >= 13928 (table 13926)  masoud-al  OPEN  draft=true  2026-12-27T02:13:18Z  65d6b9b0...
1547  [claim] constant-weight-codes: A(26,6,11) >= 13926 (table 13887)  [contributor login]  OPEN  draft=true  2026-12-23T16:34:27Z
title search "26,6,11": 1613, 1547, 1544 (closed, 13920), 1396, 1517, 1460 (merged), 1439, 1448, 1445, 1425 (merged), 1364, 1316, 1384, 1276 -- none >= 13929
TROPHY_CASE.md line 59: A(26,6,11) >= 12222
```

"## Not claimed" does not overclaim: it disclaims optimality, other cells, a new method and an end-to-end replay, and keeps maximality out of the claim. It says nothing about the arXiv condition (see findings). The words-in-common counts and the search history in "## What" and HOW_WE_FOUND_IT.md were not checked; they are not part of the criterion.

confirmed_scope: The file object/A-26-6-11-13935words.txt (sha256 351837d5...) is a list of 13935 distinct binary words of length 26, each of weight 11, with minimum Hamming distance 6 (so A(26,6,15) >= 13935 by complement), which exceeds the lower bound 13926 and does not exceed the upper bound 42017 of the A(26,6,11) cell as recorded in https://aeb.win.tue.nl/codes/Andw.html fetched at 2027-01-02T15:31:47Z (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT).

## Findings for the package text

- README.md, RECORD.md (whole package): the success criterion also requires M to exceed any value for the cell in arXiv:2608.13906, arXiv:2607.19550 and newer arXiv papers, but no package file mentions arXiv. The condition holds (section 4 above: none of those papers has a (26,6,11) or (26,6,15) value), but the package neither states nor documents this check. A "Compared to" row or a RECORD.md paragraph would cover it.
- README.md, "Check it yourself": "and compares the size with the table's bounds". The bounds 13926 and 42017 are typed into run_checks.sh as arguments; the script does not read the table. The sentence is accurate only in the sense of "the bounds as read at 15:31:47Z"; a reader re-checking later has to re-read the cell themselves.

## Reasoning

Every literal condition was checked directly. Format, weight, distinctness and minimum distance were confirmed by my own script by two independent methods over all 97085145 pairs, and the script goes red on planted mutations. The live table cell, read by position, is 13926-42017, with the same page version the package recorded; the mirror cell is the same cell under complement. None of the two named arXiv papers or the newer constant-weight lower-bound papers found by the query has a value for this cell. 13935 is strictly above 13926 and below 42017. The two findings concern completeness and wording of the package text, not the truth of the claim.

pass: true
