# OpenNX Edge 04 | NX2000 1.18

Experimental three-minute, single-launch trial. ARM simulation only. Keep your working setup on a different card. No firmware update.

## Setup on Windows

1. Use a spare, backed-up camera-formatted microSD without another startup script, mods or firmware images. Do not merge with Control 03 or Film Studio.
2. Extract the ZIP to the PC. Copy the contents of SD_ROOT to the card root beside DCIM. Confirm autoexec.sh, OPENNX/nxcontrol and OPENNX/EDGE04.TXT. Already enabled.
3. Eject and insert with power off. Start in normal shooting mode. The two icon strips should appear automatically. Samsung decides when the SD script starts. No fixed sleep or NX tap. It checks display availability every 100 ms for up to 10 seconds, then gives up if unavailable. A later Samsung surface could cover the overlay.
4. For the first check, leave settings alone. Check live view, touch between the strips and whether there are any solid rectangles. Tap Exit at bottom right then End NX on the left. Allow card activity to stop and shut down normally. If invisible, avoid blind taps and allow four minutes for timeout. Never interrupt a card write. A timeout cannot guarantee recovery from a camera hang.
5. Send OPENNX/EDGE04.LOG privately. The receipt blocks repeat startup, including after an incomplete session. DISABLE.TXT in OPENNX also prevents startup. Switch back to your regular card with power off.

## Edge controls

- Amber actions. White readouts. Two 72 x 372 edge windows accept touch, including between glyphs. The 656-pixel center belongs to Samsung. Optional guides are touch-through. Native Samsung icons remain.
- Left from top: shooting mode, manual shutter preference, ISO, WB, movie height, Read. The initial snapshot is requested about two seconds after mapping unless you touch first. Use Read to refresh after native changes. Dashes mean unknown. Movie height does not indicate FPS.
- While idle only, tap the mode dial to select P or M, or the shutter icon in Manual to select 1/50 or 1/100. Confirm separately with Apply or cancel with Back. Saved means only that the stored value matched. Check the Samsung display. A change can persist after removal. Never apply during recording, playback or a card write. No setting changes happen on startup.
- Right from top: aspect guides, thirds, center cross, 720/800 preview width, hide for 15 seconds, end session. Changing a right-side tool cancels a staged selection. Exit requires End NX on the opposite side. No overlay recording control. Recording, power and playback remain Samsung functions.
- No filled panel is requested. Fully transparent pixels and outlined icons depend on actual LCD compositing. The overlay times out after three minutes or earlier on error. Live logs include display readiness, mapping, visibility, touches on OpenNX, command requests, saved readbacks and exit. Cached data can be lost if interrupted.

## Build

From control run sh build.sh with Pillow, DejaVu Sans and ziglang 0.13.0. Run python3 test.py /absolute/path/to/qemu-arm, python3 test_ready.py /absolute/path/to/qemu-arm and python3 test_launcher.py. The first two use simulated I/O. The last uses a temporary folder and stub. Optional second argument to test.py is an output prefix for the transparent PNG. Include MIT, musl and font notices.
