# OpenNX Alpha 13 • NX2000 recording and framing test

Experimental one-shot SD app for the NX2000. Hardware behavior remains unverified. No firmware installation, preference changes, exposure tools or video capture by OpenNX. Samsung handles touch, recording and power.

## Test on a spare card

1. Back up the card. Use a clean, camera-formatted spare with space for a short clip. From Windows copy the contents of SD_ROOT directly to the card. The root should contain autoexec.sh and OPENNX next to DCIM. Do not combine launchers. Insert with power off.
2. Boot into shooting mode. Look for two narrow amber lines after about 8 seconds. The camera image should remain visible between them. If absent, skip recording and wait until 95 seconds from power-on before shutting down normally.
3. With lines visible, try opening and closing Samsung Fn. Use the physical red button to start a 10-second test clip. Check Samsung's recording indicator. Stop with the same button and confirm recording has stopped. Note whether both lines remained visible and whether the image width changed. Check the saved clip later for any unexpected marks.
4. The guides close automatically after about 60 seconds on screen and may disappear earlier if Samsung removes them. This timer does not stop a recording. After 95 seconds from boot, with recording stopped and card activity finished, turn off normally. If shutdown is delayed, allow writes to finish. Do not pull the battery during a write.
5. Return OPENNX/A13LOG.TXT or A13RUN.TXT if incomplete. Report guide visibility before/during/after REC, touch response and normal power-off. Either log prevents another launch. Power off before returning to your original card. To repeat, first save the log then remove the log from the test card.

## Interpretation

The default assumes a centered 720-pixel image on the 800 × 480 display. The clear area is 720 × 306 (approximately 2.35:1). For a full-width preview add an empty OPENNX/WIDE.TXT before starting for 800 × 340. No automatic crop detection. These guides do not set file dimensions. The earlier 1920 × 810 recording is about 2.37:1. Verify framing against playback.

Two 2-pixel X windows have empty input regions. No full-screen surface, key interception, focus changes or forced raising over Samsung menus. A13 exits before mapping if SHAPE 1.1 is unavailable or setup fails. A13 logs visibility notifications (0 clear, 1 partial, 2 obscured) and changes in the newest MP4 filename or byte count sampled every two seconds. Only the first 256 directory entries are checked. File updates can lag or appear only after stop. Neither X visibility nor file activity proves what is on the LCD or exactly when recording began. No images are logged.

## Development

Linux, Python 3, ziglang 0.13.0, qemu-arm. Run sh build.sh then python3 test.py /usr/bin/qemu-arm (adjust the emulator path as needed). The test uses a simulated X server over pipes with an accelerated timer and dummy clip. Copy ../dist/nxguide to SD_ROOT/OPENNX, create A13.TXT alongside it and place autoexec.sh at SD_ROOT. Include the MIT license and musl notice.
