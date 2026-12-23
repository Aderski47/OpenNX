# NX2000 • field of view test

[Full HD 24 fps investigation and desktop clip checker](1080p24.md)

[Version 1.18 movie preset findings](firmware-118.md) compare the application’s resolution and rate choices with four original recordings.

Question: how much of a 3:2 still does each saved movie cover? This desktop test does not change the camera. No HDMI or SD launcher required.

Fix the body on a stable support, zoom at 20 mm and focus manually. Fill the frame with a stationary textured scene in even light. Include detail all the way to the edges. Keep lens correction settings constant and stabilization off if available. Avoid repetitive grids, blank walls and screens. Capture a 5472 × 3648 JPEG, then short original 1920 × 1080 and 1920 × 810 movies without moving the camera. Optionally include 640 × 480 to check whether the lower resolution mode keeps more vertical scene content. Do not transcode.

On Windows with Python 3 run from this directory:

    py -m pip install opencv-python-headless numpy
    py test.py
    py compare.py still.JPG fullhd.MP4 cinema.MP4

The tool matches image details at three points per clip and estimates width and height as percentages of the still's scene coverage. It rejects weak or inconsistent matches. Results assume no black bars, camera movement, significant distortion changes or focus breathing. Check the clips visually for these conditions. Percentages are estimates, not calibrated sensor readout measurements. Output fps is container metadata.

At equal field width, a centered 16:9 crop keeps 84.375% of a 3:2 frame's height. 1920 × 810 keeps 63.28125%. These are geometric predictions only. If a 3:2 video retained the full still field at 1920 pixels wide, it would be 1920 × 1280. A resized or padded frame does not demonstrate open gate. A narrower recorded field cannot tell us which stage discarded the extra image. Firmware support remains unverified.

## Near-equal-width cross-check

For slightly blurred stationary scenes where feature matching fails, try the following with the 1080 clip first.

    py patches.py still.webp fullhd.MP4 cinema.MP4

This compares 120 × 80 patches at five positions in time. It also directly compares the two videos. The reference is rescaled to 1920 pixels across. Search is local within about 85 pixels of an equal-width centered crop. Use only for similar fields of view. Repeated textures, camera motion or focus changes can bias the fit. A successful result is an estimate of framing, not evidence of a particular sensor mode. Values slightly over 100% can reflect registration error. No files are uploaded.

## Check an encoded mode

With FFmpeg and FFprobe on PATH, run `py inspect_mode.py clip.MP4`. The script reads the initial H.264 sequence header and the video packet presentation timestamps. Use short progressive 4:2:0 clips. The initial coded grid includes codec alignment padding. It does not indicate sensor dimensions. Constant playback timestamps cannot establish sensor rate or rule out duplicated pictures and retiming.

For 24 fps tests, record a continuously moving subject alongside stationary detail. Check frame progression, elapsed real time, field of view versus a matched still, playback and shutdown. A conform of a 25 fps recording is a negative control because it passes the timing check but runs slow.

For a full-field 3:2 experiment, 1728 × 1152 takes 108 × 72 = 7776 macroblocks per frame and 186624 per second at 24 fps. This fits the H.264 level 4.0 frame and processing rate limits (8192 and 245760, ITU-T H.264 Annex A). 1920 × 1280 needs 9600 per frame. Level limits alone cannot establish camera support, permitted buffer heights or field of view.

## Driver check and VGA comparison

The archived DRIMe IV kernel is a reference, not a verified match to the installed firmware. [Encoder initialization](https://github.com/atsidaev/samsung-nx-kernel/blob/780274609c6c874d08ea9007a53cfbb3231cefa5/drivers/media/video/drime4/mfc5x/mfc_enc.c#L1117-L1121) checks [framebuffer setup](https://github.com/atsidaev/samsung-nx-kernel/blob/780274609c6c874d08ea9007a53cfbb3231cefa5/drivers/media/video/drime4/mfc5x/mfc_dev.c#L697-L728). The H.264 switch rejects widths outside its list, including 1620 and 1728. For width 1920 it selects the 816 layout or otherwise the [1088 layout](https://github.com/atsidaev/samsung-nx-kernel/blob/780274609c6c874d08ea9007a53cfbb3231cefa5/arch/arm/mach-drime4/dev-mfc.c#L24-L88). Do not assume arbitrary height support. Encoder rate control alone cannot establish the sensor cadence.

Generate the target with python chart.py > target.svg in a UTF-8 shell and render it to 1600 × 1000 PNG. Fill the 3:2 still with the bright target, keeping all four orange corners just inside. Keep the camera completely stationary, with fixed focus and zoom. Record a 3:2 photo and short Full HD and VGA movies. Use the same conditions in all modes.

    python test_coverage.py target.png
    python coverage.py photo.JPG fullhd.MP4 vga.MP4

The bright-target edge check is unsuitable for ordinary dark scenes. Review the detected active dimensions. Compare both axes. Extra vertical coverage with lost width would identify a taller field in the stock VGA output, not prove an HD path. Lack of extra height cannot exclude an earlier full-height readout.
