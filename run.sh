#!/bin/sh
set -e
gcc -O2 -o solve16 solve16.c
nice -n 10 ./solve16 999999999 > results16.txt
cat results16.txt
python3 verify.py
