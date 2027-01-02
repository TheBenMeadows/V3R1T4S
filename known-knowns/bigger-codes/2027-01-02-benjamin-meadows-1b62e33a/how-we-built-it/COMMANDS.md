# Commands (the recorded chain)

Each step: program, arguments, random seed, input, output size. All programs in this folder are the contributor's own. The C++ programs were compiled with `g++ -O3 -march=native -std=c++17`. `pfast21.cpp` includes the header by the path `/inputs/src/cwlib64.hpp`, where it sat in the search's working folder; to compile it elsewhere, change that include line to `#include "cwlib64.hpp"` (the header is in this folder). `rr.cpp` and `merge2.cpp` include `cwlib.hpp`; `rr.cpp` is byte for byte the ruin-and-recreate program of pull request #1567 of the same contributor (sha256 dcfb8fcc...). `ils_d4.cpp` is self-contained. `layer_scan_generic.py` needs numpy and scipy (`scipy.optimize.milp`, which calls HiGHS); their versions in the search environment were not recorded. Paths in the table are relative to the search's working folder.

| step | program and arguments | seed | input | output size |
|---|---|---|---|---|
| 0 | partition-product construction of Brouwer-Etzion 2011 section 4.1: products of partitions of length-10 and length-11 codes (construct_product.py, partitions_lib.py, analyze_products.py, with the Etzion-Bitan partition of the triples on 11 points), plus 36 words u * tail with a weight-2 tail; the short script that added the 36 tail words was not kept | deterministic | partition files from https://aeb.win.tue.nl/codes/andw.html; that site has no partition of the triples on 11 points, so the Etzion-Bitan partition (class sizes 17 x 9, 3, 1 x 9) was rebuilt from the description in the Brouwer-Etzion paper | 6161 |
| 1 | ils_d4 (ils_d4.cpp: iterated local search, random removals, full rescan of the weight-7 universe) | not recorded | the 6161-word code | 6162 (sha256 343cba4f42f0b73e8b1f20badd1c7470f883f35db24810ccb36d1580acfceb00) |
| 2 | rr 21 4 7 input6162.txt rr-default.txt --seed 210101 --rounds 1000000 --iters 20000 --every 100 (rr.cpp) | 210101 | 6162 | 6163, then 6165 (round 3661) |
| 3 | pfast21 cw-21-4-7.txt cand6165all.txt ... --seed 240001 (pfast21.cpp; q <= 4, anchors q1..3) | 240001 | the 6165-word code of step 2 (rr-6165.txt, copied to cw-21-4-7.txt); the elided arguments were not recorded | 6166 (positive step 3099286) |
| 4 | layer_scan_generic.py decomp6165.poscomp0.txt asc 3 1330 100 0 0 1 (exact integer program, HiGHS) | deterministic | decomposition of the 6165-word code | 6166 |
| 5 | merge2 21 4 7 promoted-6166-backup.txt poscomp-layer3-6166.txt cur-poscomp.txt (merge2.cpp, exact merge) | deterministic | the two 6166-word codes | 6167 |


The merge output with one added lineage comment line is the search's final file, sha256 b3ee94db65072b545ca2b28790432070314e77de1f4414575943e75302ddeced (6167 words). The object holds the same 6167 words in the same order, after a new header line.

maxcw.c (compile with `cc -O2`; usage `maxcw CODE n d w`) is the check behind the maximality statement in README.md. It marks every weight-w word within distance d - 2 of a codeword and counts the weight-w words that are neither marked nor in the code. On the object it reports 0 such words out of 116280. As a mutation check, the same program on the first 2998 words of the object reports 22510 addable words.

## What was not done

No end-to-end replay of the search was run. The start code, the intermediate files and the logs are not in this package. The random seed of step 1 was not recorded, so step 1 cannot be repeated exactly.
