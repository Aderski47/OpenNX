#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/EDGE04.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 umask 077
 set -C
 echo "Edge 04 started" > "$d/EDGE04.LOG" || exit 1
 exec >> "$d/EDGE04.LOG" 2>&1
 [ ! -e "$d/DISABLE.TXT" ] || { echo disabled; exit 1; }
 t=/tmp/opennx04.$$
 mkdir "$t" || exit 1
 trap 'rm -f "$t/app"; rmdir "$t"' EXIT
 cp "$d/nxcontrol" "$t/app" && chmod 700 "$t/app" || exit 1
 echo "Launching ARM overlay"
 "$t/app"
 rc=$?
 echo "END exit=$rc"
) </dev/null >/dev/null 2>&1 &
:
