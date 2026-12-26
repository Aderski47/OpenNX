# OpenNX Daily 01 | NX2000 1.18

Experimental three-minute trial. ARM simulation only. Keep your working card for regular shoots. Earlier Alpha 19 froze a camera and remains withdrawn. This separate variant derives from Alpha 17. It leaves the physical keys, exposure settings, brightness, playback and recording to Samsung. It never reads DCIM. The launcher writes one session log. No film processing or firmware installation.

## Optional one-session check

1. Use a backed-up, spare, camera-formatted microSD with no other startup files or firmware updates. Do not merge with Film Studio or earlier OpenNX versions. If you have only your working card, skip this test.
2. On Windows extract the archive to your computer. Copy the contents of SD_ROOT to the spare card beside DCIM. In OPENNX rename OFF.TXT to ENABLE.TXT with extensions visible. Eject safely and insert with power off.
3. Start in shooting mode. Allow about 8 seconds for NX at mid-left. Tap NX, try FRAME and FOCUS, then LIVE. Check Samsung Fn touch response. No new footage needed. Tap NX then EXIT NX before switching off normally. If NX is missing or unresponsive avoid blind taps and allow four minutes for the watchdog. Never interrupt a card write. The timeout cannot guarantee recovery from a camera hang.
4. After normal shutdown check OPENNX/DAILY.LOG on the PC. END exit=0 indicates normal overlay exit. Even a partial log blocks another launch. Stop testing after any abnormal response. Return to the original card with power off. No changes to internal firmware are intended.

## Controls

Only the NX tab and open menu accept touches. Menu returns to live view after 12 seconds idle. The overlay exits after 180 seconds or earlier on error or event limit. There is no recording detector. Close the menu before shooting so Samsung indicators remain visible.

- FRAME cycles off, 2.35, 2.39, 9:16, 16:9 and 1.85. 720/800 sets assumed preview width. THIRDS follows the frame. CENTER marks the center. CLEAR removes guides. These are composition references for later edits. Confirm actual framing in playback.
- TIMER starts an independent elapsed clock. Open NX and press STOP TIME to remove it. HIDE hides the overlay for 15 seconds. Neither controls REC.
- FOCUS estimates near and far acceptable sharpness and hyperfocal distance for a thin lens with a 0.020 mm circle of confusion. Set actual lens mm, f-number and subject distance manually with + or - or tap values to cycle. Values wrap. Match available apertures on your lens. RESET gives 20 mm, f/3.5, 2 m. Lens breathing and viewing conditions affect results. No autofocus commands or camera readback.
- Only overlay state changes. Nothing is remembered after exit.

## Build and tests

From daily/ on Linux with DejaVu Sans, Pillow and ziglang 0.13.0 run sh build.sh then python3 test.py /absolute/path/to/qemu-arm. The ARM simulation supplies a mock X server, accelerated clock and synthetic taps. It checks SHAPE errors, passive input regions, guide geometry including vertical framing, timer visibility, focus page navigation, hide and idle return, and exit. It cannot validate physical shutdown, wake or simultaneous recording. Package ../dist/nxdaily and the launcher with the MIT, musl and DejaVu notices.
