#!/bin/sh
# OpenNX 0.1.1 | MIT | one SD-only launch receipt
# No daemon, network, camera control, firmware write or external payload.
(
    dir=/mnt/mmc/OPENNX
    [ -f "$dir/ENABLE.TXT" ] || exit 0
    [ ! -f "$dir/DISABLE.TXT" ] || exit 0
    IFS= read -r flag < "$dir/ENABLE.TXT" || exit 0
    [ "$flag" = OPENNX-TEST-01 ] || exit 0
    log="$dir/BOOT.LOG"
    if [ -e "$log" ]; then
        [ -f "$log" ] || exit 0
        size=$(wc -c < "$log") || exit 0
        [ "$size" -lt 65408 ] || exit 0
    fi
    boot=unknown
    up=unknown
    if [ -r /proc/sys/kernel/random/boot_id ]; then
        read -r boot < /proc/sys/kernel/random/boot_id || boot=unknown
    fi
    if [ -r /proc/uptime ]; then
        read -r up rest < /proc/uptime || up=unknown
    fi
    stamp=$(date -u '+%Y-%m-%dT%H:%M:%SZ') || stamp=unknown
    printf 'OpenNX-0.1.1|%s|%s|%s\n' "$stamp" "$up" "$boot" >> "$log"
) 2>/dev/null
# Allow the stock startup sequence to continue even if writing failed.
:
