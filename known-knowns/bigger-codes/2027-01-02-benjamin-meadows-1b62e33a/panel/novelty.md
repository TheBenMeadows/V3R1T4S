# NOVELTY verdict: constant-weight-codes, cell A(21,4,7)
context: fresh subagent started for the NOVELTY role only; saw only the claim sheet, the package and public pages
verdict_utc: Sat Jan  2 15:48:30 UTC 2027

All files named below are under this folder (fetched/, gh/, lit/ and the scripts parse_cell.py, cells.py, structure.py, biclique.py, blocks.py). Nothing under pkg/ was changed and nothing in pkg/how-we-built-it/ was compiled or run.

## 1. Brouwer's table, fetched once

Command: `curl -sS -D fetched/andw.headers -o fetched/andw.html https://aeb.win.tue.nl/codes/Andw.html` (curl's default User-Agent, one request).

```
2027-01-02T15:42:05Z            (local clock just before the request)
HTTP/2 200
date: Sat, 02 Jan 2027 15:42:07 GMT
content-length: 134848
last-modified: Sat, 02 Jan 2027 05:25:57 GMT
etag: "20ec0-6640f7dc215f9"
1bb9fa895b601159b2ccaffd0d79bf93dcc0314f5d4051839fe03de7bc35c553  fetched/andw.html
```

The Last-Modified, ETag, Content-Length and sha256 match pkg/the-record-we-beat/RECORD.md exactly, so the page has not changed since the package's fetch.

I read the cell by position (parse_cell.py: the first table after `<a name="d4">Bounds on A(n,4,w)</a>`, header row `n\w 3 4 ... 15`, row `<th>21</th>`):

```
header w: ['3', '4', '5', '6', '7', '8', '9', '10', '11', '12', '13', '14', '15']
row n=21 cells by position:
 w=3  source='<td>70.</td>'
 w=4  source='<td>315.</td>'
 w=5  source='<td><a href="cwc/d4/i21.5">1113</a><sup>g</sup></td>'
 w=6  source='<td><a href="cwc/d4/i21.6">2880</a><sup>BHLÖ</sup></td>'
 w=7  source='<td>6161<sup>p</sup></td>'
 w=8  source='<td>10767<sup>p</sup></td>'
 w=9  source='<td>17177<sup>p</sup></td>'
 w=10  source='<td>20654<sup>p</sup></td>'
```

Cell source: `<td>6161<sup>p</sup></td>`. This agrees with RECORD.md: lower bound 6161, label p, no code file linked. The mirror cell A(21,4,14) is not printed, because the row stops at w = 10 = floor(n/2), so the same value 6161 applies. The section says "For now, lower bounds only." The only other mention of this cell on the page is an HTML comment (line 318) recording the older Etzion-Östergård value "A(21,4,7) ≥ 6156". 6167 > 6161, and 6167 is below the Johnson bound 7668. I recomputed the chain J(16,4,2)=8, 45, 202, 767, 2556, floor(21/7·2556)=7668.

## 2. Claims in elder-plinius/V3R1T4S

Read-only `gh` at Sat Jan 2 15:42:35 UTC 2027 (gh/pr_searches.txt, gh/all_cw_prs.txt):

```
== "A(21,4,7)"      (no results)
== "21,4,7"         29, 406 (erdos757 Sidon claims, unrelated)
== "21-4-7"         29, 406 (same)
== "21,4,14"        (no results)
== "A(21,4,14)"     (no results)
== 6167             (no results)
== "A-21-4-7"       (no results)
== A(21,4 / "21, 4, 7" / A(21;4;7) / "n=21" "w=7"   only unrelated PRs 7, 29, 406
```

All 163 PRs matching "constant-weight-codes", in every state: the only n = 21 title is `1320 CLOSED [claim] constant-weight-codes: A(21,6,7) >= 571`, which has d = 6 and is a different cell.

TROPHY_CASE.md on main (blob 18b731d7…) has no line matching `21,4,7`, `21,4,14`, `A(21` or `21-4-7`. I read the recursive main tree (15528 entries, not truncated): no code or object file for A(21,4,7) or A(21,4,14) is under known-knowns/ (the A-* and A*_* code files there cover other cells only).

## 3. Literature

- arXiv:2608.13906 (Echols, "New lower bounds for constant-weight codes via seeded bit-swap tabu search", 2026-08-14). I fetched the PDF once and parsed Table 1 with pdftotext: `124 rows parsed; d values: [6, 8, 10, 12, 14]; n=21 rows: [('21','6','5','108','109','+1')]; d=4 rows: []`. The paper has no d = 4 cell.
- arXiv:2607.19550 (Lysenstøen, 2026-07-21). The abstract (arXiv API) lists A(23,6,10), A(24,6,10), A(23,6,11) and A(24,6,8), all with d = 6. None is this cell.
- One arXiv API query (abstract contains "constant-weight" or "constant weight code(s)", newest first, 40 of 340 results) returned no abstract that mentions A(21 or 21,4. The newer papers that improve lower bounds are 2611.24958 (Adel, thirteen cyclic-orbit codes), 2610.24025 (d = 6 cells), 2611.03682 (weight 8, d = 8) and 2612.48149 (a classification, no bounds). I fetched 2611.24958 once because it has d = 4 rows. Its Table 1 rows are (16,4,7), (20,4,5), (25,4,6), (29,4,5), (29,6,5), (36,4,5), (38,4,5), (39,4,5), (44,4,5), (54,4,5), (55,4,5), (60,4,5) and (62,4,5). None is (21,4,7).
- `seek search '"A(21,4,7)" constant weight code'` (lit/seek1.txt) returned Etzion-Bitan 1996 ("A(21,4,7) > 6156"), the Brouwer-Etzion preprint (6161), and **https://ibruno.es/en/itemple/**. One `seek read` of that page at Sat Jan 2 15:44:29 UTC 2027 (lit/itemple.md) shows a table row:

```
| A(21,4,7)Verified · to be published | 6,161 | 6,239 | +78 | Verified · to be published |
```

The page says "'Before' is the bound in Brouwer's table, checked on 8 October 2026". It claims seven d = 4 improvements found 26 September 2026 by orbit search. Only two of them, A(19,4,5) ≥ 696 and A(16,4,7) ≥ 841, are published (Zenodo record 22978235 by Bruno Martí, fetched once through the Zenodo API: its title, description and files cover only those two cells). The Zenodo search for creator "Martí, Bruno" (6 hits) returned no later constant-weight record. A second Zenodo query returned HTTP 429; I did not retry it, and it shows nothing either way. A second `seek search` (lit/seek2.txt) found nothing new.

This 6239 claim is not in Brouwer's table. The cells of iTemple's other unpublished claims hold values below them that other people sent in later: `(20,4,5) 876 Ad` against iTemple's 878, `(22,4,7) 8389 Piv` against 8574, `(28,4,5) 3822 Can` against 3763 (that one is higher than iTemple's figure), and `(16,4,7) 841 Ad` is credited to Adel, not iTemple. So the iTemple values never entered the table, and no code for A(21,4,7) ≥ 6239 is public.

## 4. Ancestry and credits

Brouwer-Etzion preprint, one plain curl at 2027-01-02T15:45:23Z: HTTP 200, Last-Modified Thu, 18 Feb 2010 18:22:20 GMT, sha256 4c0cdacc0d3963d050289f7f2430d0dee53e67d6f19aa7a3adbed18a9c67e8c5 (the same sha256 as RECORD.md). Section 4.1, "Improvements by Etzion & Bitan", reads: "Example We show A(21, 4, 7) ≥ 6161. Take n1 = 10, n2 = 11 … contribute … = 6125. … for Π(11, 3) the Etzion-Bitan partition with 9 parts of size 17, 1 part of size 3, and 9 parts of size 1 … A(10, 4, 5) = 36 vectors u ∗ 0^9 1^2 can be added." This matches the package's description. Working out the product sizes gives the start code's split by first-10-coordinate weight as {0: 35, 2: 5·462 = 2310, 4: 17·210 = 3570, 6: 210, tail 5|2: 36}.

Credits I checked:
- Etzion-Bitan, DAM 70 (1996) 163-175. Brouwer's page gives the same citation, and the paper's own text (seek snippet) has the A(10,4,5) × weight-2 tail augmentation. The credit is correct.
- Brouwer-Etzion, AMC 5 (2011) 417-424. The Zenodo record's related identifier 10.3934/amc.2011.5.417 agrees. Correct.
- PR #1364: `1364 CLOSED 2026-12-07 author=DenysPiven | A(26,6,11) >= 12544`, containing how-we-built-it/rr.py (ruin and recreate). The credit matches.
- PR #1567: `1567 CLOSED author=[contributor login]`. Its rr.cpp and cwlib.hpp at head ec6b568a have sha256 dcfb8fcc…ce215 and fb12f3d5…8b5b, identical to pkg/how-we-built-it/rr.cpp and cwlib.hpp. This matches the COMMANDS.md statement, and the program is the same contributor's own.
- andw.html partition files. One plain curl of https://aeb.win.tue.nl/codes/andw.html (HTTP 200, Last-Modified Mon, 29 Mar 2010) and one of the directory https://aeb.win.tue.nl/codes/partitions/ (HTTP 200). The directory holds part6.3, 7.3, 8.3, 8.4, 9.3, 9.4, 10.3, 10.4, 10.5, 11.4, 11.5, 12.x–15.x. There is **no part11.3**, so the Etzion-Bitan partition of the triples on 11 points is not among Brouwer's partition files, although COMMANDS.md step 0 gives "partition files from https://aeb.win.tue.nl/codes/andw.html" as the input. partitions_lib.py reads `part{n}.{w}` from a local folder `/work/research/partitions`, so some part11.3 file existed there, and its source is not stated. The part11.5 file e.pk (sizes 66 66 60 55 55 55 54 39 12) does exist.
- The earlier value 6156 (Etzion-Bitan 1996, also Etzion-Östergård 1998 per Brouwer's comment) is a predecessor of the table value, not an input, so leaving it out is not a credit error.

No input is missing from the credits and no credit is wrong. The one gap is where the Π(11,3) partition file came from (see Findings).

## 5. Trivial-edit check

No public code file exists for this cell: the table links none, the repository has none, and iTemple published none. So there is no file to measure overlap against. The published object is the construction in section 4.1, and I compared the object with what that construction forces.

structure.py (my own check, 0.1 s):

```
sha256 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
M 6167 distinct 6167 weights {7}
pairs sharing a 6-subset (distance 2): 0
addable weight-7 words: 0
weight in coords 0-9 -> count: {0: 35, 2: 2305, 3: 12, 4: 3569, 5: 36, 6: 210}
odd-split (5|2) tails: [((19, 20), 36)]
```

biclique.py and blocks.py:

```
first-half weight 2: 2305 words, 3 components, total missing edges vs complete bicliques 8040
   (left,right,edges,missing) top: [(30, 300, 1497, 7503), (10, 107, 533, 537), (5, 55, 275, 0)]
first-half weight 4: 3569 words, 3 components, total missing edges vs complete bicliques 17630
class 2|5: 45 left nodes, 24 distinct neighbourhoods; left degree distribution: [(15, 3), (20, 2), (41, 3), (44, 2), (52, 1), (53, 8), (54, 5), (55, 6), (58, 2), (61, 1), (62, 7), (63, 2), (65, 2), (66, 1)]
class 4|3: 210 left nodes, 25 distinct neighbourhoods; left degree distribution: [(16, 1), (17, 209)]
6|1 right singletons: (10..20) with counts 25 20 23 22 20 17 19 20 19 12 13
```

What this shows:
- The object keeps the construction's coordinate split 10 | 11, the 35-word 0|7 block, the 36 tail words on coordinates 19 and 20, and class sizes within a few words of the start code's 35/2310/3570/210/36.
- It is not the start code plus added words. The code is maximal (0 addable words), and its 2|5 class is not a union of product blocks: a Π(10,2) × Π(11,5) product gives 9 groups of 5 pairs with identical neighbourhoods, while the object has 24 distinct neighbourhoods among 45 pairs. The 4|3 class uses 160 distinct triples in 25 distinct 17-triple sets, against the construction's 153 triples in 9 parts. The 6|1 class uses all 11 singletons, including 19 and 20, where the construction uses only 9. There are also 12 new words with split 3|4.
- No coordinate relabelling or deletion gives this from a product code, because deleting words from disjoint product blocks cannot produce a pair group with these differing neighbourhoods. The change is a reorganisation of several thousand words inside the classes, not a handful of edits.

The object is a local-search descendant of the published construction, and the package says so openly. It is not a deletion, relabelling or augmentation of a public code.

## Findings for the package text

1. README.md, "No claim on this cell was found in this repository.", and RECORD.md, "Other claims on this cell". A public web page (https://ibruno.es/en/itemple/, iTemple by Bruno Martí) claims "A(21,4,7) … 6,161 → 6,239 … Verified · to be published". No code is public and the value is not in Brouwer's table, but the package does not mention it. A reader who finds that page will see a larger claimed value for the same cell. The package should name the claim and say it has no published code and no table entry.
2. how-we-built-it/COMMANDS.md step 0, input "partition files from https://aeb.win.tue.nl/codes/andw.html", and README.md credits, "the partition files at https://aeb.win.tue.nl/codes/andw.html used by the start construction". The Etzion-Bitan partition of the triples on 11 points (Π(11,3)) is not among Brouwer's partition files: https://aeb.win.tue.nl/codes/partitions/ has no part11.3. Yet partitions_lib.py loads it from a local `part11.3` folder. Where that file came from (the Etzion-Bitan paper, built by hand, or elsewhere) is not stated. The pairs and singletons come from code (edge_coloring_pairs), not from files, which is also not what "partition files" says.
3. README.md, "The object shares 6048 words with the 6162-word code." The 6162-word code is not in the package (COMMANDS.md: "The start code, the intermediate files and the logs are not in this package"), so no reader can check this statement. It should either be marked as unverifiable or the 6162-word file should be included.

## Reasoning

The bank's success criterion compares the object with the Andw.html cell and its mirror, and with arXiv:2608.13906, arXiv:2607.19550 and newer arXiv papers.
- The cell, read today from the same page bytes the package used, is 6161 (label p, lower bounds only). The mirror is the same cell.
- Neither named paper, nor any newer arXiv paper the API query returned, has a d = 4 value for n = 21.
- No pull request in any state, no TROPHY_CASE line and no known-knowns file claims this cell.
- 6167 > 6161 and 6167 ≤ 7668.

So the object strictly beats every value the criterion names.

The one larger figure anywhere is iTemple's unpublished "6,239, verified, to be published". It has no code, no paper and no table entry, and none of iTemple's five unpublished values reached the table in the three months since. A claim with no code is not a lower bound the criterion counts, so it does not defeat novelty. It does have to be disclosed (Finding 1). If that code is published before the claim is assessed, the object would no longer be the best known.

On triviality: no public code file exists for the cell. The structural comparison shows the object is a maximal code, reorganised well beyond a partition product, though it descends from the published construction as the package states. The credits are correct apart from the unstated source of the Π(11,3) partition file (Finding 2).

pass: true
