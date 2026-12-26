#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/A13.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/A13LOG.TXT" ] || exit 0
 set -C
 (
   echo "OpenNX Alpha 13 | one shot"
   sleep 8 || exit 1
   [ ! -e "$d/DISABLE.TXT" ] || exit 1
   width=720
   if [ -f "$d/WIDE.TXT" ]; then width=800; fi
   "$d/nxguide" "$width"
   rc=$?
   echo "END exit=$rc"
   exit "$rc"
 ) > "$d/A13RUN.TXT" 2>&1 && mv "$d/A13RUN.TXT" "$d/A13LOG.TXT"
) </dev/null 2>/dev/null &
:
