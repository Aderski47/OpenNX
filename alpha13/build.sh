#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p ../dist
for target in nxguide mockguide; do
 flag=
 if [ "$target" = mockguide ]; then flag=-DTEST_PIPE; fi
 python3 -m ziglang cc $flag -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all guide.c -o "../dist/$target"
done
