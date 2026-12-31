# New upper bounds for seven covering designs

A (v,k,t) covering design is a list of k-element blocks drawn from v points such that every t-element subset lies in at least one block. C(v,k,t) is the smallest possible number of blocks. This repository contains explicit designs for seven sizes, each with fewer blocks than the best we could find published.

| Size | Blocks here | Previous best | Method |
|---|---|---|---|
| C(15,5,4) | **291** | 294 | Prescribed symmetry, order 3 |
| C(20,5,3) | **130** | 133 | Prescribed symmetry, order 5 |
| C(20,5,4) | **1060** | 1061 | Prescribed symmetry, order 16 |
| C(22,8,4) | **147** | 152 | Prescribed symmetry, order 12 |
| C(22,14,5) | **31** | 33 | Weighted points |
| C(33,6,4) | **3248** | 3310 | Prescribed symmetry, order 224 |
| C(39,25,5) | **32** | 33 | Weighted points |

"Previous best" is the value on the [Covering Repository](https://www.coveringrepository.com/) on 31 December 2026. For all except C(20,5,4) it equals the value in the final release of Dan Gordon's [La Jolla Covering Repository](https://doi.org/10.5281/zenodo.24119701). For C(20,5,4) that release has 1063.

These are upper bounds only. We do not claim that any of them is optimal.

## Check the designs

```
git clone https://github.com/Man1ac-1773/covering-designs
cd covering-designs
./verify_all.sh
```

This takes a few seconds and needs only Python 3. If `g++` is installed, it also runs a second checker that works the opposite way round. The last line should be `ALL CHECKS THAT RAN PASSED`, with exit status 0. GitHub runs the same checks on every push.

A valid design is itself the proof of an upper bound, so checking the seven files settles the claims, and the search code does not have to be trusted. [docs/PROOF.md](docs/PROOF.md) sets out the full argument, including a much shorter check for two of the designs.

## Files

| Path | Contents |
|---|---|
| `results.json` | The claims in machine-readable form: parameters, block counts, previous values, methods, file checksums |
| `designs/v_k_t_blocks.txt` | The designs. One block per line, points numbered from 1, separated by spaces |
| `docs/PROOF.md` | What is claimed, why the check proves it, and what is not claimed |
| `verify_all.sh` | Runs every check |
| `test_checkers.sh` | Confirms that the checkers reject broken designs |
| `src/verify.py`, `src/verify2.cpp` | Two independent checkers |
| `src/structure.py` | Checks the symmetry and point classes described below |
| `symmetries/` | Generators of each symmetry group: images of points 0 to v-1, with generators separated by `:`. Subtract 1 from the points in `designs/` to match |
| `src/orbit.cpp`, `src/blob.cpp` | The search programs |

## What we compared against

All on 31 December 2026:

- the full table of the Covering Repository, and its list of recent improvements;
- the final La Jolla release;
- the covering designs in the GitHub and Zenodo links on Dan Gordon's [AI Results](https://dmgordon.org/AI_Results/) page, and in other public GitHub repositories of covering records that we could find.

None had a design as small as these for the seven sizes. The search was not exhaustive: some very large files were not opened, nor was one deposit that appeared that day ([25539693](https://doi.org/10.5281/zenodo.25539693)), and unpublished work is invisible to us. If you know of an earlier or better design, please open an issue.

## How they were found

**Prescribed symmetry.** Choose a group of permutations of the points and require the design to be unchanged by all of them. Blocks then come in whole orbits, which makes the search much smaller. A weighted local search (`src/orbit.cpp`) picks the orbits. The groups are:

- C(15,5,4): four 3-cycles rotating together, plus 3 fixed points.
- C(20,5,3): four 5-cycles rotating together.
- C(20,5,4): two 8-cycles rotating together, extended by multiplication by 3 modulo 8 on both, plus 4 fixed points.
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
bin/orbit 20 5 4 "$(cat symmetries/20_5_4.txt)" 60 1 out
bin/orbit 22 8 4 "$(cat symmetries/22_8_4.txt)" 60 1 out
bin/orbit 33 6 4 "$(cat symmetries/33_6_4.txt)" 60 1 out

# v k t class-sizes seconds seed print-if-at-most
bin/blob 22 14 5 2,2,2,2,2,2,2,1,1,1,1,1,1,1,1 60 1 31
bin/blob 39 25 5 4,4,3,3,3,3,3,2,2,2,2,2,2,2,2 60 1 32
```

The search is random, so a run can stop slightly above the numbers in the table. C(20,5,3) is the hardest: 3 of our 18 four-minute runs reached 130. For C(20,5,4), 4 of 5 one-minute runs reached 1060.

## Note on AI

These designs were found with AI-assisted search and checked by an independent program. They have not been peer reviewed.

## Licence

The code is under the [MIT licence](LICENSE). The designs, `results.json`, `symmetries/` and the documentation are under [CC BY 4.0](LICENSE-CC-BY-4.0.txt): you may reuse them with credit to this repository.
