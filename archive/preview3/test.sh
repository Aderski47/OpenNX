#!/bin/sh
set -eu
cd "$(dirname "$0")"
t=$(mktemp -d)
trap 'rm -rf "$t"' EXIT
echo 480,800 > "$t/virtual_size"
echo 32 > "$t/bits_per_pixel"
echo 1920 > "$t/stride"
echo test > "$t/P3.TXT"
sed "s|/mnt/mmc/OPENNX|$t|;s|/sys/class/graphics/fb0|$t|;s|/dev/fb0|$t/fb|;s/sleep 7/sleep 0/;s/sleep 2/sleep 0/;s/ \&$//" autoexec.sh > "$t/check"
python3 -c 'import sys; a=bytearray(1536000);a[400*1920:401*1920]=bytes(640)+bytes([255])*640+bytes([0,0,0,255])*80+bytes(320);sys.stdout.buffer.write(a)' > "$t/fb"
sh "$t/check"
test "$(grep -c '^400 0 160 80$' "$t/P3LOG.TXT")" = 14
test "$(grep -c '^24 0 0 0$' "$t/P3LOG.TXT")" = 14
grep END "$t/P3LOG.TXT"
: > "$t/fb"
sh "$t/check"
test ! -e "$t/P3RUN.TXT"
rm "$t/P3LOG.TXT"
sh "$t/check"
grep Incomplete "$t/P3RUN.TXT"
echo PASS
