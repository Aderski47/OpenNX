# OpenNX Alpha 16 • Static recording mode check

Experimental, one-shot NX2000 SD diagnostic. No exposure or movie preference changes, recording, network, display or firmware writes. It reads selected camcorder configuration keys and writes one text report on the SD card. Tested with simulated configuration files. [One NX2000 run completed.](results.md)

## Windows and camera

1. Back up first. Use a clean spare card formatted by the camera. Do not mix with Alpha 14 or 15. Copy the contents of SD_ROOT to its root. Check for autoexec.sh and OPENNX/A16.TXT alongside DCIM. Eject safely.
2. With the NX2000 off, insert the card. Turn it on and stay in ordinary shooting view for 30 seconds. No overlay appears. No recording or mode changes are required.
3. Once card activity stops, switch off normally before removing the card. Share OPENNX/A16LOG.TXT or A16RUN.TXT if incomplete. Either file prevents another launch. Switch back to your original card with power off.

## Interpretation

The [Samsung Tizen multimedia documentation](https://github.com/Samsung/tizen-docs/blob/master/docs/platform/porting/multimedia.md) describes mmfw_camcorder.ini and camera-specific mode lists. This is a hypothesis for the NX2000. The script checks only those camcorder file families under /usr/etc, /etc, /opt/etc and their multimedia subdirectories. It reads up to 24 files and limits keys and lines per file. Missing or differently named files, keys and continuation lines may be skipped. The report includes only selected names, values and their section and file context.

Files=0 is an informative result. It means no readable matches in these paths. Matched keys=0 means none of the selected fields appeared in the expected format. Preview and capture resolutions do not establish recording support. FPS entries can refer to preview cadence. Even VideoResolution may include generic values that are ignored by the camera. Check the active configuration selection and known stock modes before drawing conclusions. No entry alone demonstrates a full 3:2 field of view.

Run python3 test.py in this directory for fixture tests. From source, copy autoexec.sh to the card root and add an OPENNX/A16.TXT marker.
