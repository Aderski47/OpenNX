# OpenNX Cinema • Alpha 18 • Home

Experimental Samsung NX2000 1.18 overlay. ARM emulation only. No firmware update. No new footage required. Samsung handles REC, playback and power. Brightness stays under Samsung control.

## Installation and removal

Back up the card. Use a spare camera-formatted card without other launchers or firmware images. With power off, install the contents of SD_ROOT at the card root. Keep autoexec.sh and OPENNX alongside DCIM. Do not merge with Leica or older builds. The launcher runs from temporary storage without an eight-second delay. It tries the local display immediately and retries every 200 ms for up to ten seconds if the socket is unavailable. Samsung controls when SD startup happens and may appear first. Home draws before reading saved values. Tap Refresh if the camera starts with blanks. A wake from sleep may not run the launcher.

The 800 × 480 Home page covers the LCD, including the image and Samsung alerts. Tap LIVE VIEW before recording, playback or using any physical controls. The panel also closes after 12 idle seconds. LIVE VIEW discards any staged exposure change. Tap NX at mid-left to reopen. EXIT NX ends this session. The NX tab hides during detected MP4 writing.

Live View uses Samsung graphics so you can see its recording status. To reduce clutter, cycle the Samsung Display Type icon to the minimal display (NX2000 manual page 44). Basic information and a few buttons remain. HIDE 15s hides only the OpenNX layer. Fresh installs start with no guides. Leave older HUD.TXT files out for this default. The overlay times out after three minutes. The camera can keep recording when the overlay exits. Always use Samsung's own REC indicator. If the display is missing or frozen, avoid blind taps and wait for the timeout. Never interrupt a card write.

EXIT before power-off for a clean log. A18LOG.TXT is replaced after a clean exit. A18RUN.TXT blocks relaunch after an interruption. It can contain just the startup marker if the temporary log was lost. Save it before removing it. Add DISABLE.TXT inside OPENNX to bypass launch, or return to the original card with power off. Removing OpenNX leaves any saved Samsung exposure changes in place.

## Controls

- The default exposure panel reads saved preferences only. REFRESH reads again. Approximate values carry a tilde. Unknowns show dashes. These are general camera preferences and may differ from movie exposure.
- Tap Frame to cycle Off, 16:9, 1.85, 2.35 and 2.39. Grid and Center toggle guides. 720 PX or 800 PX sets assumed preview width. SAVE HUD remembers guides only. HIDE 15s temporarily hides OpenNX. Guides do not crop footage.
- The MP4 WRITE badge reflects recent file growth. It can miss buffering, startup or a busy card. Only the first 256 directory entries are scanned. It cannot reliably detect recording.
- PAL/NTSC and Movie Size stay in Samsung settings. No live zebras, film processing, new frame rates or open gate in this release.

## Optional experimental Manual controls

Leave these disabled for normal work. To opt in, create an empty CONTROL.TXT inside OPENNX on the spare card. Record your original Samsung settings first. Only use while idle in Samsung Expert Manual with a charged battery, lens ready, no playback, recording or card activity. Do not start REC during a change.

Tap a value repeatedly to stage one change. Shutter offers 1/50 and 1/100. ISO offers 200, 400, 800 and 1600. White balance offers Daylight, Cloudy, Tungsten and Auto. Tap REVIEW then CANCEL or APPLY. APPLY writes one preference and requests M to S to M to refresh Samsung. This may interrupt live view, persist across boots or leave the body in S if interrupted. The app checks the saved value again. A match cannot establish sensor exposure or shutter lock. Verify on Samsung's own screen and restore original settings there if needed. If unconfirmed, stop applying changes. Removing CONTROL.TXT disables editing on the next session.

## Source review and build

Reviewed [NX2000 Leica UI at 8e271b7](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/8e271b71891e48a811f868eec7963687d74b6e36/nx2000-leica-ui). Its leica_m11.c handles REC for focus assist, grabs the PLAY/REC/HOME input group and uses mode transitions to reload exposure. Its launcher stages files under /tmp. Its film recipe and JPEG darkroom are separate from live video processing. OpenNX uses its own small X11 windows, no key grabs, no replacement Samsung graphics, no network services and no third-party camera binary.

On Linux install Python, Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm. From this directory run sh build.sh and python3 test.py /path/to/qemu-arm. Use ../dist/nxhome for the card. Never install mockhome. Include the MIT license and the musl and DejaVu notices with binary distributions.
