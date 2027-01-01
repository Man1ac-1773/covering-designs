#!/usr/bin/env bash
# Checks everything. Needs Python 3; also runs the C++ checker if g++ is installed.
# Exit status 0 means every check that ran has passed.
cd "$(dirname "$0")" || exit 1
fail=0
echo "== files match the checksums in results.json"
python3 - <<'P' || fail=1
import json,hashlib,sys,os
J=json.load(open('results.json')); bad=[]; n=0
for folder,key,parts in (('designs','designs','v k t blocks'),('codes','covering_codes','t b R words')):
    D=J[key]; n+=len(D)
    for d in D:
        if hashlib.sha256(open(d['file'],'rb').read()).hexdigest()!=d['sha256'] or d['file']!=folder+'/'+'_'.join(str(d[p]) for p in parts.split())+'.txt': bad.append(d['file'])
    bad+=sorted(set(os.listdir(folder))-{os.path.basename(d['file']) for d in D})
print('FAIL %s'%bad if bad else 'OK %d files'%n); sys.exit(bool(bad))
P
echo "== checker 1: collect the t-subsets of every block (Python)"
for f in designs/*.txt; do
  IFS=_ read -r v k t b <<< "$(basename "$f" .txt)"
  python3 src/verify.py "$v" "$k" "$t" "$f" || fail=1
  [ "$(grep -c . "$f")" = "$b" ] || { echo "FAIL wrong block count in $f"; fail=1; }
done
echo "== checker 2: find a block for every t-subset (C++)"
if command -v g++ >/dev/null; then
  mkdir -p bin && g++ -O2 -std=c++17 -o bin/verify2 src/verify2.cpp || fail=1
  for f in designs/*.txt; do
    IFS=_ read -r v k t b <<< "$(basename "$f" .txt)"
    bin/verify2 "$v" "$k" "$t" "$b" "$f" || fail=1
  done
else echo "SKIPPED: g++ not found"; fi
echo "== covering codes, checker 1: grow outwards from the codewords (Python)"
for f in codes/*.txt; do
  IFS=_ read -r t b R n <<< "$(basename "$f" .txt)"
  python3 src/verify_code.py "$t" "$b" "$R" "$f" || fail=1
  [ "$(grep -c . "$f")" = "$n" ] || { echo "FAIL wrong word count in $f"; fail=1; }
done
echo "== covering codes, checker 2: compare every word with every codeword (C++)"
if command -v g++ >/dev/null; then
  g++ -O2 -std=c++17 -o bin/verify_code2 src/verify_code2.cpp || fail=1
  for f in codes/*.txt; do
    IFS=_ read -r t b R n <<< "$(basename "$f" .txt)"
    bin/verify_code2 "$t" "$b" "$R" "$n" "$f" || fail=1
  done
else echo "SKIPPED: g++ not found"; fi
echo "== claimed symmetry and classes"
python3 src/code_symmetry.py || fail=1
python3 src/structure.py || fail=1
[ $fail = 0 ] && echo "ALL CHECKS THAT RAN PASSED" || echo "SOMETHING FAILED"
exit $fail
