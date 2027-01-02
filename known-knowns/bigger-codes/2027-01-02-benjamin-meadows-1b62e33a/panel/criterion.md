# CRITERION verdict: constant-weight-codes, cell A(21,4,7)
context: fresh subagent started for the CRITERION role only; saw only the claim sheet, the package and public pages
verdict_utc: Sat Jan  2 15:44:30 UTC 2027

## Literal conditions of the success criterion

1. An explicit list of M binary vectors of length n = 21.
2. The M vectors are distinct.
3. Each has Hamming weight exactly w = 7.
4. All pairwise distances >= d = 4 (d even).
5. M strictly greater than the lower bound shown at verification time in the (21,4,7) cell of https://aeb.win.tue.nl/codes/Andw.html.
6. Also checked against the mirror cell A(21,4,14).
7. M strictly greater than any value for that cell in arXiv:2608.13906 (Echols), arXiv:2607.19550 (Lysenstoen) or any newer arXiv paper.
8. M does not exceed the tabulated upper bound (exceeding it means a bug).

Bank method adds: independent script, words as Python ints, popcount == w, all distinct, popcount(x ^ y) >= d over all pairs, re-fetch the page at check time, check the complement cell.

## (1) Own all-pairs checker (written before reading pkg/verify-it-yourself/)

Script: work/mycheck.py (words as Python ints, then numpy uint64 XOR + byte-table popcount over every pair i < j).

```
$ /usr/bin/time -p /opt/homebrew/bin/python3 -I work/mycheck.py pkg/object/A-21-4-7-6167words.txt
sha256 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
comment lines 1 data lines 6167
M 6167 n 21 w 7 all weights 7, all distinct
pairs checked 19012861 expected 19012861
min distance 4 distance histogram {4: 361978, 6: 2008844, 8: 5803160, 10: 6829704, 12: 3450909, 14: 558266}
PASS
real 0.43
```

Format: 6168 lines, one `#` comment line, 6167 lines of exactly 21 characters from {0,1} (`awk length` gave 6167 x 21, 1 x 73; the only line with other characters is the comment). The distance histogram matches the package's RECEIPTS.md line for line (compared only after my run). SHA256SUMS: all 22 entries OK (`shasum -a 256 -c`).

Extra, for the README's maximality statement (work/maxcheck.py):
```
weight-7 words within distance 2 of the code (incl. codewords): 116280 of 116280
```

## (2) Brouwer's table, one fetch

```
$ curl -sS -D andw.headers -o andw.html https://aeb.win.tue.nl/codes/Andw.html   (exit 0)
fetched 2027-01-02T15:42:15Z
HTTP/2 200
date: Sat, 02 Jan 2027 15:42:16 GMT
content-length: 134848
last-modified: Sat, 02 Jan 2027 05:25:57 GMT
etag: "20ec0-6640f7dc215f9"
sha256 1bb9fa895b601159b2ccaffd0d79bf93dcc0314f5d4051839fe03de7bc35c553   (134848 bytes)
```

Same sha256, ETag and Last-Modified as the package's RECORD.md fetch at 15:31:47Z, so the page was unchanged between the two fetches.

Section `<h1><a name="d4">Bounds on A(n,4,w)</a></h1>` (page line 571), followed by "For now, lower bounds only. Optimum values are indicated by a dot." Positional parse (work/parse.py: header columns w = 3..15, cells taken in order):

```
n=21 w=3: source='70.'
n=21 w=4: source='315.'
n=21 w=5: source='<a href="cwc/d4/i21.5">1113</a><sup>g</sup>'
n=21 w=6: source='<a href="cwc/d4/i21.6">2880</a><sup>BHLÖ</sup>'
n=21 w=7: source='6161<sup>p</sup>'
n=21 w=8: source='10767<sup>p</sup>'
n=21 w=9: source='17177<sup>p</sup>'
n=21 w=10: source='20654<sup>p</sup>'
cells in row: 8 header columns: ['3', ..., '15']
```

Cell A(21,4,7) = `<td>6161<sup>p</sup></td>`, lower bound 6161, label p ("p: using partitions, see [BSSS] and here. Most of these bounds are from the Brouwer-Etzion paper."). 6167 > 6161: strict, margin 6. Upper bounds in this section: none; the section header says "lower bounds only". The only other mention of the cell on the page is inside an HTML comment (Etzion-Östergård list, "A(21,4,7) ≥ 6156"), which is below 6161.

## (3) Mirror cell A(21,4,14)

The n = 21 row stops at w = 10 (8 cells for header columns 3..15), so w = 14 is not printed; by complement A(21,4,14) = A(21,4,7) and the only cell to read is the w = 7 cell above (6161). Complementing the 6167 words gives 6167 distinct weight-14 words with the same pairwise distances, so the margin is the same.

## (4) arXiv condition

One API query (2027-01-02T15:42:53Z, HTTP 200): `search_query=abs:"constant weight" OR abs:"constant-weight" OR ti:"constant weight"`, sorted by submittedDate desc, 60 results (back to 2608.14437). Constant-weight-code papers newer than 2608.13906 in the result: 2612.48149 (diameter-perfect classification), 2612.26472 (MDS-like CW codes, nonbinary alphabets), 2611.24958 (Iskandar, 13 improved codes), 2610.24025 (Dzoba, A(n,6,w)), 2610.10973 (G-invariant Erdős-Hanani), 2609.23869 (nonbinary upper bounds), 2611.00173 (A(19,6,8) upper bound).

