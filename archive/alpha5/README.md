# OpenNX Cinema Alpha 5 | Clip check

Experimental NX2000 read-only panel. No buttons change camera settings. This build removes the Alpha 4 exposure examples. It does not enable 1080p24. It reads the most recent MP4 it can identify on the card and separately samples saved camera preferences at startup. Neither is a live recording indicator.

## Test on a spare card

1. Back up your files. Check normal Samsung touch, recording, playback and shutdown first. Use a charged battery. Keep a short, known camera MP4 under DCIM in its normal numbered subfolder. Do not format a card with important footage.
2. With the camera off, remove only the previous OpenNX launcher and folder after preserving the logs. Copy the contents of SD_ROOT from the binary ZIP to the card root. Do not combine with other mods or update files. Eject safely.
3. Start normally. After about eight seconds, tap the amber readout to cycle average MP4 fps, frame size, file name, saved Expert mode, shutter, ISO and white balance. HIDE leaves Fn. EXIT closes. If invisible, avoid blind taps. The normal panel timeout is 60 seconds. If unresponsive, wait at least 100 seconds from startup and until all card activity ends. Stop testing if the camera does not return to normal.
4. Compare the file name with your intended clip. Compare SAVED pages with Samsung's own controls before changing anything. They may reflect a previous mode. Unknown values are unavailable. A saved shutter cannot confirm the preceding clip's shutter.
5. After EXIT and normal operation, set Expert > Manual in Samsung, select 1/50 and choose Movie Size 1920 x 810 24P if available. Make a short test, stop, verify playback and power off normally after writes finish. The next full startup that runs the script reads the new clip. The panel does not rescan during recording.
6. Save OPENNX/A5LOG.TXT before another successful launch replaces it. Report the file name, native menu values and any mismatch. The log includes the clip basename and selected preferences. Redact the name if private. An interrupted run leaves A5RUN.TXT and blocks further launches. Preserve this file if present. Disable with OPENNX/DISABLE.TXT or revert with a clean card. Never interrupt card writes.

## How it works

The scanner chooses the newest modification time among regular MP4 files one level under DCIM. Ties use the lexically higher path. A 4096-entry scan budget limits work. The first video track's sample durations and timescale yield average decode rate, rounded to three decimals. The size is the AVC sample entry width and height. No pixels or audio are decoded. Fragmented files, nonstandard metadata, other codecs and partial files may be unavailable. Variable timing can produce an average that differs from a menu label. The reader does not test for repeated images.

The launcher pipes one read-only prefman dump 1 to the application. The panel only decodes selected fields and never saves the full stream. Community preference mappings for NX2000 1.18 are provisional. Expert mode, saved M/S shutter from 1/25 to 1/4000, ISO step and white balance are candidates for hardware comparison. The firmware version is not auto-detected. No preference writes or Samsung application restarts. References include the [NX2000 community UI](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware) and [Samsung specifications](https://www.samsungmobilepress.com/media-assets/nx2000?tab=specs).

## Build and tests

Linux with DejaVu Sans, Python 3, Pillow, ziglang 0.13.0, FFmpeg with libx264 and QEMU user mode. From this directory run

    sh build.sh
    python3 media_test.py qemu-arm
    python3 test.py qemu-arm

The media test runs ARM code on generated MP4 fixtures with audio first, plus missing and damaged files and synthetic preferences. The display test uses simulated X events. No Alpha 5 hardware test yet. For a source build put ../dist/nxmeter and an empty A5.TXT marker into OPENNX and put autoexec.sh at card root. Include the MIT, musl and DejaVu notices with compiled distributions.
