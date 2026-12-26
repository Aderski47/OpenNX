#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A6.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'A6 | manual comparison'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxcal" 2>&1
   echo "END exit=$?"
 ) > "$d/A6LOG.TXT"
) </dev/null 2>/dev/null &
:
