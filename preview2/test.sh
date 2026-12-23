#!/bin/sh
set -eu
cd "$(dirname "$0")"
t=$(mktemp -d)
trap 'rm -rf "$t"' EXIT
echo 480,800 > "$t/virtual_size"
echo 32 > "$t/bits_per_pixel"
echo 1920 > "$t/stride"
echo test > "$t/P2.TXT"
sed "s|/mnt/mmc/OPENNX|$t|;s|/sys/class/graphics/fb0|$t|;s|/dev/fb0|$t/fb|;s/sleep 7/sleep 0/;s/sleep 1/sleep 0/;s/ \&$//" autoexec.sh > "$t/check"
python3 -c 'import sys;sys.stdout.buffer.write(bytes([10,20,30,255])*480*800)' > "$t/fb"
sh "$t/check"
test "$(grep -c 'means 10.0 20.0 30.0 255.0' "$t/P2LOG.TXT")" = 24
grep END "$t/P2LOG.TXT"
mv "$t/P2LOG.TXT" "$t/old"
sed -i 's/mode=mean/mode=cksum/' "$t/check"
sh "$t/check"
test "$(grep -c 'sum=' "$t/P2LOG.TXT")" = 24
: > "$t/fb"
sh "$t/check"
test ! -e "$t/P2RUN.TXT"
rm "$t/P2LOG.TXT"
sh "$t/check"
grep Incomplete "$t/P2RUN.TXT"
echo PASS
