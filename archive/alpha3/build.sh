#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p ../dist
python3 fonts.py > ../dist/font.h
for name in nxopaque mockopaque; do
 flag=
 if [ "$name" = mockopaque ]; then flag=-DTEST_PIPE; fi
 python3 -m ziglang cc $flag -I../dist -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all touch.c -o ../dist/$name
done
