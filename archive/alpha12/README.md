# OpenNX Alpha 12 • Zebra visibility test

Experimental Samsung NX2000 SD app targeting body 1.18. Tested in emulation only. No firmware installation or exposure changes. Leave ISO as chosen. The previous X11 screen samples were black, so live exposure monitoring remains unresolved.

## Quick test

1. Back up your card. Use a clean spare camera-formatted card without other mods. Copy the contents of SD_ROOT to the root of the card. Keep autoexec.sh next to the OPENNX folder. Insert with power off.
2. Boot and wait at least eight seconds. Tap SCOPE. No photograph is required. Look for TEST PATTERN / SYNTHETIC and OPENNX / WAVEFORM. The rightmost gray bar should carry diagonal black and amber stripes. A staircase should appear on the right.
3. Tap the left image twice to move from 95% through 90% to 70%. Expect three striped bars and 18144 marked pixels. Photograph the camera screen with your phone. Further taps cycle through 50%, off and 95%. Tap the graph to toggle histogram.
4. Optional JPEG switches to the latest saved camera JPEG at 95%. Use LOAD on the dashboard to refresh media. BARS returns to the synthetic test. Only the reduced preview is measured. A zero count means no preview pixels met the selected brightness threshold. This is a brightness estimate, not a calibrated IRE or sensor clipping measurement. Use trusted baseline JPEGs up to 24 MP and 32 MiB.
5. HOME returns to the dashboard. HIDE closes the panel until Fn. Use EXIT before shooting. If the panel is invisible or unresponsive, avoid blind taps and allow 160 seconds for timeout and cleanup. Wait for card activity to stop and turn off normally before removing the card.
6. Share OPENNX/A12LOG.TXT and the phone photo. Copy logs before repeating. If interrupted, preserve OPENNX/A12RUN.TXT instead. Its presence prevents relaunch. Use a clean card to return to stock behavior. Creating OPENNX/DISABLE.TXT also disables this launcher.

## Diagnostics

The log contains media filenames, exposure data, stored preferences, source, threshold, peak (0–255) and marked pixel counts. Bar readback compares a small area of our own X window with expected pixels. Even a full match cannot prove the physical display or access to the live feed. No screenshot is stored.

## Build and test

Use Linux with Python 3, ziglang 0.13.0, Pillow, DejaVu Sans, qemu-arm and FFmpeg with libx264. Run in the source directory without existing DCIM or mock.txt.

    sh build.sh
    python3 test.py qemu-arm
    python3 fixtures.py
    python3 test.py qemu-arm /tmp/demo

This software is based in part on the work of the Independent JPEG Group.
