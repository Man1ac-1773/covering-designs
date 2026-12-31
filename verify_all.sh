#!/usr/bin/env bash
# Checks every design in designs/. Needs only Python 3.
cd "$(dirname "$0")" || exit 1
fail=0
for f in designs/*.txt; do
  IFS=_ read -r v k t b <<< "$(basename "$f" .txt)"
  python3 src/verify.py "$v" "$k" "$t" "$f" || fail=1
  [ "$(grep -c . "$f")" = "$b" ] || { echo "wrong ticket count in $f"; fail=1; }
done
exit $fail
