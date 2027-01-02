# The record we beat: A(21,4,7)

Fetched with one plain curl request (curl's default User-Agent). Times are UTC.

| item | value |
|---|---|
| URL | https://aeb.win.tue.nl/codes/Andw.html |
| fetched (UTC) | 2027-01-02T15:31:47Z |
| HTTP status | 200 |
| Date header | Sat, 02 Jan 2027 15:31:46 GMT |
| Last-Modified header | Sat, 02 Jan 2027 05:25:57 GMT |
| ETag header | "20ec0-6640f7dc215f9" |
| Content-Length header | 134848 |
| sha256 of the fetched page | 1bb9fa895b601159b2ccaffd0d79bf93dcc0314f5d4051839fe03de7bc35c553 |

## Extracted cell

Section "Bounds on A(n,4,w)" ("For now, lower bounds only"), row n = 21, column w = 7 (the mirror cell A(21,4,14) is not listed separately). The cell as it appears in the page source:

```
<td>6161<sup>p</sup></td>
```

Lower bound **6161**, label p. The page's Constructions section reads "p: using partitions." and the note under the d = 4 table reads "p: using partitions, see [BSSS] and here. Most of these bounds are from the Brouwer-Etzion paper." No code file is linked for this cell. The d = 4 table prints no upper bound; the Johnson bound with both recursions is 7518 (21/7 x J(20,6) = 21/7 x 2506 = 7518 and 21/14 x J(20,7) = 21/14 x 5111, rounded down 7666; the minimum is 7518). The 6167-word code of this package exceeds the lower bound by 6 words.

## The source of the table's value

A. E. Brouwer and T. Etzion, Some new distance-4 constant weight codes (preprint dated 2010-02-18, published in Advances in Mathematics of Communications 5 (2011) 417-424), https://aeb.win.tue.nl/preprints/cw4p.pdf, fetched 2027-01-02T15:32:49Z, HTTP 200, sha256 4c0cdacc0d3963d050289f7f2430d0dee53e67d6f19aa7a3adbed18a9c67e8c5. Its section 4.1, "Improvements by Etzion & Bitan", contains "Example We show A(21, 4, 7) >= 6161": with n1 = 10 and n2 = 11, the products of partitions contribute 6125 words, using for the triples on 11 points the Etzion-Bitan partition (9 parts of size 17, one of size 3 and 9 of size 1), and A(10,4,5) = 36 words with a weight-2 tail are added. Its table lists 6161 for n = 21, w = 7.

## Other claims on this cell

Read through the GitHub API at 2027-01-02T15:32:01Z: searches of pull requests for "A(21,4,7)", "21,4,7", "21-4-7", "21,4,14" and "6167" found no claim on this cell. TROPHY_CASE.md on the main branch lists nothing for A(21,4,7) or A(21,4,14).

Outside this repository: the iTemple page of Bruno Marti, https://ibruno.es/en/itemple/, fetched once 2027-01-02T15:49:51Z (HTTP 200, sha256 b2c9457c21b7726b3ad770d177b67fc6e4ba7d118ba697ad1314ca853379dc74), has the row "A(21,4,7) Verified · to be published 6,161 6,239 +78". No code for that value was found in public, and the table does not list it. It is not a value in the table or in an arXiv paper, so it is outside the target's success criterion, but it is larger than the 6167 words here.
