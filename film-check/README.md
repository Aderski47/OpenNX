# OpenNX Clip Check

Developer preview for [NX Film Studio film-only at ce1f9bc](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/ce1f9bc23d9d7dc9884c00db426d9e16d4414565/nx-film-studio). No SD installer. Keep using the working film-only setup. No camera test has been performed on this change.

## Intended interaction

Tap the capsule for Film Studio or drag to reposition. Hold still for 700 ms and release to open Clip Check. After recording has stopped and the card is idle, tap Read Clip. Live View closes the page. The page times out after eight seconds, renewed on read. It covers recording indicators and cannot detect active recording.

Only Read Clip initiates an MP4 lookup. The checker reads the lexically highest MP4 filename in the highest numbered DCIM directory, which can differ from the newest recording. It shows that filename, encoded dimensions, playback fps and sample count. No changes to capture, boot scripts, hardware keys or film processing. For desktop grading see [Film for Video](../film-video/).

## Offline reproduction

Use a local copy of the pinned nx-film-studio directory with LF line endings. From this directory on a development machine run

```sh
base=/path/to/nx-film-studio
gcc -O2 -I"$base/sim" host.c -o check
./check example.MP4 preview.bgrx
python3 integrate.py "$base" /tmp/nx-check-source
python3 -m ziglang cc -target arm-linux-gnueabi -mcpu=cortex_a9 -marm -ffreestanding -fno-builtin -fno-sanitize=all -fno-stack-protector -O0 -c /tmp/nx-check-source/nx_film.c -o /tmp/nx-check.o
```

Host output is 800 × 480 BGRX with a generic clip label. Exit code 1 means unsupported input. The script checks the original C source hash and creates a new source directory. The ARM step produces an unlinked object only.

## Verification and limits

Two camera files returned 1920 × 810 at 24.000 fps with 172 samples and 1920 × 1080 at 25.000 fps with 161 samples. A 1024-byte truncated copy of the first file was rejected. The host harness bypasses camera file discovery and touch. Hardware behavior, shutdown and recording remain unverified.

Supports ordinary AVC1 MP4 under 2 GiB with one timing run and one sample description. Directory and metadata scans are bounded. Extended-size boxes and varying timing are unsupported. Metadata alone cannot establish shutter speed, sensor cadence, file integrity or whether a look was applied.
