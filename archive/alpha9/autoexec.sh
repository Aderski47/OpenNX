#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A9.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxedit nxview nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A9 | Fn trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxcheck9" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A9RUN.TXT" && mv -f "$d/A9RUN.TXT" "$d/A9LOG.TXT"
) </dev/null 2>/dev/null &
:
