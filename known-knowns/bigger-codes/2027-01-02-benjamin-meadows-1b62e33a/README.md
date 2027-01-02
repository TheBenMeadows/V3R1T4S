# constant-weight-codes: A(21,4,7) >= 6167

## What

The file object/A-21-4-7-6167words.txt (sha256 1b62e33a...) is a list of 6167 distinct binary words of length 21, each of weight 7, with minimum Hamming distance 4 (so A(21,4,14) >= 6167 by complement), which exceeds the lower bound 6161 of the A(21,4,7) cell as recorded in https://aeb.win.tue.nl/codes/Andw.html fetched at 2027-01-02T15:31:47Z (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT), and does not exceed the Johnson bound 7518 (the table's d = 4 section prints lower bounds only). No claim on this cell was found in this repository. Outside this repository, the iTemple page of Bruno Marti (https://ibruno.es/en/itemple/, read 2027-01-02T15:49:51Z) lists A(21,4,7) >= 6239 as "Verified · to be published", with no code file public and no entry in the table; if that code is published, it is larger than this one.

In numbers: 6167 words against the table's lower bound 6161 (label p, "using partitions"), a margin of 6 words. This package contains one object: object/A-21-4-7-6167words.txt (one word per line as 21 characters 0/1, character i = coordinate i, after `#` comment lines).

How it was made, in short (details in how-we-built-it/COMMANDS.md): the search started from a 6161-word code that this contributor rebuilt with the partition construction of Brouwer and Etzion (Some new distance-4 constant weight codes, 2011, section 4.1, the example A(21,4,7) >= 6161, after Etzion and Bitan). An iterated local search raised it to 6162; Ruin and recreate gave 6163 and 6165, an exchange search gave 6166, and an exact merge of two 6166-word codes gave 6167. The object shares 6048 words with the 6162-word code.

## Check it yourself

```sh
sh verify-it-yourself/run_checks.sh
```

Expected last line: `PASS`. It needs only the Python 3 standard library, and one run took 3.1 seconds of wall time on a laptop (verify-it-yourself/RECEIPTS.md). It checks the object's sha256, the word length, the alphabet, the weight of every word, distinctness and the Hamming distance of all 19012861 pairs, and compares the size with the table's lower bound and the Johnson bound (typed into run_checks.sh from the-record-we-beat/RECORD.md; the script does not read the table); then it runs three planted-bug copies (a pair moved to distance 2, a word of the wrong weight, a duplicated word), each of which must be rejected. Details: RUN_IT_YOURSELF.md.

## Compared to

| source | cell | lower bound / value | upper bound | URL | read (UTC) |
|---|---|---|---|---|---|
| Brouwer's table (Last-Modified Sat, 02 Jan 2027 05:25:57 GMT) | A(21,4,7) = A(21,4,14) | 6161 (label p) | none printed; Johnson bound 7518 | https://aeb.win.tue.nl/codes/Andw.html | 2027-01-02T15:31:47Z |
| A. E. Brouwer and T. Etzion, Some new distance-4 constant weight codes, Adv. Math. Commun. 5 (2011) 417-424, section 4.1 | A(21,4,7) | 6161 | | https://aeb.win.tue.nl/preprints/cw4p.pdf | 2027-01-02T15:32:49Z |

The table links no code file for this cell; the label p refers to the partition construction, and the table's d = 4 notes say "Most of these bounds are from the Brouwer-Etzion paper". That paper's section 4.1 gives the construction of the 6161-word code (partition products contributing 6125 words, plus 36 words with a weight-2 tail). TROPHY_CASE.md lists nothing for this cell. Details, including the page's sha256 and the extracted cell: the-record-we-beat/RECORD.md.

The arXiv papers named in the target's success criterion do not give a value above the table for this cell: arXiv:2607.19550 treats d = 6 cells only, and no d = 4 cell of the table has the label E of arXiv:2608.13906 (panel/criterion.md).

## Not claimed

- Not an optimal code. The Johnson bound is 7518 (both recursions, A(n,4,w) <= min(floor(n/w x A(n-1,4,w-1)), floor(n/(n-w) x A(n-1,4,w))), from A(n,4,1) = 1).
- Only A(21,4,7) (and its complement cell A(21,4,14)).
- Not a new method: partition products, iterated local search, ruin and recreate with a maximum-independent-set re-solve, and exchange searches are known techniques, and the programs in how-we-built-it/ were written by the contributor.
- No end-to-end replay of the search was run for this package (how-we-built-it/COMMANDS.md).
- Maximality is not part of the claim. A separate check (how-we-built-it/maxcw.c) found that no further weight-7 word can be added to the object: all 116280 weight-7 words of length 21 are in the code or within distance 2 of a codeword.
- The code was not in Brouwer's table at the fetch above.

## Credits

- A. E. Brouwer, table of bounds on binary constant-weight codes: https://aeb.win.tue.nl/codes/Andw.html (the cell compared against), and the partition files at https://aeb.win.tue.nl/codes/andw.html used by the start construction.
- A. E. Brouwer and T. Etzion, Some new distance-4 constant weight codes, Advances in Mathematics of Communications 5 (2011) 417-424 (https://aeb.win.tue.nl/preprints/cw4p.pdf): the construction of the 6161-word code that the table lists and that this search started from.
- T. Etzion and S. Bitan, On the chromatic number, colorings, and codes of the Johnson graph, Discrete Applied Mathematics 70 (1996) 163-175: the partition of the triples on 11 points and the tail augmentation used in that construction.
- A. E. Brouwer, J. B. Shearer, N. J. A. Sloane and W. D. Smith, A new table of constant weight codes, IEEE Trans. Inform. Theory 36 (1990) 1334-1380: the partition construction.
- Denys Piven, pull request #1364 of this repository: ruin and recreate for constant-weight codes, the method that rr.cpp follows (rr.cpp itself is the contributor's own program).
- G. Schrimpf, J. Schneider, H. Stamm-Wilbrandt and G. Dueck, Record breaking optimization results using the ruin and recreate principle, J. Comput. Phys. 159 (2000) 139-171.
- D. V. Andrade, M. G. C. Resende and R. F. Werneck, Fast local search for the maximum independent set problem, J. Heuristics 18 (2012): the swap moves of the independent-set searches.
- Benjamin Meadows, independent researcher (programs, search, checking and packaging).
