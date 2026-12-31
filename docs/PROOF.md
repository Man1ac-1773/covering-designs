# Proof of the seven bounds

## Statement

Let C(v,k,t) be the smallest number of k-element subsets ("blocks") of a v-element set such that every t-element subset lies in at least one block. Then

C(15,5,4) ≤ 291, C(20,5,3) ≤ 130, C(20,5,4) ≤ 1060, C(22,8,4) ≤ 147, C(22,14,5) ≤ 31, C(33,6,4) ≤ 3248, C(39,25,5) ≤ 32.

## What has to be shown

C(v,k,t) is a minimum, so a single valid design with b blocks proves C(v,k,t) ≤ b. For each file in `designs/` it is enough to check that:

1. it has exactly b lines, and each line is a set of k different points from 1 to v;
2. every t-element subset of the points lies in at least one line.

Both are finite checks, and `verify_all.sh` carries them out in full with no sampling. The design together with that check is the complete proof. How the design was found does not matter, so none of the search code has to be trusted.

## What has to be trusted

Only one correct checker. There are two, in different languages, and they work in opposite directions:

- `src/verify.py` goes through the blocks, collects every t-subset they contain, and compares the count with the binomial coefficient "v choose t".
- `src/verify2.cpp` goes through all "v choose t" subsets and looks for a block containing each one. It also rejects repeated blocks.

`test_checkers.sh` damages each design in three ways and confirms that both checkers reject every one. You can also write your own checker from the two conditions above in a few lines.

The proof is computational. It has not been formalised in a proof assistant such as Lean.

## A shorter argument for two of the designs

For C(22,14,5) and C(39,25,5) there is a check small enough to follow by hand in principle.

Split the points, in order, into 15 classes: sizes 2,2,2,2,2,2,2,1,1,1,1,1,1,1,1 for v = 22, and 4,4,3,3,3,3,3,2,2,2,2,2,2,2,2 for v = 39. Suppose that for every choice of 5 classes, some block contains all 5 completely. Any 5 points touch at most 5 classes. Add further classes if needed to make exactly 5, and the block containing those classes contains the 5 points. So the design covers every 5-subset.

That leaves "15 choose 5" = 3003 choices of classes to check, instead of 575,757 subsets for v = 39. `src/structure.py` checks them.

## A shorter check for the other five

Each of these designs is unchanged by a group of permutations, listed in `symmetries/`. If a t-subset is covered, so is each of its images under the group. It is therefore enough to check one t-subset from each orbit. `src/structure.py` confirms the symmetry and the group order. The two checkers do not use this shortcut.

## What is not claimed

- **Optimality.** These are upper bounds only. The Schönheim lower bounds are 273, 116, 1028, 116, 19, 2750 and 19, in the order of the statement above, and stronger lower bounds may be known.
- **Certain priority.** We looked for smaller published designs and found none, but such a search cannot be exhaustive. See the README for what was compared.
