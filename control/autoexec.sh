#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/CONTROL03.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 umask 077
 set -C
 echo "Control 03 started" > "$d/CONTROL03.LOG" || exit 1
 exec >> "$d/CONTROL03.LOG" 2>&1
 echo "Waiting 8 seconds"
 sleep 8 || exit 1
 [ ! -e "$d/DISABLE.TXT" ] || { echo disabled; exit 1; }
 t=/tmp/opennx03.$$
 mkdir "$t" || exit 1
 trap 'rm -f "$t/app"; rmdir "$t"' EXIT
 cp "$d/nxcontrol" "$t/app" && chmod 700 "$t/app" || exit 1
 echo "Launching ARM overlay"
 "$t/app"
 rc=$?
 echo "END exit=$rc"
) </dev/null >/dev/null 2>&1 &
:
