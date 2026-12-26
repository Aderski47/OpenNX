#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p ../dist
python3 fonts.py > ../dist/font.h
cc -Wall -Wextra -O2 -I../dist panel.c -o ../dist/preview
python3 -m ziglang cc -I../dist -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all panel.c -o ../dist/nxpanel
