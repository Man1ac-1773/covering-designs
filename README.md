# New upper bounds for covering designs and covering codes

This repository contains nine covering designs and seven mixed covering codes. Each was smaller than the best we could find published on the dates given below. All sixteen can be checked in a few seconds with `./verify_all.sh`.

These are upper bounds only. We do not claim that any of them is optimal.

## Covering designs

A (v,k,t) covering design is a list of k-element blocks drawn from v points such that every t-element subset lies in at least one block. C(v,k,t) is the smallest possible number of blocks.

| Size | Blocks here | Previous best | Method |
|---|---|---|---|
| C(14,5,4) | **228** | 229 | Prescribed symmetry, order 3 |
| C(15,5,4) | **291** | 294 | Prescribed symmetry, order 3 |
| C(18,7,6) | **3204** | 3228 | Prescribed symmetry, order 16 |
| C(20,5,3) | **130** | 133 | Prescribed symmetry, order 5 |
| C(20,5,4) | **1060** | 1061 | Prescribed symmetry, order 16 |
| C(22,8,4) | **147** | 152 | Prescribed symmetry, order 12 |
| C(22,14,5) | **31** | 33 | Weighted points |
| C(33,6,4) | **3248** | 3310 | Prescribed symmetry, order 224 |
| C(39,25,5) | **32** | 33 | Weighted points |

