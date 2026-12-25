# OpenNX

> **Alpha 19 withdrawn. Do not install or boot it.** A black screen and unresponsive power switch were reported at startup. Cause unknown. The current Alpha 19 launcher is disabled. Previously downloaded packages and cards are unaffected. With power off and the battery removed, set the modified card aside. Check normal Samsung startup and shutdown without that card. Preserve media and logs before changing the card.

[New development base • NX Film Studio](film-studio/README.md) — desktop simulator only. The camera build remains on hold.

[Alpha 14 Frame](alpha14/README.md) adds a framing menu, grid, crosshair, saved preferences and approximate MP4 write activity. ARM simulation passed. Hardware validation pending.

[Alpha 13 recording test](alpha13/README.md) adds two touch-through 2.35:1 guides and MP4 activity logging. Guide visibility, touch, recording and shutdown confirmed on one NX2000.

[Alpha 12 zebra check](alpha12/README.md) tests stripes with labeled synthetic bars and saved JPEGs. Hardware validation pending.

[Alpha 11 Studio](alpha11/README.md) brings together saved preferences, still EXIF, movie timing and JPEG scopes. Read-only camera trial, hardware validation pending.

[OpenNX Bench](bench/OpenNX-Bench.html) runs locally on a computer. Download the HTML file and open it in a browser to compare logs and original JPEG metadata from a removable drive. It does not provide live camera control.

[Alpha 10 exposure monitor](alpha10/README.md) displays saved JPEG scopes and separately tests screen brightness sampling. No live video scopes yet. Hardware testing pending.

[Offline scopes viewer](scopes/OpenNX-Scopes.html) for browser video analysis. [Alpha 9 shutter trial](alpha9/README.md) recognizes additional saved shutter codes. Hardware activation unconfirmed. Test only while idle.

[Alpha 8 experimental controls](alpha8/README.md) can change saved shooting settings on APPLY. Idle testing only. Hardware verification pending.

[Alpha 7 cinema dashboard](alpha7/README.md) combines refreshable M/P and shutter readings with separate last-clip metadata. Read-only, hardware test pending.

[Alpha 6 manual calibration](alpha6/README.md) compares read-only preference samples. Alpha 5 reported P when Manual was selected. Treat its mode and shutter readings as unreliable.

[Alpha 5 Clip Check](alpha5/README.md) reads MP4 timing and samples saved preferences. Experimental, read-only and pending hardware validation.

[Alpha 4 Fn trial](alpha4/README.md) adds HIDE and reopen for 60 seconds. Alpha 3 visibility and touch confirmed on one NX2000.

[Alpha 3 visibility trial](alpha3/README.md) sends opaque pixels. Alpha 2 received a tap while invisible. Avoid rerunning Alpha 2.

[Cinema Alpha 2 touch trial](alpha2/README.md) tests a single temporary panel after a successful D1 check. Hardware validation pending.

**Pause Cinema Alpha 1 testing.** Split overlays, unresponsive touch and unavailable REC were reported on an NX2000. Check stock operation first. [D1 display diagnostic](diagnostic/README.md) runs without the overlay.

**[Cinema 0.2.0 alpha 1](cinema/README.md)** — Experimental dark Fn panel, framing guides and separate JPEG processor. Hardware testing pending. The root SD_ROOT remains the 0.1.1 diagnostic.

Open-source Samsung NX2000 cinema camera modification

**0.1.1 | Hardware test build | MIT**

OpenNX starts with one question. When does the NX2000 run a script from a removable SD card? This diagnostic writes a short receipt when Samsung's startup mechanism invokes it and immediately exits. It cannot guarantee that every power switch cycle or wake will invoke the script.

The long-term goal is a lightweight cinema interface for the NX2000. This build contains no new menus, recording modes or exposure controls.

## Try the diagnostic

1. Check your camera model and firmware. The initial target is **NX2000 1.18**. No real camera result has been recorded yet.
2. Use a spare writable card already readable by the camera. Keep important footage on a different card. Back up the test card first.
3. Extract the release ZIP on your computer. Copy the **contents** of [SD_ROOT](SD_ROOT) to the card root beside DCIM. Never overwrite another startup script or mix this with other mods.
4. With the camera off, insert the card. Switch on normally, wait until ready, then switch off and wait until writing stops. No screen change is expected.
5. On your computer, open Read-log.html and choose OPENNX/BOOT.LOG. The viewer runs offline. Each valid row represents one invocation. The time relies on the camera clock.

If the log is missing, see [the test procedure](START-HERE.txt). A missing row can also mean that writing failed. Keep normal power cycles and standby trials separate. Stop testing if shutdown, playback or recording behaves unexpectedly.

## Return to stock

Power down fully, wait for card activity to stop and use a clean card. To remove OpenNX, archive the log and remove only the supplied autoexec.sh and OPENNX directory. Renaming ENABLE.TXT to DISABLE.TXT suppresses logging but leaves the script on the card.

## What touches the camera

Read [the entire script](SD_ROOT/autoexec.sh). The intended write target is /mnt/mmc/OPENNX/BOOT.LOG. It reads kernel uptime and boot ID when available. No service files, network listener, firmware installer or resident process is included. The actual SD path and firmware launch behaviour are still hardware assumptions. Avoid sharing raw logs publicly because they contain timestamps and boot identifiers.

## Development

Run the following from the repository root in Linux with Python 3.10+, dash and Node.js. Only Python's standard library is required for the build. Windows users can unpack the release without installing dependencies.

```sh
python3 check.py
python3 build.py
node test-viewer.js
```

The build creates a reproducible ZIP and SHA-256 file in dist. CI runs on pushes and pull requests and uploads the tested files as a workflow artifact. A maintainer can publish those files from the matching tag after checking the result. No automatic publishing or device flashing.

## Evidence and scope

| Check | Status |
|---|---|
| Temporary-directory launch tests | Passed locally |
| Offline log viewer parsing | Covered by host tests |
| Firmware 1.18 cold startup | Awaiting camera |
| Repeated power switching and standby | Awaiting camera |
| Clean-card comparison | Awaiting camera |

Use the hardware report form for counts, firmware and anomalies. The next milestone is repeatable starts without interference with recording or shutdown. Separate wake handling depends on those results.

Community references for the startup convention include [Multi-NX](https://github.com/ajavamind/Multi-NX-Camera-Control) and [NX2000 M11 overlay](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware). This independent project includes no third-party camera binaries. Samsung has not endorsed it.
