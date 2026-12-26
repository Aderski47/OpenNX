#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ ! -e "$d/A15LOG.TXT" ] && [ -f "$d/A15.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/A15RUN.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX A15 | mode comparison"
  sleep 8 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  "$d/nxgate"
  rc=$?
  echo "END exit=$rc"
  exit "$rc"
 ) > "$d/A15RUN.TXT" 2>&1 && mv -f "$d/A15RUN.TXT" "$d/A15LOG.TXT"
) </dev/null 2>/dev/null &
:
