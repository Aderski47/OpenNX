#!/bin/sh
# OpenNX Cinema experimental SD launcher
(
    cd / || exit 0
    d=/mnt/mmc/OPENNX
    [ -f "$d/ENABLE.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
    mode=$(tr -d '\r' < "$d/MODE.TXT") || exit 0
    sleep 4
    [ ! -e "$d/DISABLE.TXT" ] || exit 0
    case "$mode" in
        CINEMA) exec "$d/nxpanel" ;;
        FILM)
            cd "$d/DARKROOM" || exit 0
            [ -f RUN.TXT ] && [ ! -e DONE.TXT ] || exit 0
            exec ./nxfilm > REPORT.TXT 2>&1 ;;
    esac
) </dev/null >/dev/null 2>&1 &
:
