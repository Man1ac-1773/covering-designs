# New upper bounds for six covering designs

A (v,k,t) covering design is a list of k-element blocks drawn from v points such that every t-element subset lies in at least one block. C(v,k,t) is the smallest possible number of blocks. This repository contains explicit designs for six sizes, each with fewer blocks than the best we could find published.

| Size | Blocks here | Previous best | Method |
|---|---|---|---|
| C(15,5,4) | **291** | 294 | Prescribed symmetry, order 3 |
| C(20,5,3) | **130** | 133 | Prescribed symmetry, order 5 |
| C(22,8,4) | **147** | 152 | Prescribed symmetry, order 12 |
| C(22,14,5) | **31** | 33 | Weighted points |
| C(33,6,4) | **3248** | 3310 | Prescribed symmetry, order 224 |
| C(39,25,5) | **32** | 33 | Weighted points |

"Previous best" is the value on the [Covering Repository](https://www.coveringrepository.com/) on 31 December 2026. For all six it equals the value in the final release of Dan Gordon's [La Jolla Covering Repository](https://doi.org/10.5281/zenodo.24119701).

These are upper bounds only. We do not claim that any of them is optimal. We also checked public GitHub repositories of recent covering results and found nothing smaller, but that check was not exhaustive. In particular, we could not download [Zenodo record 25625788](https://zenodo.org/records/25625788), which lists 21 improved coverings, so we have not compared against it. If you know of an earlier or better design, please open an issue.

## Check the designs

```
./verify_all.sh
```

This needs only Python 3. Each file in `designs/` is named `v_k_t_blocks.txt` and has one block per line, with points numbered from 1. `src/verify.py` lists every t-subset of every block and confirms that all of them appear. It shares no code with the search programs.

## How they were found

**Prescribed symmetry.** Choose a group of permutations of the points and require the design to be unchanged by all of them. Blocks then come in whole orbits, which makes the search much smaller. A weighted local search (`src/orbit.cpp`) picks the orbits. The groups are:

- C(15,5,4): four 3-cycles rotating together, plus 3 fixed points.
- C(20,5,3): four 5-cycles rotating together.
- C(22,8,4): three 6-cycles rotating and reflecting together, plus 4 fixed points.
- C(33,6,4): the 32 translations of a 5-dimensional space over GF(2), extended by a symmetry of order 7, plus 1 fixed point.

**Weighted points.** Glue the points into classes and require every block to be a union of whole classes, topped up with arbitrary points if there is room. If every set of t classes is covered, so is every set of t points. The remaining problem is small, and `src/blob.cpp` searches it. The class sizes are:

- C(22,14,5): seven classes of 2 and eight of 1.
- C(39,25,5): two classes of 4, five of 3 and eight of 2.

## Run the search

```
mkdir -p bin out
g++ -O3 -march=native -std=c++17 -o bin/orbit src/orbit.cpp
g++ -O3 -march=native -std=c++17 -o bin/blob src/blob.cpp

# v k t generators seconds seed output-folder
bin/orbit 15 5 4 "$(cat symmetries/15_5_4.txt)" 60 1 out
bin/orbit 20 5 3 "$(cat symmetries/20_5_3.txt)" 240 1 out
bin/orbit 22 8 4 "$(cat symmetries/22_8_4.txt)" 60 1 out
bin/orbit 33 6 4 "$(cat symmetries/33_6_4.txt)" 60 1 out

# v k t class-sizes seconds seed print-if-at-most
bin/blob 22 14 5 2,2,2,2,2,2,2,1,1,1,1,1,1,1,1 60 1 31
bin/blob 39 25 5 4,4,3,3,3,3,3,2,2,2,2,2,2,2,2 60 1 32
```

The search is random, so a run can stop slightly above the numbers in the table. C(20,5,3) is the hardest: 3 of our 18 four-minute runs reached 130.

## Note on AI

These designs were found with AI-assisted search and checked by an independent program. They have not been peer reviewed.
