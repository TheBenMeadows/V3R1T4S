# NOVELTY verdict: constant-weight-codes, cell A(26,6,11)
context: fresh subagent started for the NOVELTY role only; saw only the claim sheet, the package and public pages
verdict_utc: Sat Jan  2 15:51:19 UTC 2027

Object: pkg/object/A-26-6-11-13935words.txt, 13935 words. My own scripts and fetched files are under work/ and fetched/ in this folder. Nothing under pkg/ was changed, and nothing in pkg/how-we-built-it/ was compiled or run (orb.cpp was only read, to get the generator definitions).

## 1. Brouwer's table (one plain curl request per page)

`curl -sS -D fetched/andw.headers -o fetched/Andw.html https://aeb.win.tue.nl/codes/Andw.html`

```
fetched (UTC, just before the request): 2027-01-02T15:42:08Z
HTTP/2 200
date: Sat, 02 Jan 2027 15:42:09 GMT
content-length: 134848
last-modified: Sat, 02 Jan 2027 05:25:57 GMT
etag: "20ec0-6640f7dc215f9"
sha256: 1bb9fa895b601159b2ccaffd0d79bf93dcc0314f5d4051839fe03de7bc35c553
```

Last-Modified, ETag, length and sha256 are the same as in pkg/the-record-we-beat/RECORD.md (fetched 2027-01-02T15:31:47Z), so the page has not changed since the package read it.

I read the cell by position with work/cell.py: section `<a name="d6">Bounds on A(n,6,w)</a>`, header row `n\w 4 5 6 7 8 9 10 11 12 13 14`, row `<th>26</th>`, 8th data cell:

```
w= 11 <a href="cwc/d6/a26.6.11.13926H">13926</a><sup>Mea</sup>-42017<sup>Mo</sup>
```

This matches RECORD.md character for character. The columns stop at w = 14 = n/2 for n = 26, so the mirror cell A(26,6,15) is this same cell. The table lower bound is 13926 (Mea) and the upper bound is 42017 (Mo, "A(26,6,11) ≤ 42017" in the Mo reference entry). 13926 < 13935 ≤ 42017. A footnote on the page lists the old group code A(26,6,11) ≥ 11660 (cwc/d6/i26.11).

Hosted codes (one request each):

| file | fetched UTC | status | Last-Modified | sha256 | lines |
|---|---|---|---|---|---|
| cwc/d6/a26.6.11.13926H (linked from the cell) | 2027-01-02T15:42:39Z | 200 | Sat, 26 Dec 2026 22:57:51 GMT | ef7a197b5abc22f9d3bc0d726ce50f12a200bdc244102606fcaa6d1937f2eb35 | 13926 + $BASE=16 |
| cwc/d6/a26.6.11.13887H (Smith, the previous table code) | 2027-01-02T15:42:41Z | 200 | Mon, 21 Dec 2026 20:43:07 GMT | a4e03c8a2dc02bf86363d0ecd443c9dbbb40fd891bf543984b44c876f5691422 | 13887 + header |
| cwc/d6/i26.11 (group code, 11660) | 2027-01-02T15:42:43Z | 200 | Sun, 18 Apr 2010 17:05:49 GMT | 90f02560...a55c | 13 |

Both sha256 values match the ones the package states (RECORD.md for 13926H, COMMANDS.md step 0 for 13887H).

## 2. Claims in elder-plinius/V3R1T4S

I ran `gh pr list -R elder-plinius/V3R1T4S --state all --search Q` at 2027-01-02T15:42:55Z for these queries: "A(26,6,11)", 26,6,11, 26-6-11, "A(26,6,15)", 26,6,15, 26-6-15, "A(26;6;11)", a26.6.11, and the sizes 13927 to 13936. Raw output is in work/pr_search.txt. Every PR about this cell (or its mirror) that came back:

```
1613 OPEN(draft)  masoud-al     A(26,6,11) >= 13928 (table 13926)
1547 OPEN(draft)  [contributor login] A(26,6,11) >= 13926 (table 13887)
1544 CLOSED  13920 | 1517 CLOSED 12750 | 1460 MERGED 12741 | 1448 CLOSED 12729 | 1445 CLOSED 12728
1439 CLOSED 12727 (DenysPiven) | 1425 MERGED 12726 | 1396 CLOSED 12724 (masoud-al) | 1384 CLOSED 12723 (DenysPiven)
1364 CLOSED 12544 (DenysPiven) | 1316 CLOSED 12504 | 1276 CLOSED 12335
size hits: 13927 -> #1648 only (an A(25,6,11) claim); 13928 -> #1613, #1648; 13929..13936 -> none
```

No PR claims this cell or its mirror at 13929 or more. The largest rival is #1613 at 13928. On main (f74d96a7, 2026-12-18), TROPHY_CASE.md line 59 gives "A(26,6,11) ≥ 12222". The known-knowns/ entries for this cell are codes/A26_6_11_12222.txt and the 12726 and 12741 packages. All are smaller than 13935.