"Previous best" is the value on the [Covering Repository](https://www.coveringrepository.com/) on 31 December 2026. For all except C(18,7,6) and C(20,5,4) it equals the value in the final release of Dan Gordon's [La Jolla Covering Repository](https://doi.org/10.5281/zenodo.24119701). That release has 3246 for C(18,7,6) and 1063 for C(20,5,4).

When we read the Covering Repository again on 2 January 2027, it listed 32 for C(39,25,5), equal to ours. The other eight values had not changed.

## Mixed covering codes

Take all words of t ternary digits (0, 1, 2) followed by b binary digits (0, 1). A covering code of radius R is a list of such words with this property: every word differs from at least one word in the list in at most R positions. K(t,b,R) is the smallest possible number of words. This is also known as the football pool problem, with t three-way matches and b two-way matches.

| Case | Words here | Previous best | Known lower bound | Previous best credited to |
|---|---|---|---|---|
| K(1,12,1) | **990** | 992 | 869 | Bertolo, Santisi and co-authors (2003–2009) |
| K(2,8,1) | **228** | 232 | 187 | Östergård and Hämäläinen (1997) |
| K(5,4,3) | **20** | 21 | 13 | Östergård and Hämäläinen (1997) |
| K(5,5,1) | **621** | 624 | 509 | Bertolo, Östergård and Weakley (2004) |
| K(6,6,2) | **504** | 513 | 290 | Östergård and Hämäläinen (1997) |
| K(7,4,1) | **2262** | 2304 | 1864 | Östergård and Hämäläinen (1997) |
| K(8,2,2) | **285** | 288 | 167 | Hämäläinen and Rankinen (1991) |

The previous bounds and credits are from [Kéri's tables](https://old.sztaki.hu/~keri/codes/index.htm), read on 1 January 2027. Those tables were last modified in November 2011.

## Check the results

```
git clone https://github.com/Man1ac-1773/covering-designs
cd covering-designs
./verify_all.sh
```

This takes a few seconds and needs only Python 3. If `g++` is installed, it also runs a second checker that works the opposite way round. The last line should be `ALL CHECKS THAT RAN PASSED`, with exit status 0. GitHub runs the same checks on every push.

A valid design or code is itself the proof of an upper bound, so checking the sixteen files settles the claims, and the search code does not have to be trusted. [docs/PROOF.md](docs/PROOF.md) sets out the full argument, including a much shorter check for two of the designs.

## Files

| Path | Contents |
|---|---|
| `results.json` | The claims in machine-readable form: parameters, block counts, previous values, methods, file checksums |
| `designs/v_k_t_blocks.txt` | The designs. One block per line, points numbered from 1, separated by spaces |
| `codes/t_b_R_words.txt` | The covering codes. One word per line: t ternary digits, then b binary digits |
| `docs/PROOF.md` | What is claimed, why the check proves it, and what is not claimed |
| `verify_all.sh` | Runs every check |
| `test_checkers.sh` | Confirms that the checkers reject broken designs and codes |
| `src/verify.py`, `src/verify2.cpp` | Two independent checkers for the designs |
| `src/verify_code.py`, `src/verify_code2.cpp` | Two independent checkers for the codes |
| `src/structure.py` | Checks the symmetry and point classes of the designs |
| `src/code_symmetry.py` | Checks the symmetry of the codes, which is listed in `results.json` |
| `symmetries/` | Generators of each symmetry group: images of points 0 to v-1, with generators separated by `:`. Subtract 1 from the points in `designs/` to match |
| `src/orbit.cpp`, `src/blob.cpp`, `src/mix.cpp` | The search programs |

## What we compared against

For the designs, on 31 December 2026, and for C(14,5,4) and C(18,7,6) on 1 January 2027 (we read the full table again on 2 January):

- the full table of the Covering Repository, and its list of recent improvements;
- the final La Jolla release;
- the covering designs in the GitHub and Zenodo links on Dan Gordon's [AI Results](https://dmgordon.org/AI_Results/) page, and in other public GitHub repositories of covering records that we could find.

For the codes, on 1 January 2027 (for K(1,12,1) and K(6,6,2), we checked the GitHub repositories on 2 January):

- [Kéri's tables](https://old.sztaki.hu/~keri/codes/index.htm);
- public GitHub repositories of covering-code results that we could find, and web searches for newer papers.

On those dates, none had a design or code as small as these for the sixteen cases. We have not read the papers credited with the earlier codes; we rely on Kéri's tables for their values. The search was not exhaustive: some very large files were not opened, nor was one deposit that appeared that day ([25539693](https://doi.org/10.5281/zenodo.25539693)), and unpublished work is invisible to us. If you know of an earlier or better result, please open an issue.

## How they were found

**Prescribed symmetry.** Choose a group of permutations of the points and require the design to be unchanged by all of them. Blocks then come in whole orbits, which makes the search much smaller. A weighted local search (`src/orbit.cpp`) picks the orbits. The groups are:

- C(14,5,4): three 3-cycles rotating together, plus 5 fixed points.
- C(15,5,4): four 3-cycles rotating together, plus 3 fixed points.
- C(18,7,6): two 8-cycles rotating together, extended by multiplication by 5 modulo 8 on both, plus 2 fixed points.
- C(20,5,3): four 5-cycles rotating together.
- C(20,5,4): two 8-cycles rotating together, extended by multiplication by 3 modulo 8 on both, plus 4 fixed points.
- C(22,8,4): three 6-cycles rotating and reflecting together, plus 4 fixed points.
- C(33,6,4): the 32 translations of a 5-dimensional space over GF(2), extended by a symmetry of order 7, plus 1 fixed point.

**Weighted points.** Glue the points into classes and require every block to be a union of whole classes, topped up with arbitrary points if there is room. If every set of t classes is covered, so is every set of t points. The remaining problem is small, and `src/blob.cpp` searches it. The class sizes are:

- C(22,14,5): seven classes of 2 and eight of 1.
- C(39,25,5): two classes of 4, five of 3 and eight of 2.

**Covering codes.** The codes also have prescribed symmetry, here a mixture of moving coordinates and renaming digits. `src/mix.cpp` tries many random symmetry groups and runs a weighted local search on each. Coordinates are numbered from 1:

- K(1,12,1), order 2: flip every binary coordinate except 3, 8, 9 and 10.
- K(5,4,3), order 2: swap coordinates 2 and 3, 4 and 5, 6 and 7, 8 and 9.
- K(5,5,1), order 3: add 1 modulo 3 to coordinates 1 and 2, and add 2 modulo 3 to coordinates 3, 4 and 5.
- K(2,8,1), order 2: swap coordinates 3 and 9, 4 and 5, 6 and 10, then flip coordinates 3, 6, 7, 8, 9 and 10.
- K(6,6,2), order 24, from two generators: swap the digits 0 and 1 in coordinates 3 and 6 while flipping coordinates 9 to 11; and cycle the coordinates 1→3→6→1, 7→9→12→7 and 8→11→10→8.
- K(7,4,1), order 6: add 1 modulo 3 to coordinates 1 and 3, add 2 modulo 3 to coordinate 4, and flip coordinates 8 to 11.
- K(8,2,2), order 15: move coordinates 1, 7, 8, 2 and 4 round in a 5-cycle and rename their digits, and add 1 or 2 modulo 3 to coordinates 3 and 5. Coordinates 6, 9 and 10 are unchanged. The exact renaming is in `results.json`.

## Run the search

```
mkdir -p bin out
g++ -O3 -march=native -std=c++17 -o bin/orbit src/orbit.cpp
g++ -O3 -march=native -std=c++17 -o bin/blob src/blob.cpp
g++ -O3 -march=native -std=c++17 -o bin/mix src/mix.cpp

# v k t generators seconds seed output-folder
bin/orbit 14 5 4 "$(cat symmetries/14_5_4.txt)" 60 1 out
bin/orbit 15 5 4 "$(cat symmetries/15_5_4.txt)" 60 1 out
bin/orbit 18 7 6 "$(cat symmetries/18_7_6.txt)" 60 1 out
bin/orbit 20 5 3 "$(cat symmetries/20_5_3.txt)" 240 1 out
bin/orbit 20 5 4 "$(cat symmetries/20_5_4.txt)" 60 1 out
bin/orbit 22 8 4 "$(cat symmetries/22_8_4.txt)" 60 1 out
bin/orbit 33 6 4 "$(cat symmetries/33_6_4.txt)" 60 1 out

# v k t class-sizes seconds seed print-if-at-most
bin/blob 22 14 5 2,2,2,2,2,2,2,1,1,1,1,1,1,1,1 60 1 31
bin/blob 39 25 5 4,4,3,3,3,3,3,2,2,2,2,2,2,2,2 60 1 32

# t b R seconds seed save-if-at-most output-folder; GROUP picks one symmetry, omit it to try random ones
GROUP=4076159043110970438 bin/mix 2 8 1 40 1 232 out
GROUP=1542308235403882022 bin/mix 5 4 3 40 1 21 out
GROUP=3485636876050306548 bin/mix 5 5 1 40 1 624 out
GROUP=5584194329465914335 bin/mix 6 6 2 60 1 513 out
# the last three numbers raise the limit on problem size, which these two larger cases need
GROUP=8654257433172985981 bin/mix 1 12 1 1200 1 992 out 4 30 8000
GROUP=1778489149994720752 bin/mix 7 4 1 90 2 2304 out 4 30 8000
GROUP=4577437130874155934 bin/mix 8 2 2 40 1 288 out
```

The search is random, so a run can stop slightly above the numbers in the tables. If it does, try another seed or a longer time limit. C(20,5,3), C(20,5,4) and K(5,5,1) are the most likely to need several tries. For C(18,7,6), short runs tend to stop at 3224 or higher, so reaching 3204 may take many. For K(1,12,1), our one-minute runs stopped at 992, so 990 needs longer.

## Note on AI

These designs and codes were found with AI-assisted search and checked by independent programs. They have not been peer reviewed.

## Licence

The code is under the [MIT licence](LICENSE). The designs, the codes, `results.json`, `symmetries/` and the documentation are under [CC BY 4.0](LICENSE-CC-BY-4.0.txt): you may reuse them with credit to this repository.
