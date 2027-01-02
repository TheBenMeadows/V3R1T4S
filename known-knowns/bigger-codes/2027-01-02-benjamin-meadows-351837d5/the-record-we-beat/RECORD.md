# The record we beat: A(26,6,11)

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

Section "Bounds on A(n,6,w)", row n = 26, column w = 11 (the mirror cell A(26,6,15) is not listed separately). The cell as it appears in the page source:

```
<td><a href="cwc/d6/a26.6.11.13926H">13926</a><sup>Mea</sup>-42017<sup>Mo</sup></td>
```

Lower bound **13926** (label Mea; the page's entry for that label begins "Mea: Benjamin Meadows,"), upper bound **42017** (label Mo: Mounits, Etzion and Litsyn 2007). The 13935-word code of this package exceeds the lower bound by 9 words.

## The table's code for the cell

| item | value |
|---|---|
| URL | https://aeb.win.tue.nl/codes/cwc/d6/a26.6.11.13926H |
| fetched (UTC) | 2027-01-02T15:32:48Z |
| HTTP status | 200 |
| sha256 | ef7a197b5abc22f9d3bc0d726ce50f12a200bdc244102606fcaa6d1937f2eb35 |

Read as 26-digit binary expansions of its hexadecimal numbers (most significant bit = coordinate 0), it is word for word the 13926-word code of pull request #1547 of this repository (sha256 85a0b8e3e58624b2f67326524b0a873bd252dfe93c48fa65fe7a067cbabde1a4), the same contributor's code. The object of this package shares 13481 of its 13935 words with it.

## Other claims on this cell

Read through the GitHub API at 2027-01-02T15:32:01Z:

- Pull request #1613, "[claim] constant-weight-codes: A(26,6,11) >= 13928 (table 13926)", by Masoud Alipour (masoud-al), opened 2026-12-27T02:13Z, open (draft, not merged). Its credits say its seed is the 13926-word code of pull request #1547 ("Seed credit goes to Benjamin Meadows"). The object of this package shares 13468 words with its code (object/code.txt at head commit 65d6b9b0265eff1060233a44b450605e4ac42066, sha256 a8d364e6ebeba2b5d7f50500fb9122944f9f48f311ae06da7bfbfcd93db52a58, hexadecimal words read most significant bit first).
- Pull request #1547, "[claim] constant-weight-codes: A(26,6,11) >= 13926 (table 13887)", by Benjamin Meadows, opened 2026-12-23T16:34Z, open (draft, not merged). This claim supersedes it.
- Closed: #1396 (12724, Masoud Alipour, closed 2026-12-27), #1544 (13920, Benjamin Meadows), #1517, #1448, #1445, #1316, #1276 (Benjamin Meadows), #1439, #1384, #1364 (Denys Piven). Merged: #1460 (12741) and #1425 (12726), Benjamin Meadows.
- TROPHY_CASE.md on the main branch lists A(26,6,11) >= 12222.
- Searches of pull requests for "A(26,6,11)", "26,6,11", "26-6-11", the mirror cell "26,6,15" and every size from 13929 to 13935 found no other claim on this cell and no claim above 13928.
- Outside this repository, the same 13928-word code as #1613 is also in the GitHub repository DenysPiven/constant-weight-codes (codes/d6/a26.6.11.13928.txt); nothing larger is there.