Object files downloaded read-only through `gh api`:
- #1613 object/code.txt at 65d6b9b0…: sha256 a8d364e6…2a58 (matches RECORD.md), 13928 words.
- #1547 object at 703cd6cc…: sha256 85a0b8e3…e1a4, 13926 words. It is the same set as the table's 13926H (`t13926 == p1547 as sets: True`).
- main: the 12222 and 12741 codes.

Another public venue turned up in the web search: DenysPiven/constant-weight-codes (pushed 2027-01-02T11:22Z). Its codes/d6/ folder holds a26.6.11.{12723…12750, 13926, 13928}. Its 13928 file (commit 12ba723b10, 2026-12-28, "by Masoud", link to V3R1T4S #1613) has exactly the same words as #1613 (`pv13928 == p1613: True`), and its 13926 file is the same code as #1547. There is nothing larger there. Its PR search for "26,6,11" returns only #55 (12724, merged).

## 3. Literature

arXiv API id_list query (https://export.arxiv.org/api/query?id_list=2608.13906,2607.19550), plus each PDF once, converted with pdftotext:
- 2608.13906v1 (Echols, 2026-08-14, 124 cells). Table 1 has no row with n = 26 and d = 6. The only d = 6 rows are n = 20, 21, 22, 30, 34, 35, 43, 44, 54, 55, 56, 58, 59. `grep -E '(^|\s)26\s+6\s'` returns nothing. Its rows with n = 26 are (26,8,7), (26,8,9) and (26,8,11).
- 2607.19550v1 (Lysenstoen, 2026-07-21). Its cells are A(23,6,10), A(24,6,10), A(23,6,11) and A(24,6,8). The only mention of n = 26 is A(26,6,8), in a remark on compositions. It says nothing about A(26,6,11).

One arXiv API search (all:"constant weight codes" AND all:"lower bounds", newest first, 22 results) returned three newer related papers: 2611.24958 (thirteen cyclic-orbit codes), 2610.24025 (prescribed-automorphism codes, n = 27 to 29) and 2611.03682 (kissing numbers, d = 8). I grepped each for A(26,6,11): none gives a value. 2610.24025 mentions only A(26,6,9).

Two `seek search` web queries ("A(26,6,11) constant weight code lower bound", and one for the mirror cell and larger values) found: Brouwer's page, V3R1T4S PRs #1425 and #1439, DenysPiven PR #55 (12724), a December 2026 video claiming A(26,6,11) ≥ 12514, and the codes.se and Chalmers upper-bound tables. No published value at or above 13926 came from anywhere other than the table and the PRs above.

## 4. Ancestry and credits

- The Smith 13887 code is the stated start. Its sha256 matches COMMANDS step 0. It shares 13199 words with the object (package says 13199) and 13163 with #1547 (the #1547 package says 13163). I rebuilt the order-625 group <T,L,Q,B> from the generator definitions in orb.cpp (coordinate 0 fixed, 1+5g+j) in work/g625.py:
  ```
  order 625
  s13887 complete orbits 15 words 9375      <- "15 complete orbits" confirmed
  s13887r complete orbits 0 words 0          (reversed bit order: no structure)
  obj complete orbits 22 words 13130
  ```
  13130 of the object's words lie in complete orbits of the same group. This fits the stated route (13135 invariant code at step 1, then fixed-core re-solves). Under the package's <T,L> (TL26.txt, order 25, closed), complete orbits cover 13130 words of the object, 12900 of Smith's code, 12376 of #1547 and 12302 of #1613.
- The table's 13926 (label Mea) is the contributor's own #1547. This matches the Mea reference ("Benjamin Meadows … emails … 2026-12-23").
- The RR method credit to Denys Piven #1364 is right: #1364's body describes "a ruin-and-recreate search". The upper-bound credit (Mo, Mounits, Etzion and Litsyn 2007, 42017) is right.
- The list of closed and merged PRs in RECORD.md (#1396, #1544, #1517, #1448, #1445, #1316, #1276, #1439, #1384, #1364 closed; #1460, #1425 merged) is complete and right against my search. Close dates I checked: #1396 2026-12-27T02:13:36Z, #1439 2026-12-17, #1544 2026-12-23.
- I found no uncredited input among the public codes. The only outside code in the ancestry is Smith's, and it is credited.

Rival #1613 ("not an input"). My measurements (work/overlap.py):
```
obj & p1547 13481 | obj & p1613 13468 | obj & s13887 13199      (all three match the package)
p1613 vs p1547: keeps 13759, adds 169, removes 167
obj - p1547: 454 new words; of #1613's 169 new words, 64 are in obj (26 of them were in Smith's 13887)
```
The simplest null model (the object's 454 new words drawn uniformly from the 8017 free words that the common core of 13404 words leaves outside #1547) predicts about 9.6 shared words. That model is too naive, though, because free words that pack well are chosen far more often. As a control I wrote my own ruin-and-recreate drift (work/drift.c). It starts from #1547, has never seen the object's search, and only measures where its new words land. Three seeds, all under 70 s of CPU:
```
seed1 it=4000  new=108 new_in_rival_new=48 new_in_obj_new=48
seed2 it=20000 new=130 new_in_rival_new=71 new_in_obj_new=51   (peak it=16000: new=138, 87 in rival_new)
seed3 it=20000 new=104 new_in_rival_new=55 new_in_obj_new=55
```
An independent drift of only 104 to 138 new words already hits 48 to 87 of #1613's 169 new words (28 to 51%). The object hits 64 (38%), and only 14% of its own new words are #1613 words, far less than the drift's 40 to 60%. Overlap at this level is what independent local searches from the same seed produce. The measurements are consistent with the statement that #1613 was not an input. They cannot prove it, and no overlap measurement can.

## 5. Trivial-edit check

My own C checker (work/cwmax.c) reads MSB first as coordinate 0. It checks distance by neighbourhood lookup and counts the weight-11 words that could still be added. Mutation checks: deleting one object word gives addable=1, deleting 935 words gives addable=4609, and a planted distance-2 word gives close pairs > 0.
```
obj      words=13935 close_pairs=0 addable=0
t13926   words=13926 close_pairs=0 addable=0     t13926r addable=0
s13887   words=13887 close_pairs=0 addable=0     s13887r addable=0
p1613    words=13928 close_pairs=0 addable=0     p1613r  addable=0
p1547    words=13926 close_pairs=0 addable=0
m12741   words=12741 close_pairs=0 addable=0     m12222 addable=0
```
Overlaps with the reversed coordinate order: 28 (13926H), 28 (#1613), 29 (13887H). The forward order is the meaningful one. For the 2010 group code i26.11, my orbit expansion gave 18600 words that are not a code (so I did not reconstruct the 11660-word code). The object shares only 49 words with that whole 18600-word union, so it shares at most 49 with the 11660-word code.

Every public code for this cell is maximal: no weight-11 word can be added, and this holds under any relabelling because maximality does not change under relabelling. Deleting words only makes a code smaller. So the object cannot be a public code with words deleted, a relabelled public code (they are all smaller), or a public code (relabelled or not) with words added. Its closest public relative, #1547, differs from it by 445 words removed and 454 added. The object is a real extension, not a trivial edit.

## Findings for the package text

1. README.md, "The object shares 13491 words with our 13928-word code", and COMMANDS.md, the sha256 values of the 13135, 13927 and 13928 codes and of the final file (df95f98a…): these cannot be checked. Those files are neither in the package nor public, so the 13491 figure and those hashes have to be taken on trust.
2. README.md and COMMANDS.md step 1, "an order-625 group of coordinate permutations <T, L, Q, B>": groups/ lists only <T,L> (order 25) and <L> (order 5). The order-625 group is defined only inside orb.cpp. I rebuilt it from there and confirmed the 15 complete orbits of Smith's code, but the package does not say where to find the definition.
3. RECORD.md, "Searches of pull requests for "A(26,6,11)", "26,6,11", "26-6-11" and "13935"": the list does not include a mirror-cell query (26,6,15) or the intermediate sizes 13929 to 13934. I ran those queries and they found no claim, so the conclusion stands, but the recorded search is narrower than the success criterion's mirror check.
4. README.md "Compared to" does not mention that the same 13928-word #1613 code is also published in DenysPiven/constant-weight-codes (codes/d6/a26.6.11.13928.txt, commit 12ba723b10, 2026-12-28). It is the same code and the same value, so no comparison is wrong. This is optional context.

I found no wrong credit and no wrong number.

## Reasoning

On the live table, identical to the package's fetch (same ETag and sha256), the cell A(26,6,11) = A(26,6,15) reads 13926 to 42017, and 13935 is strictly between the two. No V3R1T4S pull request in any state, no TROPHY_CASE or known-knowns entry, no entry in the other public tracker (DenysPiven/constant-weight-codes), and neither named arXiv paper (Echols has no d = 6, n = 26 row; Lysenstoen covers n = 23 and 24 only) nor any newer arXiv paper found gives a value at or above 13929. The largest rival is 13928 (#1613). The object is not a trivial edit. Every public code for the cell, in either bit order, is maximal, so none can be extended. The object is larger than all of them, so it is not a deletion or relabelling. It differs from its nearest public relative by about 450 words in each direction. The stated ancestry checks out against the public files: Smith's 13887 code has exactly 15 complete orbits under the rebuilt order-625 group, the object's 13130-word invariant core fits the described orbit and fixed-core method, and the overlaps 13481, 13468 and 13199 all reproduce. The 64 of #1613's new words that appear in the object are fewer than an independent drift from the shared seed produces, so the measurements are consistent with #1613 not being an input. The findings above are all about what can be checked or how things are explained. None affects novelty.

pass: true
