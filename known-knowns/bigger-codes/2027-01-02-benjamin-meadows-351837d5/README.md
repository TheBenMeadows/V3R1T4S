# constant-weight-codes: A(26,6,11) >= 13935

## What

The file object/A-26-6-11-13935words.txt (sha256 351837d5...) is a list of 13935 distinct binary words of length 26, each of weight 11, with minimum Hamming distance 6 (so A(26,6,15) >= 13935 by complement), which exceeds the lower bound 13926 and does not exceed the upper bound 42017 of the A(26,6,11) cell as recorded in https://aeb.win.tue.nl/codes/Andw.html fetched at 2027-01-02T15:31:47Z (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT). It also exceeds every claim on this cell in this repository (the largest being 13928 words, pull request #1613 by Masoud Alipour, an open draft).

In numbers: 13935 words against the table's lower bound 13926 (label Mea: the contributor's own code, also the object of pull request #1547), a margin of 9 words, and 7 words more than the 13928-word claim of pull request #1613. The upper bound is 42017 (label Mo). This package contains one object: object/A-26-6-11-13935words.txt (one word per line as 26 characters 0/1, character i = coordinate i, after `#` comment lines).

How it was made, in short (details in how-we-built-it/COMMANDS.md): the recorded chain starts from Warren Smith's 13887-word code, the table's code for this cell when the chain began on 2026-12-22. The 15 complete orbits of his code under an order-625 group of coordinate permutations started an orbit search that gave a 13135-word invariant code; ruin and recreate from it gave the 13926-word code of #1547, then 13927 and 13928 words. Orbit-window searches under subgroups of the same group gave 13929 and 13930, and a search that fixes the invariant core and re-solves the rest gave 13935. No word was taken from the 13928-word code of pull request #1613: that file was never an input of the search. The object shares 13491 words with our 13928-word code, 13481 with the table's 13926-word code, 13468 with the 13928-word code of #1613 and 13199 with Warren Smith's 13887-word code.

## Check it yourself

```sh
sh verify-it-yourself/run_checks.sh
```

Expected last line: `PASS`. It needs only the Python 3 standard library, and one run took 15.5 seconds of wall time on a laptop (verify-it-yourself/RECEIPTS.md). It checks the object's sha256, the word length, the alphabet, the weight of every word, distinctness and the Hamming distance of all 97085145 pairs, and compares the size with the table's bounds (typed into run_checks.sh from the-record-we-beat/RECORD.md; the script does not read the table); then it runs three planted-bug copies (a pair moved to distance 4, a word of the wrong weight, a duplicated word), each of which must be rejected. Details: RUN_IT_YOURSELF.md.

## Compared to

| source | cell | lower bound / value | upper bound | URL | read (UTC) |
|---|---|---|---|---|---|
| Brouwer's table (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT) | A(26,6,11) = A(26,6,15) | 13926 (label Mea) | 42017 (label Mo) | https://aeb.win.tue.nl/codes/Andw.html | 2027-01-02T15:31:47Z |
| claim, pull request #1613 (Masoud Alipour, opened 2026-12-27; open draft, not merged) | A(26,6,11) | 13928 | | https://github.com/elder-plinius/V3R1T4S/pull/1613 | 2027-01-02T15:32:01Z |
| claim, pull request #1547 (Benjamin Meadows, opened 2026-12-23; open draft, superseded by this claim) | A(26,6,11) | 13926 | | https://github.com/elder-plinius/V3R1T4S/pull/1547 | 2027-01-02T15:32:01Z |

The table's lower bound 13926 is the code of #1547 (the hosted file https://aeb.win.tue.nl/codes/cwc/d6/a26.6.11.13926H is the same 13926 words). TROPHY_CASE.md lists A(26,6,11) >= 12222. Earlier claims on the cell are closed or merged and smaller. Details, including the page's sha256 and the extracted cell: the-record-we-beat/RECORD.md.

The arXiv papers named in the target's success criterion do not give a value for this cell: arXiv:2607.19550 treats n = 23 and 24 only, and the 124 cells of arXiv:2608.13906 include no (26,6) cell (panel/criterion.md).

## Not claimed

- Not an optimal code. The upper bound is 42017.
- Only A(26,6,11) (and its complement cell A(26,6,15)).
- Not a new method: orbit searches over groups of coordinate permutations, ruin and recreate with a maximum-independent-set re-solve, and fixed-core re-solves are known techniques, and the programs in how-we-built-it/ were written by the contributor.
- No end-to-end replay of the search was run for this package (how-we-built-it/COMMANDS.md).
- Maximality is not part of the claim. A separate check (how-we-built-it/maxcw.c) found that no further weight-11 word can be added to the object: all 7726160 weight-11 words of length 26 are in the code or within distance 4 of a codeword.
- The code was not in Brouwer's table at the fetch above.

## Credits

- A. E. Brouwer, table of bounds on binary constant-weight codes: https://aeb.win.tue.nl/codes/Andw.html (the cell compared against, and the hosted start code).
- Warren Smith (label Smi in the table, "emails 2026-11-02, 17, 2026-12-21 with 1+4+3 codes"): the 13887-word code the table listed for A(26,6,11) when the chain began on 2026-12-22 (https://aeb.win.tue.nl/codes/cwc/d6/a26.6.11.13887H), the only code from outside the search in the ancestry of this code. The block structure and the generators of the order-625 group were read from his code, and its 15 complete orbits under that group started the chain. The hosted file has no licence statement, so it is not copied into this package.
- Masoud Alipour, pull request #1613 (13928 words, grown from the 13926-word code of #1547): the largest claim on this cell before this one. It is compared against here. No word or file of it was an input of this search.
- Denys Piven, pull request #1364 of this repository: ruin and recreate for this cell, the method that rr.cpp follows (rr.cpp itself is the contributor's own program).
- G. Schrimpf, J. Schneider, H. Stamm-Wilbrandt and G. Dueck, Record breaking optimization results using the ruin and recreate principle, J. Comput. Phys. 159 (2000) 139-171.
- D. V. Andrade, M. G. C. Resende and R. F. Werneck, Fast local search for the maximum independent set problem, J. Heuristics 18 (2012): the swap moves of the independent-set searches.
- B. Mounits, T. Etzion and S. Litsyn, Advances of Math. in Communications 1 (2007) 173-195: the upper bound 42017 (label Mo).
- Benjamin Meadows, independent researcher (programs, search, checking and packaging).
