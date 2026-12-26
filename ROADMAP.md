# OpenNX roadmap

Updated 2026-12-26 · [Evidence](docs/EVIDENCE.md) · [Development handoff](AGENTS.md)

## Now · Make Daily predictable

Daily 01 is the active source baseline. Keep the current trial opt-in and single-session. The first target is a reliable day of shooting with the physical red button, Samsung Fn, playback and the power switch available throughout.

| Order | Work | Evidence needed to close |
|---|---|---|
| 1 | Test launch and exit failures offline. | Disabled and interrupted launches stay blocked. Missing display, stalled replies and a disappearing X connection terminate within a bound. No auto-restart. |
| 2 | Validate Daily 01 on firmware 1.18 when a spare card is available. | Record normal startup, touch, menu dismissal, EXIT NX and clean power-off separately. No new footage needed for this first check. |
| 3 | Check coexistence with capture and standby. | Compare stock and overlay behavior for stills, physical REC start/stop, playback, sleep/wake and shutdown. Inspect a finished recording for unexpected marks. Distinguish wake from cold boot. |
| 4 | Evaluate longer sessions. | Report actual run duration, repeated cycle counts, card activity and failures. Resolve every freeze, blocked control or damaged file before considering repeated startup. |

**Next code task** — extend the mock display in [daily/test.py](daily/test.py) with disconnect, partial reply and stalled reply cases. Include a shortened test-only watchdog and prove the child exits. Preserve production timing. Launcher regression coverage lives in [tools/check_daily.py](tools/check_daily.py).

## Next · Reduce menu time

1. Make the NX tab movable with a clear tap target. Leave hardware buttons with Samsung. Verify touch outside the tab and after a drag.
2. Add one-tap framing presets and optional recall. Start with session memory. Assess card persistence independently after shutdown tests.
3. Bring back read-only last-clip dimensions and playback FPS on demand after recording. Distinguish recorded metadata, saved preferences and live values. Use supported MP4 fixtures before hardware.
4. Evaluate read-only shutter, ISO and white balance against the native display. Require independent capture evidence before offering any write controls. Keep fixed brightness in Samsung settings.

## Research queue

- **Live exposure** — verify a changing, correctly oriented local luminance source during standby and recording. Suppress stale data. Then test histogram, waveform and zebras in that order.
- **Shooting controls** — investigate faster mode selection, custom presets, interval shooting and double exposure separately. Keep photo composites reversible.
- **Recording modes** — only promote a new mode after checking original file timing, distinct motion frames, field of view and repeatability. Preserve the existing [mode research](gate/1080p24.md).

Film simulation, full interface replacement and physical key remapping are deferred. No HDMI or Linux laptop is assumed for field use. Desktop and automated tests run first.
