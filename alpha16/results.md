# Alpha 16 • NX2000 configuration findings

A complete on-camera run found six readable files. The selected entries under /usr/etc and /opt/etc matched by filename. The test did not compare unselected lines, determine path precedence or establish which device profile was loaded at runtime.

The general profile identifies itself as DRIMeIV-NX300 and declares camerasrc, UseConfCtrl=1 and primary and secondary profiles. This label alone does not establish identical hardware or interchangeable firmware.

| Primary field | Observation | Interpretation |
|---|---|---|
| PreviewResolution | 19 pairs, including 720 × 480, 1920 × 810 and 1920 × 1080 | Preview candidates |
| CaptureResolution | 14 pairs, including 1728 × 1152 | Still capture candidates |
| FPS | 3, 15, 24, 25, 30, 50, 60, 100, 120 | No per-resolution or recording pairing in this log |
| VideoResolution | No match | No explicit movie table recovered |

The [reference Tizen implementation](https://github.com/dignsys/libmm-camcorder/blob/tizen/src/mm_camcorder_platform.c#L260-L277) maps preview and capture separately from [video dimensions](https://github.com/dignsys/libmm-camcorder/blob/tizen/src/mm_camcorder_platform.c#L647-L655). This reference has not been matched to the camera's software version. Treat missing fields as unknown. The primary capture list also omits the observed 5472 × 3648 JPEG size, so it cannot be used as a complete description of produced files.

Retain the verified stock outputs from earlier trials. Do not combine the FPS list with dimensions, advertise 1080p24 or assume sensor geometry. Next, check model-specific recording configuration against the installed firmware release offline. A mode must demonstrate actual cadence and scene coverage before being labeled open gate.
