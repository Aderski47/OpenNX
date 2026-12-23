#!/bin/sh
# Linux build. Install ziglang==0.13.0 with pip first.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$here/../dist"
python3 "$here/fonts.py" > "$here/../dist/font.h"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
if [ -n "${JPEG_ARCHIVE:-}" ]; then cp "$JPEG_ARCHIVE" src.tgz; else
 curl -fLsS https://www.ijg.org/files/jpegsrc.v9f.tar.gz -o src.tgz
fi
echo '04705c110cb2469caa79fb71fba3d7bf834914706e9641a4589485c1f832565b  src.tgz' | sha256sum -c -
tar xzf src.tgz
cd jpeg-9f
./configure --disable-shared >/dev/null
make -j4 libjpeg.la CC='python3 -m ziglang cc -target arm-linux-musleabi -mcpu=cortex_a9' CFLAGS='-Os -fno-sanitize=all' AR='python3 -m ziglang ar' RANLIB='python3 -m ziglang ranlib' >/dev/null
for name in nxstudio mockstudio; do
 flag=
 if [ "$name" = mockstudio ]; then flag=-DTEST_PIPE; fi
 python3 -m ziglang cc $flag -I. -I"$here/../dist" -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all "$here/scope.c" .libs/libjpeg.a -o "$here/../dist/$name"
done
