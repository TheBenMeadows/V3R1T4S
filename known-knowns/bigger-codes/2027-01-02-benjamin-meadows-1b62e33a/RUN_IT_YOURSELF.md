# Run it yourself

From this folder, in a fresh shell (Python 3, standard library only):

```sh
sh verify-it-yourself/run_checks.sh
```

Expected output: see verify-it-yourself/RECEIPTS.md (the real output of one run). The last line is `PASS`.

The two steps can also be run one at a time:

```sh
python3 verify-it-yourself/check_cw.py object/A-21-4-7-6167words.txt 21 4 7 6167 6161 7518 1b62e33abc1c3a418661df40faf19484b3d5e8f3b22ce20124eff601b8107732
python3 verify-it-yourself/planted_bugs.py object/A-21-4-7-6167words.txt 21 4 7 6167 6161 7518
```

check_cw.py arguments: code file, n, d, w, claimed size, table lower bound, upper bound (here the Johnson bound 7518, since the table's d = 4 section prints no upper bounds), expected sha256 (optional).

## Rebuild

No one-command rebuild is provided. how-we-built-it/ holds the programs that found the object and how-we-built-it/COMMANDS.md lists each step with its command, random seed and output size. The start codes and intermediate files are not included, and no end-to-end replay was run.
