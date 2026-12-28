#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o code/bb code/bb.c
nice -n 10 python3 verify.py
nice -n 10 python3 verify2.py
nice -n 10 python3 code/test_small.py
echo "QUICK CHECKS PASS (full n=13/14/15 rerun: see README, ~tens of minutes)"