Abstract pages fetched once each (all HTTP 200, 15:43:04Z to 15:43:08Z):
- 2608.13906 Echols: "we found 124 new constructions that improve existing lower bounds"; no cell listed in the abstract. Brouwer credits it as label E ("William Echols, arXiv:2608.13906 (with 126 new codes)"); label E appears on no cell of the d = 4 table (label count over the table: s 16, g 9, p 23, Por 27, Ra 21, Piv 2, Mea 1, ..., no E).
- 2607.19550 Lysenstoen: A(23,6,10), A(24,6,10), A(23,6,11), A(24,6,8); d = 6 only.
- 2611.24958 Iskandar: names A(29,6,5), A(55,4,5), A(62,4,5); d = 4 cells named have w = 5.
- 2610.24025 Dzoba: A(n,6,w) only.
- 2612.48149, 2612.26472: no table values.

No abstract names A(21,4,7) or A(21,4,14), and the table (which credits Echols and Lysenstoen) still shows 6161 with label p. Limit: Echols's 124 cells are not listed in the abstract, and full texts were not read, so "no value above 6161 in Echols" rests on the table showing no E label in the d = 4 section and keeping label p on this cell.

## (5) Upper bound

The d = 4 table prints no upper bound ("lower bounds only"). Own computation (work/johnson.py, d = 4):

```
first-part chain J1(21,7) = 7668
both parts, recursive J(21,7) = 7518  J(21,14) = 7518
6167 <= both: True
```

Intermediate values of the recursive bound: J(8,4)=14, J(9,4)=18, J(10,5)=36, J(11,5)=66 (these equal the known exact values), J(20,6)=2506, J(20,7)=5111; 21*J(20,6)//7 = 7518, 21*J(20,7)//14 = 7666. The package's 7668 is the first part of the Johnson bound only (chain 8, 45, 202, 767, 2556, 7668, confirmed); with the second part, which the page's "Note on the Johnson bound" says "is sometimes stronger", the bound is 7518. Either way 6167 is below it, so condition 8 holds.

## (6) README scope

"## What", first sentence: every factual part checked: the file and sha256 prefix, 6167 distinct words, length 21, weight 7, minimum distance 4, complement A(21,4,14) >= 6167, lower bound 6161 in the cell at a fetch with the stated Last-Modified (my fetch has the same sha256). "does not exceed the Johnson bound 7668" is numerically true but 7668 is only the first-part chain; the Johnson bound with both parts is 7518. Second sentence ("No claim on this cell was found in this repository"): read-only `gh pr list --state all --search` for "A(21,4,7)", "21,4,7", "21-4-7", "21,4,14", 6167 at 2027-01-02T15:44:05Z returned only #29 and #406 (both erdos757 Sidon-set claims, unrelated); TROPHY_CASE.md (31306 bytes) has no A(21 line.

"## Not claimed": does not overclaim. It disclaims optimality, other cells, method novelty and a replay. The maximality statement is stated as outside the claim and I reproduced it (116280 of 116280 covered). "Not an optimal code. The Johnson bound is 7668." is supported by 6167 < 7518 as well but should use 7518 or say "first part of the Johnson bound".

confirmed_scope: The file object/A-21-4-7-6167words.txt (sha256 1b62e33a...) is a list of 6167 distinct binary words of length 21, each of weight 7, with minimum Hamming distance 4 (so A(21,4,14) >= 6167 by complement), which exceeds the lower bound 6161 of the A(21,4,7) cell of https://aeb.win.tue.nl/codes/Andw.html (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT, re-read 2027-01-02T15:42:15Z) and does not exceed the Johnson bound, 7518 with both parts (7668 with the first part only); no arXiv abstract read and no value in the table places the cell above 6161.

## Findings for the package text

1. README.md, "does not exceed the Johnson bound 7668", the table row "none printed; Johnson bound 7668", and "Not an optimal code. The Johnson bound is 7668."; the-record-we-beat/RECORD.md "the Johnson bound is 7668 (21/7 x 2556, from the chain 8, 45, 202, 767, 2556)"; RUN_IT_YOURSELF.md "here the Johnson bound 7668"; verify-it-yourself/run_checks.sh comment "7668 is the Johnson bound". 7668 is the first part of the Johnson bound only. Applying both parts recursively (A <= floor(n A(n-1,w-1)/w) and A <= floor(n A(n-1,w)/(n-w))) gives 7518 (via J(20,6) = 2506). The page's own "Note on the Johnson bound" warns about this. Not a criterion failure, since 6167 is below both, but the stated number is not the Johnson bound.
2. verify-it-yourself/check_cw.py prints "table lower bound 6161, upper bound 7668" and its docstring says "not greater than its upper bound" (argument `table_upper_bound`), while the table prints no upper bound for this cell. The output line reads as if 7668 came from the table.
3. README.md "The object shares 6048 words with the 6162-word code." and the intermediate sizes 6162/6163/6165/6166: not checkable from the package (the start and intermediate codes are not included, as RUN_IT_YOURSELF.md says). Unverifiable, presented as fact.

## Reasoning

Conditions 1 to 4 hold by my own all-pairs check over all 19012861 pairs. Condition 5: the cell read by position at a fresh fetch is 6161, and 6167 > 6161. Condition 6: the mirror cell is the same cell under complement and is not printed separately. Condition 7: neither named paper nor any newer constant-weight arXiv abstract in one sorted API query names this cell, and the table, which credits both named papers, still lists 6161 with label p; the residual gap is that Echols's full cell list was not read. Condition 8: no tabulated upper bound exists in the d = 4 section; the Johnson bound is 7518 (7668 first part only), and 6167 is below both, so there is no sign of a checker bug. The package's text findings concern the naming of the upper bound and unverifiable search history, not the claim itself.

pass: true
