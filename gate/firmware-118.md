# Samsung NX2000 1.18 • movie mode evidence

**Decision.** No ordinary movie preset examined selects 1920 × 1080 at 24 fps or full-field 3:2 recording. A menu that only changes the saved preset cannot promise either result.

## Evidence

The supplied ZIP passed its CRC check. Its 345,030,560-byte payload reports NX2000, version 1.18 and build SR1_F1410201. The eight selected general and primary camera configuration values in the camera log agreed with the extracted files, including the DRIMeIV-NX300 profile name. The app and capture library are NX2000-specific. A shared profile does not establish interchangeable camera firmware.

The ordinary movie selection in di-camera-app-nx2000 resolves the image dimensions and frame rate separately from the same preset before passing width, height and frame rate to the camcorder. The resolution selection and associated rate logic yield these nominal pairs. These are software requests. Actual recording still depends on which options the UI exposes and what the downstream pipeline accepts.

| Selection | Image | Base fps | Rate after 60-to-50 and 30-to-25 conversion | Recorded in these trials |
|---|---|---:|---:|---|
| 0 | 1920 × 1080 | 60 | 50 | untested |
| 1 | 1920 × 1080 | 30 | 25 | 25 fps, two clips |
| 2 | 1920 × 1080 | 15 | 15 | untested |
| 3 | 1920 × 810 | 24 | 24 | 24 fps |
| 4 | 1280 × 720 | 60 | 50 | untested |
| 5 | 1280 × 720 | 30 | 25 | untested |
| 6 | 640 × 480 | 30 | 25 | 25 fps |

Selection numbers refer to internal movie choices. Only 1, 3 and 6 have matching on-body preference observations in Alpha 15. The low-resolution special branch and sharing fallback are outside this table. The rate conversion leaves 24 unchanged. Do not infer high-speed capability from the generic FPS list or assume untested entries are selectable. A saved preference alone does not verify physical capture cadence.

## Image processing

The general configuration disables the optional input and output video scalers. The named H.264 encoder is omx_h264enc. The capture library includes separate Full HD and VGA processing paths and crop and resize functions. The ordinary input/output scaling flag does not describe every hardware step. The primary camera file lists 1728 × 1152 under still capture. The normal movie selector does not pair it with a movie rate.

The calibration clips show nearly full width at 1080p and nearly full height at VGA. These are distinct observations. A single frame with both properties is still required. The next engineering question is which source rectangle is delivered upstream of the Full HD resize stage, and whether that stage receives enough image height for full-field encoding. No proof of independent adjustment was found.

## Verification boundaries

Offline static inspection only. No camera executable was run or modified. No firmware, proprietary code or user media is included here. The UBI reader warned of non-block-aligned trailing data when reading the outer package. The filesystem index walk reported zero bad blocks and the inspected ELF section tables ended at their file boundaries. This is not a firmware authenticity check. No installation or preference write is recommended.
