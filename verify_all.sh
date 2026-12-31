#!/usr/bin/env bash
# Checks everything. Needs Python 3; also runs the C++ checker if g++ is installed.
# Exit status 0 means every check that ran has passed.
cd "$(dirname "$0")" || exit 1
fail=0
echo "== files match the checksums in results.json"
python3 - <<'P' || fail=1
import json,hashlib,sys,os
D=json.load(open('results.json'))['designs']
bad=[d['file'] for d in D if hashlib.sha256(open(d['file'],'rb').read()).hexdigest()!=d['sha256'] or d['file']!='designs/%d_%d_%d_%d.txt'%(d['v'],d['k'],d['t'],d['blocks'])]
extra=set(os.listdir('designs'))-{os.path.basename(d['file']) for d in D}
print('FAIL %s %s'%(bad,extra) if bad or extra else 'OK %d files'%len(D)); sys.exit(bool(bad or extra))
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
echo "== claimed symmetry and classes"
python3 src/structure.py || fail=1
[ $fail = 0 ] && echo "ALL CHECKS THAT RAN PASSED" || echo "SOMETHING FAILED"
exit $fail
