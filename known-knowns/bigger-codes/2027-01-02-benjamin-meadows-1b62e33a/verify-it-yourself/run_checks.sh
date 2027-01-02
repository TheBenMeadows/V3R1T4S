#!/bin/sh
# Run from the package folder: sh verify-it-yourself/run_checks.sh
# Last line: PASS or FAIL. The d = 4 table prints no upper bound; 7518 is the Johnson bound.
ok=1
echo "== exact check of the code against the table cell"
python3 verify-it-yourself/check_cw.py object/A-21-4-7-6167words.txt 21 4 7 6167 6161 7518 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732 || ok=0
echo "== planted bugs (each must be rejected)"
python3 verify-it-yourself/planted_bugs.py object/A-21-4-7-6167words.txt 21 4 7 6167 6161 7518 || ok=0
if [ "$ok" = 1 ]; then echo PASS; else echo FAIL; exit 1; fi
