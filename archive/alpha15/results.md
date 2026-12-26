# NX2000 movie presets • Alpha 15

One NX2000 completed the four-step comparison. All four preference reads succeeded. The only aligned word matching the return-to-start filter was 0x490 in application preferences (group 1).

| Samsung selection requested | Observed value | Separate calibration clip format |
|---|---:|---|
| Full HD | 1 | 1920 × 1080 at 25 fps |
| Cinema | 3 | 1920 × 810 at 24 fps |
| VGA | 6 | 640 × 480 at 25 fps |
| Full HD again | 1 | No separate repeat clip |

The log contains 16 relevant names, including APPPREF_MOV_SIZE_NX2000. It lists names separately from values. The association is consistent with the [community mapping](https://github.com/hunkreborn/Samsung-NX2000-Moding-Hack/wiki/Enable-1080p-60fps!-YES-60-FPS). Mode labels are operator prompts. No video was inspected by Alpha 15. Do not infer a frame rate from this field alone.

## Limits and decision

The reader compares up to 512 aligned 32-bit words in the first 2 KiB, requires all four readings and discards values over 8192. It cannot rule out packed flags, larger numbers, other preference groups or runtime-only state. None of the 16 filtered names explicitly identify independent crop or scaling controls.

Treat 0x490 as a preset identifier for readback. No arbitrary width or height has been established. Avoid guessing additional preset values. For a full-field 3:2 image carried in a 16:9 stream, the remaining evidence needed is a supported path to select both source rectangle and output scaling before encoding. Verify resulting scene coverage on both axes using the gate tools. A display guide, file aspect flag or software stretch cannot restore discarded image content.
