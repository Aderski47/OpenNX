# OpenNX Film for Video

Desktop color workflow for existing SDR clips. Nothing is installed on the NX2000. The [NX Film Studio branch](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/ce1f9bc23d9d7dc9884c00db426d9e16d4414565/nx-film-studio) processes photographs. This extension runs its color transform on video frames offline.

## Windows and Resolve

Extract the ZIP. Open OpenNX-Video.html locally in a browser with H.264 support. Choose Open clip, press Play, then pick a look. Split compares the source with the result. The browser previews at reduced resolution. The included .cube files are ready to use without opening the preview.

For the film-only build at the linked revision, click Load NX-FILM.CFG and select the file at the root of the card. FILM=1 through 16 selects a stock. The current mix stays in effect. Off or invalid files leave the selection unchanged. This is the current roll, never a historical match to an MP4. If you change rolls, keep a copy of each configuration alongside its clips on your PC. Only the stock number is used. The page reads local files without changing them.

In Resolve, use an SDR Rec.709 workflow. Put the .cube files in a subfolder inside your Resolve LUT folder, refresh the LUT list and apply one look on a separate Color page node. Start with balanced white balance and exposure. Lower Key Output Gain on that node for a lighter effect. If working in a wide gamut, convert to display-referred Rec.709 before the look and avoid applying a second output transform. The LUTs are creative approximations, not camera calibration or log conversion.

All 16 files sample the still engine at 33 points per channel. Browser interpolation and Resolve interpolation may differ slightly. The tables cannot reproduce grain or halation. Add moving grain separately if desired. Save mixed LUT bakes your Mix percentage into a new .cube. Leave Key Output Gain at 1 for that strength. Render the actual video in your editor.

## Developer build

On Linux with Python, NumPy, GCC and FFmpeg, point STUDIO to the separate upstream nx-film-studio directory at the linked revision. From this directory run

    gcc -shared -fPIC -O3 -I"$STUDIO/sim" engine.c -o /tmp/video.so
    python stocks.py /tmp/video.so cubes looks
    python pack.py looks

The raw processing path takes and returns packed RGB24 on stdin and stdout. Example for 1920 by 810 with stock 15

    python stocks.py /tmp/video.so rgb 1920 810 15

Decode and encode around this step. Preserve the exact input rate and remux audio separately. This path enables stock halation, pads dimensions to multiples of eight before processing and trims padding afterwards. The still engine repeats its grain seed per invocation, so grain is disabled. The library uses static buffers and should be called sequentially.

Verification used 16,384 synthetic RGB colors with FFmpeg tetrahedral interpolation for each LUT. Mean absolute channel error stayed under 0.61 in 8-bit units per stock, maximum 4. The reference had both grain and halation disabled. The portable preview was tested in Chromium with WebM and a round-trip LUT export. Codec support varies by browser.
