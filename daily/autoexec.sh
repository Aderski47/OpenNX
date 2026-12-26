#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/ENABLE.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 umask 077
 set -C
 echo "Daily 02 started" > "$d/DAILY.LOG" || exit 1
 sleep 8 || exit 1
 [ ! -e "$d/DISABLE.TXT" ] || exit 1
 t=/tmp/opennxdaily.$$
 mkdir "$t" || exit 1
 trap 'rm -f "$t/app" "$t/log"; rmdir "$t"' EXIT
 cp "$d/nxdaily" "$t/app" && chmod 700 "$t/app" || exit 1
 "$t/app" > "$t/log" 2>&1
 rc=$?
 [ -f "$d/DAILY.LOG" ] || exit 1
 cat "$t/log" >> "$d/DAILY.LOG"
 echo "END exit=$rc" >> "$d/DAILY.LOG"
) </dev/null >/dev/null 2>&1 &
:
