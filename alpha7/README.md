# OpenNX Alpha 7 | Cinema dashboard

Read-only experimental Samsung NX2000 SD app. The display combines saved preferences with a separate summary of the newest MP4. Alpha 7 has passed ARM emulation only. Its larger window still needs a physical test. It does not apply settings, start recording or change firmware.

## First trial

1. Back up your media and previous logs. Use a charged battery and a clean spare card. Check normal Samsung operation. Keep a known camera MP4 under DCIM in its usual numbered folder if you want to check clip timing. With the camera off, remove previous OpenNX files after saving them. Do not mix this build with other launchers or updates.
2. Copy only the contents of SD_ROOT to the card root. Eject safely. Start normally. The dashboard should appear after about eight seconds. No firmware update is involved.
3. Use Samsung's controls for all changes. In Expert Manual choose 1/50, then tap REFRESH. Repeat at 1/100. Switch to Program and refresh. Use HIDE to minimize and Fn to reopen if needed. Reopening keeps the last snapshot until REFRESH. No new video is required.
4. Tap EXIT. The panel normally times out after two minutes. If invisible or stuck, avoid blind taps and allow 160 seconds from startup before concluding the trial. Do not interrupt card writes. Stop if normal operation does not return. For this trial exit before recording. Never refresh while recording or writing.
5. Shut down normally and save OPENNX/A7LOG.TXT before a subsequent successful run replaces it. If A7RUN.TXT remains, preserve it for diagnosis. It prevents relaunch. Logs contain the clip basename and selected settings. DISABLE.TXT in OPENNX disables startup. Revert with a clean card or remove only this package's files after backing up logs.

## Interpretation

Top row is a snapshot taken at launch and on REFRESH. The Alpha 6 M/P comparison suggested 0x040 and 0x484. Both must agree on 3 (M) or 0 (P). A question mark means missing, unsupported or conflicting mode fields. Agreement is provisional. The shutter row decodes only 0x010 values 91 and 107 in M. Program retained the previous setting during calibration, so it is suppressed. Dashes mean no supported reading. ISO and white balance are saved preferences. A read failure clears old values.

DEG @ 24p is a reference calculation of 360 times 24 divided by the shutter denominator. It does not measure the shutter used for the clip. LAST MP4 shows a separate file's name, AVC dimensions and average frame rate from MP4 timing tables. The newest DCIM subfolder MP4 by modification time wins, with lexical tie-breaking and a 4096-entry scan budget. Fragmented or nonstandard media may be unavailable. It never implies an active record format.

## Rebuild

Linux with Python 3, Pillow, DejaVu Sans, ziglang 0.13.0, FFmpeg with libx264 and qemu-arm on PATH. From this directory run

    sh build.sh
    python3 test.py qemu-arm preview.ppm
    python3 media_test.py qemu-arm

The mock uses synthetic preference data, X protocol pipes and a shortened timeout. The MP4 tests use generated files. Copy ../dist/nxview and a plain A7.TXT marker into OPENNX, and autoexec.sh to the card root. Retain MIT, musl and DejaVu notices with compiled distributions. Hardware display and preliminary preference conventions are informed by the [NX2000 community UI](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware).
