# NX2000 • field of view test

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
