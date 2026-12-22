# OpenNX Alpha 8 | Experimental shooting controls

NX2000 1.18 trial. Unlike Alpha 7, APPLY can change the camera's saved shooting preferences. Changes may persist after removing the card. Only use this on a test body matching the calibration, with a charged battery, while idle in the shooting screen. This version cannot detect recording. Never apply while recording, using playback or writing to the card. No commands run automatically to change settings. There is no automatic mode reload or rollback.

## First trial

1. Note your original settings. Back up media and logs. Check normal operation and lens movement on stock firmware. If Error 00 recurs stop testing, power off and remount the lens per the Samsung manual. Use a clean spare card with no other launcher or update. Copy the contents of SD_ROOT to its root with the camera off. Do not merge old folders.
2. Start normally and wait about eight seconds. Samsung still runs. Use Samsung's display icon to cycle to minimal information. The panel covers only part of the display. HIDE leaves Fn. EXIT closes. If invisible do not tap blindly. Allow 160 seconds from startup if unresponsive. Never interrupt a write.
3. While idle, use the Samsung controls to set Expert Manual and 1/50. Tap REFRESH. Continue only if Samsung and OpenNX agree on M and 1/50. Tap SHUTTER, 1/100 and CANCEL first. Verify the native value stayed at 1/50.
4. Repeat and tap APPLY once. Wait a few seconds, HIDE and read Samsung's own shutter. A saved preference may not activate until a mode change. If Samsung still says 1/50, report that discrepancy before trying another change. If the command fails or readings disagree, avoid repeated attempts. Restore the intended settings with Samsung's controls and verify them on Samsung.
5. For a separate mode test from idle Manual, tap MODE, Program, APPLY. Check Samsung's mode. If confirmed, try MODE, Manual, APPLY and verify again. Use native controls to restore original settings. Leave ISO, WB and movie size adjustments to Samsung. EXIT before recording. Confirm normal recording, playback and shutdown only if responsive.
6. After normal power-off save OPENNX/A8LOG.TXT and report the native values before and after. A8RUN.TXT blocks retries if the run was interrupted. Preserve this log if present. A8LOG.TXT is replaced after the next normal run. Remove this package's launcher and folder with the camera off to uninstall. A clean card also disables the panel. Neither action restores settings.

## Limits

Mode sends a fixed Samsung mode request for P or M. Shutter requests write a single manual shutter preference (0x10) for 1/50 or 1/100. Alpha 6 observed both codes. Code 80 is provisionally displayed as ~1/30. The camera may ignore or overwrite a saved request. Both mode fields must agree before sending. The panel rereads saved preferences before and after an explicit request. A match cannot verify optical exposure. The 24p angle is a calculation. LAST MP4 reads a separate file, without changing the movie format. The menu expires after two minutes. REC, power, dial and native UI are not intercepted. Logs include the MP4 basename.

The [community NX2000 UI](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware) describes Samsung preference and mode commands and the possibility of a required mode transition. On-body behavior of Alpha 8 is unverified. No firmware flash.

## Build

Linux, DejaVu Sans, Python 3, Pillow, ziglang 0.13.0, FFmpeg with libx264 and qemu-arm. From this directory run

    sh build.sh
    python3 test.py qemu-arm
    FAIL=1 python3 test.py qemu-arm
    STALE=1 python3 test.py qemu-arm
    python3 media_test.py qemu-arm

Mock builds replace camera commands and input with simulated results. Install ../dist/nxedit and a plain A8.TXT marker inside OPENNX. Place autoexec.sh at the card root. Include MIT, DejaVu and musl notices with binary distributions.
