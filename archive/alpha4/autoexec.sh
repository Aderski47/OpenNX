#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A4.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A4 | Fn trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxfn" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A4RUN.TXT" && mv -f "$d/A4RUN.TXT" "$d/A4LOG.TXT"
) </dev/null 2>/dev/null &
:
