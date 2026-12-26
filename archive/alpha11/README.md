# OpenNX Alpha 11 | Exposure monitor trial

A separate NX2000 SD app for judging a test still. It leaves the LCD brightness, exposure preferences, power controls and physical buttons alone. It replaces the editor during this test. The only files written are the trial logs. No firmware flash. This is an experimental ARM build, unverified on a physical camera.

## Try it

1. Back up your files. Use a charged battery and a spare, camera-formatted card. Check normal operation. In Samsung's shooting screen select manual exposure with fixed ISO and take a JPEG of a scene with highlights and shadows. Keep a copy on the card under DCIM in its normal folder. Wait for all writes to finish and power down normally.
2. With the card in your computer remove previous OpenNX launcher files and OPENNX only after saving your logs. Do not mix packages. Copy the contents of SD_ROOT to the card root. Eject safely. Start normally. The panel launches after about eight seconds. If the screen looks broken, avoid blind taps and allow 160 seconds from startup. Stop testing if stock behavior does not return. Never interrupt card writes.
3. HOME shows saved settings, latest still EXIF and latest movie timing separately. LOAD rereads all three. Tap SCOPE. Tap the graph to switch between waveform and histogram. Tap the thumbnail to cycle highlight stripes at 95%, 90%, 100% and off. The percentage beside the threshold counts bright luma samples. HOME then LOAD rereads the newest supported-size JPG by modification time. HIDE leaves Fn. If taking another test photo, wait until the write finishes and review disappears before using Fn and LOAD. Exit before recording video.
4. Run the display test from Samsung live view, with no menu or playback visible. Aim the lower center at a dark surface. On SCOPE tap TEST once. Aim at a well-lit white wall and tap TEST again. Return to the dark surface and tap TEST a third time. Keep ISO, shutter and aperture fixed. No need to block the lens. The small number below the graph is only a display diagnostic. The thumbnail and graph still represent the saved photo.
5. Tap EXIT within two minutes of the panel appearing. Wait for writes to finish and power down normally. Save OPENNX/A11LOG.TXT before a later successful run replaces it. If A11RUN.TXT remains, keep that file instead. It blocks another launch. Report which readings changed. Add DISABLE.TXT to OPENNX to disable startup, use a clean card or remove only this package's launcher and folder to uninstall.

## Reading the display

Waveform height is normalized luma from 0% at the bottom to 100% at the top. Horizontal positions follow the image. Histogram height shows relative sample counts, with shadows on the left. The orange guide marks the zebra threshold. Stripes indicate bright preview pixels. They do not prove sensor clipping. A single bright color channel can clip before luma reaches 95%.

The top row uses the provisional NX2000 preference mapping. A question mark means mode unknown, a tilde means estimated, and dashes mean unavailable. DEG @ 24 assumes 24 fps. Neither the saved shutter nor JPEG metadata verifies video shutter. Last JPEG and last MP4 are independent files selected by modification time. A comparison only makes sense for a fresh test shot with settings unchanged. The JPEG reader accepts standard EXIF exposure time, ISO and aperture and does not log GPS or serials. The MP4 reader calculates mean decode rate from sample timings and reads AVC dimensions. File names appear in the logs. Exit before recording. Do not press LOAD while the card is writing.

Only a downsampled baseline JPEG is analyzed for the scopes. This is not RAW, MP4, calibrated IRE or a live zebra overlay. The reader uses one eighth linear resolution, Rec.709 luma weights on decoded RGB, and a further reduced thumbnail. Very small highlights can disappear. Orientation metadata is ignored. The scan has a 4096-entry budget and looks one level below DCIM. Use trusted in-camera JPEGs, up to 24 MP and 32 MiB. Unreadable or missing files do not prevent TEST.

TEST requests one 128 by 64 patch from the local X display below the panel. Only mean, minimum and maximum brightness are logged. No captured image is saved. If readings are flat, the display may expose only graphics. Even a change does not establish clean access to sensor data. This app does not access the network or modify camera settings or media.

## Build and test

From this directory on Linux with Python 3, Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm on PATH run

    sh build.sh
    python3 test.py qemu-arm

To exercise the graph and metadata in a clean source folder, run python3 fixtures.py with FFmpeg and Pillow installed. Then run

    python3 test.py qemu-arm /tmp/demo

Mock tests use X protocol pipes, synthetic dark and bright display samples and a shortened timeout. Use ../dist/nxstudio for the camera, never the mock. Place it and a plain A11.TXT marker in OPENNX, with autoexec.sh in the card root. Retain the included MIT, DejaVu, musl and IJG notices. This software is based in part on the work of the Independent JPEG Group.
