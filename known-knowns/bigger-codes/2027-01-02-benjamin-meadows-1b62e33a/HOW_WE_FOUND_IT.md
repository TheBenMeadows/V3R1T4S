# How we found it (contributor text, unverified)

Method: rebuild the table's 6161-word code from its published partition construction, then leave it by local search: an iterated local search, ruin and recreate with exact re-solves, an exchange search over outside words, and an exact merge of two codes from different runs.

The 6161-word start is the construction of Brouwer and Etzion (2011), section 4.1: partition products of length-10 and length-11 codes contributing 6125 words, with the Etzion-Bitan partition of the triples on 11 points, plus 36 words u * tail with a weight-2 tail. An iterated local search that removes a few words and rescans the whole weight-7 universe for replacements found 6162 on 2026-11-28. Ruin and recreate from 6162 gave 6163 and then 6165, and stalled there. An exchange search over low-conflict outside words found a positive exchange (23 insertions covering 22 removed words), giving 6166. A layer scan with an exact integer program gave a second 6166-word code, and an exact merge of the two gave 6167.

What did not work: orbit searches under cyclic and block-rotation groups of the 21 coordinates (the 6162-word code has almost no complete orbits under them), dense neutral exchange walks, and recombination of the incumbent with its images under affine maps of a 3 x 3 block (all 432 merges stayed at 6167).
