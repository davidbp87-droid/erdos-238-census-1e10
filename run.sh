#!/bin/sh
set -eu
cd "$(dirname "$0")"
gcc -O3 -Wall -o census238 census238.c -lm
echo "== pilot 10^8 (R: 151 83 42 28 13 5 3) =="
nice -n 10 ./census238 100000000 | grep -E '^CKPT X=100000000 '
echo "== verifier =="
python3 verify.py
if [ "${FULL:-0}" = "1" ]; then
  nice -n 10 ./census238 10000000000 > /tmp/census238_new.log
  diff logs/census238.log /tmp/census238_new.log && echo "FULL census matches shipped log"
fi
echo "RUN.SH OK"
