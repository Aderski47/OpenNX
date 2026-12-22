#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A8.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxview nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A8 | Fn trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxedit" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A8RUN.TXT" && mv -f "$d/A8RUN.TXT" "$d/A8LOG.TXT"
) </dev/null 2>/dev/null &
:
