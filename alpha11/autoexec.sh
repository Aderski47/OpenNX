#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A11.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxscope nxcheck9 nxedit nxview nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A11 | Studio trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxstudio" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A11RUN.TXT" && mv -f "$d/A11RUN.TXT" "$d/A11LOG.TXT"
) </dev/null 2>/dev/null &
:
