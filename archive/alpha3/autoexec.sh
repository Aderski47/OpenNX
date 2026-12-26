#!/bin/sh
(
 cd /mnt/mmc/OPENNX || exit 0
 [ -f A3.TXT ] && [ ! -e DISABLE.TXT ] || exit 0
 set -C
 exec > A3LOG.TXT || exit 0
 echo 'OpenNX Cinema A3 | one-shot trial'
 if [ -e nxtouch ] || [ -e nxpanel ] || [ -e nxcheck ]; then echo 'Mixed installation. Aborted.'; exit 0; fi
 sleep 8 || exit 1
 [ ! -e DISABLE.TXT ] || exit 0
 echo 'Starting display trial'
 ./nxopaque 2>&1
 echo "END exit=$?"
) </dev/null 2>/dev/null &
:
