#!/bin/sh
(
 cd /mnt/mmc/OPENNX || exit 0
 [ -f A2.TXT ] && [ ! -e DISABLE.TXT ] || exit 0
 set -C
 exec > A2LOG.TXT || exit 0
 echo 'OpenNX Cinema A2 | one-shot trial'
 if [ -e nxpanel ] || [ -e nxcheck ]; then echo 'Mixed installation. Aborted.'; exit 0; fi
 sleep 8 || exit 1
 [ ! -e DISABLE.TXT ] || exit 0
 echo 'Starting display trial'
 ./nxtouch 2>&1
 echo "END exit=$?"
) </dev/null 2>/dev/null &
:
