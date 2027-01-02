# Commands (the recorded chain)

Each step: program, arguments, random seed, input, output size and sha256 where recorded. All programs in this folder are the contributor's own. They were compiled with `g++ -O3 -march=native -std=c++17` (add `-pthread` for the threaded ones). `fastwindow.cpp`, `fastwindowz.cpp` and `fixedmis.cpp` include the header by the path `/inputs/src/cwlib64.hpp`, where it sat in the search's working folder; to compile them elsewhere, change that include line to `#include "cwlib64.hpp"` (the header is in this folder). `orb.cpp` and `rr.cpp` include `cwlib.hpp` and are byte for byte the programs of the same names in pull request #1547. The order-625 group <T, L, Q, B> of step 1 is built inside orb.cpp from its generators. groups/TL26.txt and groups/L26.txt list the elements of the groups <T, L> (order 25) and <L> (order 5) as permutations of the 26 coordinates. Paths in the table are relative to the search's working folder.

| step | program and arguments | seed | input | output size |
|---|---|---|---|---|
| 0 | download https://aeb.win.tue.nl/codes/cwc/d6/a26.6.11.13887H (Warren Smith) | | | 13887 (sha256 a4e03c8a2dc02bf86363d0ecd443c9dbbb40fd891bf543984b44c876f5691422, as fetched) |
| 1 | orb (orb.cpp) orbit model under the order-625 group <T, L, Q, B> on coordinates 1..25 (coordinate 0 fixed), started from the 15 complete orbits of step 0 | 11 | step 0 | 13135 (21 complete orbits plus 10 short-orbit words; sha256 0511bc0c8d7933b7130db19551ad81218ccba3119528f0d5f859a57643f0cad2) |
| 2 | rr (rr.cpp), small ruin with fill, round 16067 | 202 | 13135 | 13926 (sha256 85a0b8e3e58624b2f67326524b0a873bd252dfe93c48fa65fe7a067cbabde1a4; pull request #1547) |
| 3 | rr, small ruin, round 795 | 27202 | 13926 | 13927 (sha256 7716b3c0778046a3832a0f7e90631dae7cfa47c8848601c9a8ea04933091f7f6) |
| 4 | rr --iters 50000 --fmin 0.005 --fmax 0.03, no fill, round 21603 | 62001 | 13927 | 13928 (sha256 ca772b8061dd38ad3bf578b4bda44a58236249075b9919ecfe511b4f65ce296b) |
| 5 | fastwindow (fastwindow.cpp) mea-26-6-11-13928.txt TL26.txt seedpairs.txt seedpair --seed 6301001 --iters 15000 --reps 18 --unit orbit | 6301001 | 13928 | 13929 |
| 6 | fastwindowz (fastwindowz.cpp) best-13929.txt L26.txt scan29L.txt s29L --seed 7101001 --iters 15000 --reps 6 --unit orbit | 7101001 | 13929 | 13930 |
| 7 | fixedmis (fixedmis.cpp) mea-26-6-11-13928.txt TL26.txt best-13930.txt pack5 --seed 9301001 --iters 1000000 --threads 3 --mode 3 --soft 1 --orbitpct 80 --orbitdeep 5 | 9301001 | 13930 (start), 13928 (reference) | 13935 (sha256 df95f98a5384f25449164b8e7fedd95d43a0d127127766e05e856f549cd36e65, the search's final file with one lineage comment line) |


Inputs available to the search of steps 5-7: the codes of steps 1-4 (all ours) and the 8905-word A(25,6,11) code of pull request #1648 (ours), which was used only in a side search not in this chain.

The object holds the same 13935 words as the search's final file, in the same order, after a new header line.

maxcw.c (compile with `cc -O2`; usage `maxcw CODE n d w`) is the check behind the maximality statement in README.md. It marks every weight-w word within distance d - 2 of a codeword and counts the weight-w words that are neither marked nor in the code. On the object it reports 0 such words out of 7726160. As mutation checks, the same program reports exactly 1 addable word when the 5000th word of the object is deleted, and 16233 on the first 11999 words.

## What was not done

No end-to-end replay of the search was run. The start codes, the intermediate files and the logs are not in this package. Step 7 ran with 3 threads, so a repeat with the same seed may not give the same file.
