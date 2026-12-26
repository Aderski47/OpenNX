#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A5.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A5 | Fn trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   /usr/bin/prefman dump 1 2>/dev/null | "$d/nxmeter" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A5RUN.TXT" && mv -f "$d/A5RUN.TXT" "$d/A5LOG.TXT"
) </dev/null 2>/dev/null &
:
