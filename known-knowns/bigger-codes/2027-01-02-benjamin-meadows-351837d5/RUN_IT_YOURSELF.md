# Run it yourself

From this folder, in a fresh shell (Python 3, standard library only):

```sh
sh verify-it-yourself/run_checks.sh
```

Expected output: see verify-it-yourself/RECEIPTS.md (the real output of one run). The last line is `PASS`.

The two steps can also be run one at a time:

```sh
python3 verify-it-yourself/check_cw.py object/A-26-6-11-13935words.txt 26 6 11 13935 13926 42017 351837d55deb8acb9e62283e4557bd32d1b8017d82c9c0249ba6230a201a27b1
python3 verify-it-yourself/planted_bugs.py object/A-26-6-11-13935words.txt 26 6 11 13935 13926 42017
```

check_cw.py arguments: code file, n, d, w, claimed size, table lower bound, table upper bound, expected sha256 (optional).

## Rebuild

No one-command rebuild is provided. how-we-built-it/ holds the programs that found the object and how-we-built-it/COMMANDS.md lists each step with its command, random seed and output size. The start codes and intermediate files are not included, and no end-to-end replay was run.
