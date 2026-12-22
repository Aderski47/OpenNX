#!/bin/sh
# OpenNX D1. One attempt, no panel.
(
    cd /mnt/mmc/OPENNX || exit 0
    [ -f CHECK.TXT ] && [ ! -e DISABLE.TXT ] || exit 0
    set -C
    exec > DEBUG.TXT || exit 0
    echo 'OpenNX D1 | launcher started'
    if [ -f nxpanel ]; then echo 'Mixed installation. Stop.'; exit 0; fi
    echo 'Waiting 6 seconds'
    sleep 6 || exit 1
    [ ! -e DISABLE.TXT ] || exit 0
    if [ -e /tmp/.X11-unix/X0 ]; then echo 'X0 present'; else echo 'X0 missing'; fi
    if [ ! -f ./nxcheck ]; then echo 'Missing nxcheck'; exit 1; fi
    echo 'Starting ARM check'
    ./nxcheck
    rc=$?
    echo "END exit=$rc"
) </dev/null 2>/dev/null &
:
