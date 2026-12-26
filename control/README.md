# OpenNX Control 03 | Full-screen trial for NX2000 body 1.18

Experimental, single launch, up to 180 seconds. The underlying Daily 02 glass worked on one body. Control 03 has only passed offline tests. Older Alpha 19 caused a freeze and remains withdrawn. Use your normal card for important work.

## On Windows

1. Use a backed-up spare microSD with no other launchers, earlier mods or firmware images. Keep the existing working card and your original logs separate. Extract the ZIP on the PC.
2. Copy the contents of SD_ROOT beside DCIM. Confirm autoexec.sh at card root and both nxcontrol and CONTROL03.TXT in OPENNX. Already enabled. No renaming. Eject and insert with power off.
3. Power on in ordinary shooting mode. Allow about eight seconds for the small NX tab at upper left. Tap NX while idle to open the glass dashboard. The first read may take a moment. If the panel is invisible, avoid blind taps and allow four minutes for timeout.
4. Live view closes the panel. Hide 15s hides every overlay temporarily. Exit NX ends the trial. Exit while idle and let writes finish before normal shutdown. Never interrupt a card write. The timeout cannot guarantee recovery from a camera hang.
5. Return OPENNX/CONTROL03.LOG privately. The log blocks a second launch even if incomplete. A DISABLE.TXT file inside OPENNX also blocks launch. Switch back to the regular card with power off. Removing the overlay does not reverse saved settings.

## Operation

Close the overlay before recording. It obscures Samsung indicators and cannot tell whether recording is active. Never apply a setting during recording, playback, a card write or a firmware update.

- Mode requests Program or Manual when both stored mode fields agree. Shutter offers 1/50 or 1/100 in Manual for recognized settings. Tap the desired value, then Apply while idle. Back or Live view cancels. The command changes a camera preference and may persist. Note your original settings first and restore them using Samsung controls.
- A match proves only the preference readback. Check the native display independently. If the value differs, stop testing and keep the log. The overlay never forces a mode cycle to activate a preference.
- ISO, white balance and movie size are inferred from stored fields. White values use native controls. Unknown values show dashes. The size does not imply FPS. Aperture, autofocus, video settings, playback, REC and power stay with Samsung.
- Framing adjusts display aids only. Amber controls accept taps. Glass switches to Solid. The idle panel closes after 12 seconds.

## Diagnostics and development

The launcher opens CONTROL03.LOG before the delay. It routes unbuffered process output and errors to the card during use. Event times are relative to display setup. Expect startup, display negotiation, map and visibility, exposure events, overlay taps, state changes, recognized setting snapshots, confirmation, command and readback results, ten-second heartbeat and exit status. No raw preference dump, private camera media or touches outside OpenNX are logged. Card caching can lose recent lines on interruption. This is an application trace, not a system crash dump.

Run sh build.sh with Pillow, DejaVu Sans and ziglang 0.13.0. Run python3 test.py /absolute/path/to/qemu-arm and python3 test_launcher.py. ARM tests use a simulated display and mock preferences. The launcher test substitutes a stub in a temporary directory. Include MIT, musl and font notices when packaging.
