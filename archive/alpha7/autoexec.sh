#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A7.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A7 | Fn trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxview" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A7RUN.TXT" && mv -f "$d/A7RUN.TXT" "$d/A7LOG.TXT"
) </dev/null 2>/dev/null &
:
