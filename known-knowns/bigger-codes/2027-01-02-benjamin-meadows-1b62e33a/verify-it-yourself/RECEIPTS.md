# Receipts

Real output of `sh verify-it-yourself/run_checks.sh`, run from the package folder on 2027-01-02 (Python 3 standard library; wall time 3.1 s):

```
== exact check of the code against the table cell
file sha256 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
n = 21, d = 4, w = 7, words read: 6167
pairs checked: 19012861 (all of them)
distance distribution: 4:361978 6:2008844 8:5803160 10:6829704 12:3450909 14:558266
minimum distance: 4
table lower bound 6161, upper bound 7518, size 6167: margin over the lower bound 6
PASS
== planted bugs (each must be rejected)
planted bug: pair moved too close (word 1: 1 moved from position 1 to 0) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: changed weight (word 1, position 0, 0 -> 1) -> checker exit 1, last line FAIL (rejected, as required)
planted bug: duplicated word (word 1 written over the last word) -> checker exit 1, last line FAIL (rejected, as required)
PASS
PASS
```
