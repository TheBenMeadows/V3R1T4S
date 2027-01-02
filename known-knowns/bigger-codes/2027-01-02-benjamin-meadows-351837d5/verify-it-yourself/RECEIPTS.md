# Receipts

Real output of `sh verify-it-yourself/run_checks.sh`, run from the package folder on 2027-01-02 (Python 3 standard library; wall time 15.5 s):

```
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
```
