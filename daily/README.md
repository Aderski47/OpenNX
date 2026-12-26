# OpenNX Daily 02 | NX2000 1.18

Experimental three-minute trial. ARM simulation only. Keep your working card for regular shoots. Earlier Alpha 19 froze a camera and remains withdrawn. This separate variant derives from Alpha 17. It leaves the physical keys, exposure settings, brightness, playback and recording to Samsung. It never reads DCIM. The launcher writes one session log. No film processing or firmware installation.

## Optional one-session check

1. Use a backed-up, spare, camera-formatted microSD with no other startup files or firmware updates. Do not merge with Film Studio or earlier OpenNX versions. If you have only your working card, skip this test.
2. On Windows extract the archive to your computer. Copy the contents of SD_ROOT to the spare card beside DCIM. In OPENNX rename OFF.TXT to ENABLE.TXT with extensions visible. Eject safely and insert with power off.
3. Start in shooting mode. Allow about 8 seconds for NX near the upper left. Tap NX, then Framing. Tap NX again to close. Check Samsung Fn touch response. No new footage needed. Tap NX > Tools > Exit OpenNX before switching off normally. If NX is missing or unresponsive avoid blind taps and allow four minutes for the watchdog. Never interrupt a card write. The timeout cannot guarantee recovery from a camera hang.
4. After normal shutdown check OPENNX/DAILY.LOG on the PC. END exit=0 indicates normal overlay exit. Even a partial log blocks another launch. Stop testing after any abnormal response. Return to the original card with power off. No changes to internal firmware are intended.

## How the menu works

Tap NX to open or close from any page. The right arrowhead at the top of a submenu points back to Home. An amber value means the row accepts taps. White values with muted labels are readouts. For rows with minus and plus, tap the left or right half. Values wrap around.

- **Framing** changes aspect guides, thirds, center and assumed preview width. Set 720 or 800 to match live view. Guides never change the movie file.
- **Frame presets** recalls A (2.35 and thirds) or B (9:16 and center). Save your own guide combinations for this session. Recall closes the menu. No exposure settings are saved.
- **Focus estimate** calculates depth of field and hyperfocal distance for a 0.020 mm circle of confusion. Manually match focal length, aperture and focus distance. Defaults are 20 mm, f/3.5 and 2 m. This calculation cannot move the lens.
- **Tools** starts or stops an independent stopwatch, changes background, hides all overlays for 15 seconds, closes the panel or ends the session. Glass requests translucent backgrounds. A device may ignore the alpha channel. Choose Solid if contrast is poor.
- **Camera** lists where native controls live. Show native controls hides OpenNX for 15 seconds. Operate Samsung Fn, Menu and the physical red button yourself. No synthetic taps, button grabs or camera settings writes.

The 332 x 348 panel leaves about 70 percent of the display uncovered. Touch outside the panel belongs to Samsung and can change focus. Close with NX before recording or playback. Idle menus close after 12 seconds. There is no recording detector. The overlay exits after three minutes, an error or an event limit. The stopwatch is independent of recording.

## Build and verification

In daily/ run sh build.sh with Pillow, DejaVu Sans and ziglang 0.13.0. Run python3 test.py /absolute/path/to/qemu-arm for a simulated X display. The optional second argument is a prefix for PNG captures. At repository root run python3 tools/check_daily.py. Package dist/nxdaily as SD_ROOT/OPENNX/nxdaily alongside OFF.TXT. Copy the launcher to SD_ROOT and include MIT, musl and DejaVu notices.

The ARM mock uses pipes with short read deadlines. Production uses two-second socket I/O timeouts plus an overall watchdog. It has not been tested on the camera. The log and screenshots cannot prove actual LCD transparency, touch latency, capture behavior or shutdown.
