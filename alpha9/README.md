# OpenNX Alpha 9 | Experimental shooting controls

NX2000 1.18 trial. SAVE or APPLY can change the camera's saved shooting preferences. Changes may persist after removing the card. Only use this on a test body matching the calibration, with a charged battery, while idle in the shooting screen. This version cannot detect recording. Never apply while recording, using playback or writing to the card. No commands run automatically to change settings. There is no automatic mode reload or rollback.

## First trial

1. Note your original settings. Back up media and logs. Check normal operation and lens movement on stock firmware. If Error 00 recurs stop testing, power off and remount the lens per the Samsung manual. Use a clean spare card with no other launcher or update. Copy the contents of SD_ROOT to its root with the camera off. Do not merge old folders.
2. Start normally and wait about eight seconds. Samsung still runs. Use Samsung's display icon to cycle to minimal information. The panel covers only part of the display. HIDE leaves Fn. EXIT closes. If invisible do not tap blindly. Allow 160 seconds from startup if unresponsive. Never interrupt a write.
3. With the camera idle set Samsung Expert Manual, 1/60 or 1/80, fixed ISO 800 and fixed aperture. Aim at a consistently lit scene. Turn off Framing Mode for preview comparison. Tap REFRESH. Confirm Samsung and OpenNX agree before continuing. Record the native value on paper.
4. Tap SAVED SS, 1/50 and SAVE once. Wait a few seconds. Tap HIDE and check the number on Samsung's own screen. If unconfirmed or anything acts abnormally, stop. Never infer actual exposure from screen brightness or the saved number.
5. If the save succeeded but the native shutter stayed unchanged, use Samsung's controls to switch to P then back to M once, while idle. Check Samsung's shutter again. Reopen Fn, REFRESH and EXIT. Report both native readings. A mode change is an experiment, not a guaranteed reload. Restore your original settings using Samsung's controls. Exit before any recording.
6. After normal power-off save OPENNX/A9LOG.TXT and report the native values before and after. A9RUN.TXT blocks retries if the run was interrupted. Preserve this log if present. A9LOG.TXT is replaced after the next normal run. Remove this package's launcher and folder with the camera off to uninstall. A clean card also disables the panel. Neither action restores settings.

## Limits

Mode sends a fixed Samsung mode request for P or M. Shutter requests write a single manual shutter preference (0x10) for 1/50 or 1/100. Alpha 6 observed both codes. Codes 80, 96 and 101 are provisionally displayed as ~1/30, ~1/60 and ~1/80. The tilde indicates an inferred mapping. Auto ISO triggers a warning in the lower row. The camera may ignore or overwrite a saved request. Both mode fields must agree before sending. The panel rereads saved preferences before and after an explicit request. A match cannot verify optical exposure. The 24p angle is a calculation. LAST MP4 reads a separate file, without changing the movie format. The menu expires after two minutes. REC, power, dial and native UI are not intercepted. Logs include the MP4 basename.

The [community NX2000 UI](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware) describes Samsung preference and mode commands and the possibility of a required mode transition. On-body behavior of Alpha 9 is unverified. No firmware flash.

## Build

Linux, DejaVu Sans, Python 3, Pillow, ziglang 0.13.0, FFmpeg with libx264 and qemu-arm. From this directory run

    sh build.sh
    python3 test.py qemu-arm
    START_SS=96 python3 test.py qemu-arm
    START_SS=101 python3 test.py qemu-arm
    FAIL=1 python3 test.py qemu-arm
    STALE=1 python3 test.py qemu-arm
    python3 media_test.py qemu-arm

Mock builds replace camera commands and input with simulated results. Install ../dist/nxcheck9 and a plain A9.TXT marker inside OPENNX. Place autoexec.sh at the card root. Include MIT, DejaVu and musl notices with binary distributions.
