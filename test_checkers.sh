#!/usr/bin/env bash
# Confirms that both checkers reject broken designs and codes. Run verify_all.sh first (it builds the C++ checkers).
cd "$(dirname "$0")" || exit 1
[ -x bin/verify2 ] && [ -x bin/verify_code2 ] || { echo "run ./verify_all.sh first (needs g++)"; exit 1; }
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT; fail=0
reject() { if "$@" >/dev/null 2>&1; then echo "FAIL accepted: $*"; fail=1; fi; }
for f in designs/*.txt; do
  IFS=_ read -r v k t b <<< "$(basename "$f" .txt)"
  sed 1d "$f" > "$tmp/missing"                       # one block removed
  { sed 1d "$f"; sed -n 2p "$f"; } > "$tmp/repeat"   # one block replaced by a copy of another
  { sed 1d "$f"; sed -n 1p "$f" | cut -d' ' -f2-; } > "$tmp/short"   # one block too small
  reject python3 src/verify.py "$v" "$k" "$t" "$tmp/missing"; reject bin/verify2 "$v" "$k" "$t" $((b-1)) "$tmp/missing"
  reject python3 src/verify.py "$v" "$k" "$t" "$tmp/repeat";  reject bin/verify2 "$v" "$k" "$t" "$b" "$tmp/repeat"
  reject python3 src/verify.py "$v" "$k" "$t" "$tmp/short";   reject bin/verify2 "$v" "$k" "$t" "$b" "$tmp/short"
done
for f in codes/*.txt; do
  IFS=_ read -r t b R n <<< "$(basename "$f" .txt)"
  sed 1d "$f" > "$tmp/missing"                       # one word removed
  { sed 1d "$f"; sed -n 2p "$f"; } > "$tmp/repeat"   # one word replaced by a copy of another
  { sed 1d "$f"; sed -n 1p "$f" | cut -c2-; } > "$tmp/short"   # one word too short
  reject python3 src/verify_code.py "$t" "$b" "$R" "$tmp/missing"; reject bin/verify_code2 "$t" "$b" "$R" $((n-1)) "$tmp/missing"
  reject python3 src/verify_code.py "$t" "$b" "$R" "$tmp/repeat";  reject bin/verify_code2 "$t" "$b" "$R" "$n" "$tmp/repeat"
  reject python3 src/verify_code.py "$t" "$b" "$R" "$tmp/short";   reject bin/verify_code2 "$t" "$b" "$R" "$n" "$tmp/short"
done
[ $fail = 0 ] && echo "OK both checkers rejected every broken design and code"
exit $fail
