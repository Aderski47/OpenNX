#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A10.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxcheck9 nxedit nxview nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A10 | Exposure trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxscope" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A10RUN.TXT" && mv -f "$d/A10RUN.TXT" "$d/A10LOG.TXT"
) </dev/null 2>/dev/null &
:
