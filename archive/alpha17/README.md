# OpenNX Cinema • Alpha 17

Experimental Samsung NX2000 1.18 overlay. ARM emulation only. No firmware update. No new footage required. Samsung handles REC, playback and power. Brightness stays under Samsung control.

## Installation and removal

Back up the card. Use a spare camera-formatted card without other launchers or firmware images. With power off, install the contents of SD_ROOT at the card root. Keep autoexec.sh and OPENNX alongside DCIM. Do not merge with Leica or older builds. The launcher waits eight seconds and runs the overlay from temporary storage. A wake from sleep may not run the launcher.

Tap NX at mid-left. The menu closes after 12 idle seconds. BACK discards any staged exposure change. EXIT ends this session. The overlay times out after three minutes. The camera can keep recording when the overlay exits. Always use Samsung's own REC indicator. If the display is missing or frozen, avoid blind taps and wait for the timeout. Never interrupt a card write.

EXIT before power-off for a clean log. A17LOG.TXT is replaced after a clean exit. A17RUN.TXT blocks relaunch after an interruption. It can contain just the startup marker if the temporary log was lost. Save it before removing it. Add DISABLE.TXT inside OPENNX to bypass launch, or return to the original card with power off. Removing OpenNX leaves any saved Samsung exposure changes in place.

## Controls

- The default exposure panel reads saved preferences only. REFRESH reads again. Approximate values carry a tilde. Unknowns show dashes. These are general camera preferences and may differ from movie exposure.
- Tap the ratio to cycle 2.35, 2.39, 16:9 and 1.85. THIRDS and CENTER toggle guides. 720 PX or 800 PX sets assumed preview width. SAVE HUD remembers guides only. CLEAN hides all graphics for 15 seconds. Guides do not crop footage.
- The MP4 WRITE badge reflects recent file growth. It can miss buffering, startup or a busy card. Only the first 256 directory entries are scanned. It cannot reliably detect recording.
- PAL/NTSC and Movie Size stay in Samsung settings. No live zebras, film processing, new frame rates or open gate in this release.

## Optional experimental Manual controls

Leave these disabled for normal work. To opt in, create an empty CONTROL.TXT inside OPENNX on the spare card. Record your original Samsung settings first. Only use while idle in Samsung Expert Manual with a charged battery, lens ready, no playback, recording or card activity. Do not start REC during a change.

Tap a value repeatedly to stage one change. Shutter offers 1/50 and 1/100. ISO offers 200, 400, 800 and 1600. White balance offers Daylight, Cloudy, Tungsten and Auto. Tap REVIEW then CANCEL or APPLY. APPLY writes one preference and requests M to S to M to refresh Samsung. This may interrupt live view, persist across boots or leave the body in S if interrupted. The app checks the saved value again. A match cannot establish sensor exposure or shutter lock. Verify on Samsung's own screen and restore original settings there if needed. If unconfirmed, stop applying changes. Removing CONTROL.TXT disables editing on the next session.

## Source review and build

Reviewed [NX2000 Leica UI at 8e271b7](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/8e271b71891e48a811f868eec7963687d74b6e36/nx2000-leica-ui). Its leica_m11.c handles REC for focus assist, grabs the PLAY/REC/HOME input group and uses mode transitions to reload exposure. Its launcher stages files under /tmp. Its film recipe and JPEG darkroom are separate from live video processing. OpenNX uses its own small X11 windows, no key grabs, no replacement Samsung graphics, no network services and no third-party camera binary.

On Linux install Python, Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm. From this directory run sh build.sh and python3 test.py /path/to/qemu-arm. Use ../dist/nxcine for the card. Never install mockcine. Include the MIT license and the musl and DejaVu notices with binary distributions.
