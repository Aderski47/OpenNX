# OpenNX Cinema Alpha 2 | one-shot display and touch trial

This experimental NX2000 SD app tests one small window. It is unverified on physical hardware. It replaces Alpha 1 for this test only. It leaves Samsung in charge of shooting. The values are examples and do not change camera settings. No physical buttons are requested. The app does not read media, record keystrokes, change firmware or access the network.

1. Start with a charged battery and a clean spare card, with your files backed up. Confirm stock touch, native movie playback and shutdown first. Stop if these fail. Do not merge with D1, Alpha 1, Leica or update files.
2. Copy only the contents of SD_ROOT to the card root. Eject safely. Turn on normally. No firmware update is needed.
3. After about eight seconds look for a dark 320 by 80 panel near the upper center. Tap the amber 24p 1/50 once. It should change to 30p 1/60. Tap EXIT. If missing or unresponsive, leave the camera alone. The normal panel timeout is 18 seconds with a 25-second process alarm. If a split appears, photograph the screen with a phone if convenient.
4. Wait at least 40 seconds from startup and until card activity ends. Only if Samsung is fully responsive with the panel gone, try a short disposable clip and playback. Shut down normally before removing the card. Do not interrupt writing. If the UI stays broken, stop testing.
5. Send OPENNX/A2LOG.TXT even if incomplete. Report visible panel, reference change, EXIT, stock REC after exit and shutdown. A file already present blocks repeat launches. Save it before renaming on a computer to repeat. To revert, use a clean card or remove this build's autoexec.sh and OPENNX folder with the camera off.

A geometry reply confirms X processed the query. X visibility can miss separate hardware layers. Neither proves the screen was readable. Press counts are limited to button events delivered to this window. EXIT closes immediately, so its release can be absent. The log cannot diagnose native REC directly. No log may indicate a missing launch or a write failure.

Build from this directory on Linux with DejaVu Sans, Python, Pillow, ziglang 0.13.0 and qemu-arm on PATH.

    sh build.sh
    python3 test.py qemu-arm

The mock uses pipes instead of a camera X socket. Tests simulate an exposure, a reference tap, EXIT, an X error and inactivity. Put the production ../dist/nxtouch and a plain A2.TXT marker in OPENNX alongside the root-level autoexec.sh in its parent directory. Include the MIT, musl and DejaVu notices with binary distributions.
