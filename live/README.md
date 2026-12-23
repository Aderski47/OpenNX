# OpenNX live exposure processing • host tests only

Preview 3 returned the same counts on all 14 reads. Only the first third of row 24 had nonzero pixels (95). The samples reveal neither the identity of those pixels nor what happened outside the sampled rows. Preview 2 also produced zero channel means in the center. Retire ordinary fb0 reads for scene measurement.

The [NX2000 HDMI project's firmware 1.18 notes](https://github.com/michumichifu/nx2000-hdmi-live) describe a 720 × 480 landscape luma plane with an 800-byte row and 40-byte left margin. This is a candidate layout for testing. Normal shooting and movie mode require independent verification.

nx_measure accepts one stable frame from the caller. It ignores padding and chroma, counts raw luma codes, builds a waveform and emits a one-bit diagonal stripe mask. Pass explicit black and white codes. At 95% the inclusive thresholds are 243 for 0–255 or 225 for 16–235. These are preview code thresholds, not sensor clipping or calibrated IRE. The marked count includes gaps between stripes. Hide the overlay on missing, stale or invalid frames.

Run with cc -std=c99 -Wall -Wextra -Werror meter.c test.c -o /tmp/nx-test && /tmp/nx-test

No camera reader, display compositor or SD launcher is included. Next integration gate is an independently verified source of fresh frames during ordinary LCD use. Check range, orientation, video crop and latency before drawing. Keep HDMI mode and camera settings unchanged.
