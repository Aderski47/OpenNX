# OpenNX Alpha 14 • Frame

Experimental NX2000 HUD for firmware 1.18. ARM emulation only for this build. Alpha 13 confirmed guide visibility and normal camera operation on one body. A14 adds touch targets. No firmware changes, live metering, exposure control or video mode changes.

## First run

Back up your files. Use a clean spare camera-formatted card without other launchers. Copy the contents of SD_ROOT to the root of the card (autoexec.sh and OPENNX alongside DCIM). Insert with power off. After about eight seconds look for the amber lines and small NX tab at mid-left. If absent, skip recording and wait for timeout. Use only short test clips.

1. Tap NX. Select 2.35, THIRDS and CENTER. Tap SAVE before recording and check the message. Tap BACK. Confirm Samsung Fn opens and closes normally.
2. Press the physical red button and verify Samsung's own REC indication. Record about 15 seconds and stop with the same button. Confirm Samsung has stopped. Note when MP4 WRITE appears and clears, and whether any guides disappear. Check playback for unwanted marks.
3. After card activity ends, tap NX and CLEAN 15s. All OpenNX graphics should disappear and return in 15 seconds. Tap NX and EXIT. Power off normally once writes finish. If unresponsive, avoid blind taps and give the overlay up to 210 seconds from boot to time out. The timer cannot stop a recording. Never pull power during a write.
4. Copy OPENNX/A14LOG.TXT before the next boot. A successful run replaces it. An interrupted session leaves A14RUN.TXT instead and blocks relaunch. Save that log before removing the marker. After a clean run the next boot starts A14 again with saved choices. To disable, place DISABLE.TXT in OPENNX or swap back to the original card with power off.

## Behavior

- Defaults to centered 720-pixel image width and 2.35:1 guides. Toggle 720 PX to 800 PX only for an edge-to-edge preview. The guide width is a manual assumption. Check framing against playback. Ratios, thirds and center only affect overlays.
- SAVE writes HUD.TXT on the card. RESET restores defaults in memory. Tap SAVE to keep them. Avoid saving during recording. The panel closes after 12 idle seconds. EXIT closes OpenNX for this boot. A14 has a three-minute trial timeout. Only NX and the open menu intercept taps. Keep Samsung controls accessible by closing the menu.
- MP4 WRITE shows recent file activity. Approximate time starts at first observed activity and updates every two seconds. It can appear late, persist about four seconds after the last observed change or disappear during buffering. Trust Samsung's recording indicator. Directory metadata only, up to 256 entries. No clip content is read.
- Logged X visibility 0 means clear, 1 partial and 2 obscured. It cannot confirm physical LCD contents. Report guide visibility, touch behavior, shutdown and badge timing with the log.

## Build

From this directory on Linux with Python, Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm, run sh build.sh and python3 test.py /usr/bin/qemu-arm (adjust path). Test uses simulated X11, dummy file activity and accelerated time. Add a second argument for a menu PNG. Copy ../dist/nxhud and an A14.TXT marker into SD_ROOT/OPENNX. Place autoexec.sh in SD_ROOT. Include license and musl and DejaVu notices.
