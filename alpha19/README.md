# OpenNX Alpha 19 • Quick controls

Experimental SD overlay for Samsung NX2000 firmware 1.18. Tested under ARM emulation only. Camera exposure, movie mode, physical buttons and shutdown are unverified. This software is based in part on the work of the Independent JPEG Group.

## Install and leave

Back up the card. Use a charged camera and a clean spare camera-formatted card. With power off, copy the contents of SD_ROOT to the card root beside DCIM. Leave Alpha 18, other launchers and update files off the card. Keep the whole package on your computer for its source and notices.

Home opens once the local display accepts a connection. The overlay lasts up to 15 minutes or 4096 events, and the menu returns to live view after 20 idle seconds. HOME toggles the menu where supported. Hold nothing else while pressing HOME. The NX tab and Live view button work as touch alternatives. Menu dismissal discards pending choices. The menu covers Samsung warnings. Always use Live view before recording or using other physical controls. Use Samsung's red button and REC indicator to start, check and stop recording.

Tap Exit NX before power-off, then wait for card activity to finish. A clean exit produces OPENNX/A19LOG.TXT. Interrupted sessions leave A19RUN.TXT and block relaunch. Preserve it and remove that marker only after reviewing the interruption. No detailed exit log is guaranteed after a power switch. A Samsung sleep/wake cycle may not restart OpenNX. To disable, add DISABLE.TXT in OPENNX or use the original card with power off. Never interrupt a card write.

## Quick controls

Amber arrows indicate available actions. Gray values without arrows are read-only or already selected. Camera changes require Apply, can persist after card removal and have no automatic rollback. Note your original settings. Only apply while idle, after card writes and outside playback. Do not press REC until Samsung's live view is back. Recent MP4 activity blocks changes but metadata sampling can miss buffering or activity on large cards. Use Refresh once writing stops. No automatic exposure writes at boot.

- VIDEO opens the movie preset page. It leaves starting and stopping recording to Samsung. Rates are listed PAL then NTSC. Use Samsung Video Out to choose the standard. Choices are 1920 × 1080 at 25/30, 1920 × 810 at 24, 1280 × 720 at 50/60 or 25/30, and 640 × 480 at 25/30. The two 720 preference IDs come from firmware analysis and have less evidence. A matching saved preference cannot prove Samsung reloaded it. Check Samsung Movie Size before shooting. Read MP4 inspects the newest completed clip's dimensions and mean playback fps when tapped. Timing cannot establish sensor cadence.
- M, Auto, P, A and S request Manual, Smart Auto, Program, Aperture Priority or Shutter Priority. Check the native mode afterward. A, S and Auto are experimental command mappings. The saved expert mode may remain M while another camera mode is active. Confirm Manual on Samsung before using the exposure controls.
- For recognized saved M values tap Shutter, ISO or WB, choose a value and confirm. Shutter offers 1/50 or 1/100. ISO offers 200, 400, 800 or 1600. WB offers Auto, Cloudy, Daylight or Tungsten. This saves a preference and briefly requests S and M to refresh the camera. If interrupted, check the shooting mode and restore settings in Samsung. Aperture and actual movie exposure still depend on Samsung.
- Guides provides frame lines, thirds, center and preview width. Save guides stores these on the card. No cropping or brightness change.
- For a read-only camera mode, add READONLY.TXT inside OPENNX before launch. Unlike Alpha 18, CONTROL.TXT is unnecessary. Guides and JPEG copy export remain available. For touch only, add TOUCH.TXT before launch. HOME uses an X11 shortcut only if the expected key 225 maps to XF86Search and is available. No low-level device grabs. Samsung HOME can be unavailable until Exit NX.

## Double exposure

Shoot two matching landscape JPEGs, wait until both are fully saved, then choose Double exp. and Load pair. OpenNX takes the two newest JPG files in DCIM subfolders by modification time, breaking ties by descending path. Reload after a reshoot. Tap Blend to cycle Average, Screen and Multiply. Save copy writes the next free OPENNX/DUO001.JPG through DUO999.JPG. View the copy on your computer. Originals are untouched.

This is a still-photo composite from rendered JPEGs. Output is one quarter of each source dimension rounded up, e.g. 1368 × 912 from 5472 × 3648. No EXIF, orientation correction, video blend or RAW processing. Use trusted baseline color JPEGs of matching dimensions up to 24 MP and 32 MiB each. Scan limit 2048 directory entries. Avoid shooting or powering off during loading and export.

## Development

The HOME mapping and mode-refresh approach were informed by the NX2000 Leica project at https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/8e271b71891e48a811f868eec7963687d74b6e36/nx2000-leica-ui. No third-party camera binary or Samsung graphics are bundled.

Linux build needs Python, Pillow, DejaVu Sans, ziglang 0.13.0, make, a native compiler, curl and qemu-arm. Run sh build.sh then python3 test.py /absolute/path/to/qemu-arm. JPEG_ARCHIVE can point to an absolute local IJG 9f source archive. Install only ../dist/nxquick. The mock variant substitutes camera I/O and uses accelerated time. To save test previews and exercise a local movie, pass a PNG name prefix and optional MP4 path after the emulator path. No film footage or camera dumps belong in the repository.
