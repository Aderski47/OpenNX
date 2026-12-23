#!/bin/sh
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/A14.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/A14RUN.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX A14 | frame"
  sleep 8 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  "$d/nxhud"
  rc=$?
  echo "END exit=$rc"
  exit "$rc"
 ) > "$d/A14RUN.TXT" 2>&1 && mv -f "$d/A14RUN.TXT" "$d/A14LOG.TXT"
) </dev/null 2>/dev/null &
:
