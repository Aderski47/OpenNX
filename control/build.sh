#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p ../dist
python3 fonts.py > ../dist/font.h
for target in nxcontrol mockcontrol; do
 flag=
 if [ "$target" = mockcontrol ]; then flag=-DTEST_PIPE; fi
 python3 -m ziglang cc -I../dist $flag -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all hud.c -o "../dist/$target"
done
