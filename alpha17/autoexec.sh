#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/A17.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/A17RUN.TXT" ] || exit 0
 umask 077
 set -C
 echo "Session started" > "$d/A17RUN.TXT" || exit 1
 sleep 8 || exit 1
 cd /tmp || exit 1
 t=/tmp/opennx17.$$
 mkdir "$t" || exit 1
 trap 'rm -f "$t/app" "$t/log"; rmdir "$t"' EXIT
 [ ! -e "$d/DISABLE.TXT" ] || exit 1
 cp "$d/nxcine" "$t/app" && chmod 700 "$t/app" || exit 1
 "$t/app" > "$t/log" 2>&1
 rc=$?
 [ -f "$d/A17RUN.TXT" ] || exit 1
 cat "$t/log" >> "$d/A17RUN.TXT" || exit 1
 echo "END exit=$rc" >> "$d/A17RUN.TXT"
 [ "$rc" = 0 ] && mv -f "$d/A17RUN.TXT" "$d/A17LOG.TXT"
) </dev/null >/dev/null 2>&1 &
:
