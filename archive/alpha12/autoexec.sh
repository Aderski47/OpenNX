#!/bin/sh
(
 cd / || exit 0
 d=/mnt/mmc/OPENNX
 [ -f "$d/A12.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 for f in nxstudio nxscope nxcheck9 nxedit nxview nxcal nxmeter nxfn nxopaque nxtouch nxpanel nxcheck; do
   [ ! -e "$d/$f" ] || exit 0
 done
 set -C
 (
   echo 'OpenNX A12 | Studio trial'
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   "$d/nxzebra" 2>&1
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A12RUN.TXT" && mv -f "$d/A12RUN.TXT" "$d/A12LOG.TXT"
) </dev/null 2>/dev/null &
:
