# OpenNX D1 | NX2000 display diagnostic

Alpha 1 has a user report of partly hidden overlays, lost touch and unavailable REC. Pause Alpha 1 testing. D1 is a separate one-shot check without a panel. It does not fix or reproduce the problem.

1. With the camera off and your media backed up, use a clean spare card. First check stock touch, a short REC clip, playback and shutdown. If any fails, stop here and report the stock symptoms. Do not combine D1 with Alpha 1, other launchers or firmware update files.
2. Copy the contents of the D1 ZIP's SD_ROOT to the clean card root. Confirm autoexec.sh and OPENNX are at the top level. Eject safely and start normally. No update menu or on-screen message is expected.
3. Wait 20 seconds and until card activity ends. Check touch, then a short native recording and playback if responsive. Shut down normally and wait for power-off before removing the card. Do not interrupt writes.
4. Send OPENNX/DEBUG.TXT plus stock and D1 results for split, touch, REC and shutdown. If the file is missing, report that and the card root filenames. If the file ends early, send it as is.
5. A previous DEBUG.TXT prevents another check. Archive and rename it to repeat. To remove D1, with the camera off use a clean card or remove just the D1 autoexec.sh and OPENNX folder after saving your log. Leave DCIM alone.

The launcher waits six seconds. The check has a four-second alarm. It only requests local X setup and XInputExtension availability. It does not capture images, touch coordinates, key events, device identifiers or media. MATCH means the display passes Alpha 1's initial format checks. It says nothing about stacking, real touch delivery or physical buttons. END exit=0 means the query finished. Codes 1 through 4 indicate connection, setup, incomplete transfer and extension reply errors respectively. 126/127 can indicate launch failure. No log can mean the script did not start or the card could not be written.

ARM emulation and simulated protocol tests only. Rebuild in this directory with ziglang 0.13.0 and Python 3.

    python3 -m ziglang cc -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all check.c -o nxcheck
    python3 -m ziglang cc -DTEST_PIPE -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all check.c -o testcheck
    python3 test.py qemu-arm ./testcheck

For source builds put nxcheck and a plain CHECK.TXT marker in OPENNX, with autoexec.sh at the card root. Include the musl notice and MIT license when redistributing.
