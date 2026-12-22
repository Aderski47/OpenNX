# OpenNX Cinema Alpha 4 | Fn trial

Alpha 3 was visible and responded to five reference taps and EXIT on an NX2000. Alpha 4 keeps the opaque pixel format and resizes one window. The new behavior has only been tested in simulation. The shutter examples do not set exposure or change the recorded image.

1. Back up your files. Use a spare clean camera-formatted card and a charged battery. Confirm stock touch, recording, playback and shutdown first. Remove the previous OpenNX launcher and folder from the test card after saving the logs. Do not merge releases or mix with firmware update files.
2. From the compiled ZIP copy only the contents of SD_ROOT to the root of the card. Eject safely and turn on normally. Wait about eight seconds for the panel near the upper center. If invisible, do not tap blindly.
3. Tap the amber value once, then HIDE. Tap the little Fn button at the left end of the former panel. Check that the same value returns. Repeat, then tap EXIT. HIDE preserves the trial, EXIT ends it. No physical key bindings are installed.
4. The session expires after 60 seconds total, including time hidden. A 70-second alarm and event limits also bound the trial. If unresponsive, wait at least 90 seconds from power-on and for writes to finish. Stop testing if the camera does not return to normal. Never interrupt card writes.
5. Once the overlay has exited and the camera is responsive, check native recording, playback and normal shutdown. Save OPENNX/A4LOG.TXT before another launch if needed. After a clean run, the next startup that invokes autoexec.sh can launch again. Sleep or wake may skip it. There is no automatic restart within the session.
6. A4LOG.TXT is replaced on each successful run. If OPENNX/A4RUN.TXT remains after shutdown it blocks relaunch. Preserve and report it for diagnosis. A normal exit is required before continuing tests. Add OPENNX/DISABLE.TXT to disable. To uninstall, with the camera off use a clean card or remove only this package's autoexec.sh and OPENNX folder after backing up results.

## Build

From this directory on Linux with Python 3, ziglang 0.13.0, DejaVu Sans, Pillow and qemu-arm on PATH run

    sh build.sh
    python3 test.py qemu-arm

Simulated X packets exercise 32-bit pixels, repeated resizing, retained selection, EXIT, error handling and elapsed timeout. Place ../dist/nxfn and a plain A4.TXT marker in OPENNX. Put autoexec.sh at card root. Keep the included MIT, DejaVu and musl notices with binary distributions.
