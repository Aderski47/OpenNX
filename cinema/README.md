# OpenNX Cinema 0.2.0 alpha 1

Samsung NX2000 | experimental SD application | unverified on hardware

The camera runs its original shooting software. Cinema draws a temporary panel on the local display. It never requests the physical keys, stops Samsung processes, alters firmware or sets exposure. Interaction with Samsung's display, REC, playback and power management still needs hardware testing. This is a separate experiment from the 0.1.1 receipt.

## First trial

1. Back up the card. First confirm a normal photo, a short movie, playback and shutdown on a clean stock card. If the camera reports a card error, stop and resolve that first. Use a charged battery and a spare, camera-formatted microSD. Keep the Leica launcher, other mods and firmware update files off this card.
2. From the compiled ZIP copy only the contents of SD_ROOT to the card root. The card should contain autoexec.sh and OPENNX alongside DCIM. Never merge old OPENNX directories. Leave MODE.TXT set to CINEMA. No firmware update menu is involved.
3. Eject safely and start from fully off. Allow time for Samsung to start. The panel gets one attempt after four seconds. If missing, wait 75 seconds before ending the test. A blocked executable, unsupported display, delayed startup or unavailable X session can all leave the stock interface visible.
4. Tap GRID, then GUIDES. Check orientation and alignment. Tap Fn to return and EXIT to close. If taps fail, leave the camera alone for the 60-second timeout. Wait for card activity to finish, then check normal power-off. Never pull power during writing. If shutdown is abnormal, stop testing and follow Samsung support guidance.
5. Only after that succeeds, repeat and EXIT before trying native REC. Record a disposable five-second movie and check playback, photo capture and normal shutdown. Compare framing against the file on a computer. Avoid production use. Report the body version, panel orientation, touch accuracy, exit, REC and shutdown results. Redact device identifiers.
6. For stock operation switch off normally and use a clean card. To disable on this card, create OPENNX/DISABLE.TXT on a computer. To uninstall remove only this package's autoexec.sh and OPENNX folder after backing up your results.

## What the controls do

The last touched tile is amber. Tap to cycle. Nothing persists after exit.

- FRAME cycles 2.39, vertical 9:16, 2.35, off and 1.85. GRID and CENTER toggle thirds and a crosshair. Thin guides can cover small touch areas.
- FORMAT TARGET changes the assumed centered image area for 1920 x 810 at 24p, 1920 x 1080 at 30p or a 3:2 photo. Framing is approximate until calibrated. Guides do not crop files.
- SHUTTER TARGET shows example exposure times and rounded angles using 360 x fps x seconds. WB NOTE cycles color temperature references. These are planning aids. Set the actual values in Samsung's menus. The 24p starting point is Movie Size 1920 x 810, Movie AE Manual and 1/50 s if selectable. Check exposure and flicker on a test clip.
- GUIDES hides the panel. Fn brings it back. EXIT ends the application until the next SD launch. No live telemetry, open gate, AI, video grading or recording control is included.

## Optional separate JPEG test

On a computer change OPENNX/MODE.TXT to one line containing FILM. In OPENNX/DARKROOM place a copy of a trusted baseline camera JPEG named INPUT.JPG and rename ARM.TXT to RUN.TXT. Use plain text with no BOM. Without a valid-sized input the app searches DCIM subfolders for the newest eligible JPG within a limited scan. Allow at least 32 MiB free. Power on and leave the camera idle for at least 40 seconds and until all writes finish. No panel appears. Shut down normally before checking the card.

RUN.TXT becomes DONE.TXT even on failure. Check REPORT.TXT for COMPLETE. AMBER, NIGHT, SLIDE and SILVER are independent recipes with grain and bloom. Each JPEG is one quarter the input width and height. EXIF and orientation are omitted. No originals are edited. A failed job may leave partial outputs. Archive all four results and the report before renaming DONE.TXT back to RUN.TXT for another test. Restore CINEMA in MODE.TXT for the panel.

## Build and validation

Linux with DejaVu Sans, Python 3, Pillow, ziglang 0.13.0, cc, make, curl and qemu-arm. From the repository root run

    sh cinema/build.sh
    sh film/compile.sh
    dist/preview panel > panel.ppm
    dist/preview guides > guides.ppm
    python3 -m ziglang cc -DTEST_PIPE -Idist -target arm-linux-musleabi -mcpu=cortex_a9 -static -Os -s -fno-sanitize=all cinema/panel.c -o dist/testpanel
    python3 cinema/test.py qemu-arm dist/testpanel

For a source build put cinema/autoexec.sh at the card root, dist/nxpanel in OPENNX and dist/nxfilm in OPENNX/DARKROOM. Create empty OPENNX/ENABLE.TXT and set OPENNX/MODE.TXT to CINEMA. Include the license notices with redistributed builds.

Simulated X11 packets under ARM emulation exercised RGB565 and 24-bit depth with 32-bit pixels, taps, drawing and exit. The test substitutes pipes for the local X socket. It cannot verify real display access, stacking, touch routing or power behavior. A 5472 x 3648 JPEG yielded four 1368 x 912 results under emulation. A repeated launch, a damaged file and existing output were also checked using a test launcher with local paths.

## References and scope

- [Samsung NX2000 specifications](https://www.samsungmobilepress.com/media-assets/nx2000?tab=specs) for native movie formats.
- [NX2000 Leica project](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware) for the portrait display convention. No overlay, button handling or recipes copied.
- [NX2000 HDMI](https://github.com/michumichifu/nx2000-hdmi-live), [NX2000 modding](https://github.com/hunkreborn/Samsung-NX2000-Moding-Hack) and [Samsung NX research](https://github.com/ge0rg/samsung-nx-hacks) for platform context.
- [Kernel](https://github.com/atsidaev/samsung-nx-kernel), [NX300](https://github.com/HausnerR/nx300-hacks), [NX1 and NX500](https://github.com/ottokiksmaler/nx500_nx1_modding) and [multi-camera control](https://github.com/ajavamind/Multi-NX-Camera-Control) are adjacent projects. No device-specific patches imported.
- [Arcane Lantern](https://github.com/ArcaneLantern) reports Sony-specific open gate. [Raspberry Pi camera apps](https://github.com/raspberrypi/rpicam-apps) use a different imaging stack. Neither establishes NX2000 sensor modes or on-camera inference.

Original OpenNX sources are MIT licensed. This software is based in part on the work of the Independent JPEG Group. The binaries also use musl and rasterized DejaVu Sans. See Notices in the compiled package.
