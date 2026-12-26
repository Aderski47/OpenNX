# Camera evidence and decisions

Last reviewed 2026-12-26. One NX2000 was used for operator reports. Logs and media stay private. Findings apply to the named build only.

| Build or observation | Evidence | Decision |
|---|---|---|
| Early Cinema, Alpha 2 | Operator saw a split display, lost touch or REC, and invisible controls in early builds. | Avoid full-screen takeover and hidden touch targets. |
| [Alpha 13](../archive/alpha13/README.md) | Two guide lines stayed visible. Operator confirmed touch, REC and normal shutdown. Log showed file growth and exit 0. | Retain touch-through guides. Growth is only a delayed write signal. |
| [Alpha 15](../archive/alpha15/results.md) and [16](../archive/alpha16/results.md) | A movie-size preference followed the requested presets. Configuration lists mixed capabilities. | Never derive a supported resolution and FPS pair by combining lists. |
| [Alpha 17](../archive/alpha17/README.md) | Log showed MP4 growth, manual exit and exit 0. | Reuse its small overlay. Drop preference writes and card scanning. A clean process exit alone cannot establish power-off reliability. |
| Alpha 18 | Only a start marker was available. | Inconclusive. No successful shutdown inferred. |
| [Alpha 19](../archive/alpha19/README.md) | Black screen, green indicator and unresponsive power switch. Log reached the dashboard and HOME mapping request. Normal operation returned without the affected setup. | Withdrawn. Cause unknown. Do not retry or re-enable. |
| NX Film Studio film-only | Operator reported a successful trial and preferred it to the full replacement. | Adopt the small-entry design principle. No stability claim for OpenNX follows from this trial. |
| [Daily 01](https://github.com/Aderski47/OpenNX/blob/a770f6ef44518cae0abd9e5e8567f6a340243e23/daily/README.md) | ARM mock passed guide geometry, menu navigation, timer visibility, idle return and exit. Host tests cover launcher gating. | Unverified on camera. No automatic second launch. |
| [Daily 02](../daily/README.md) | ARM simulation passed all five pages, NX dismissal, A/B recall, focus adjustments, timer, alpha byte selection, hide and exit. Mock display stalls, partial replies and disconnects terminated. | Physical opacity, touch speed, Samsung coexistence and shutdown remain unknown. No settings writes. |

## Control 03 handoff

The operator confirmed Daily 02 glass on the camera. The receipt contained only the launch marker. A clean exit and the cause of the incomplete log remain unknown. Control 03 streams diagnostics and isolates Alpha 8 mode and shutter actions behind explicit confirmation. ARM mock and host launcher tests passed, including stale and failed commands. Actual camera behavior is unverified.

## Capture facts

Original clip checks showed **1920 × 810 at 24.000 fps** with 172 samples and **1920 × 1080 at 25.000 fps** with 161 samples. These are MP4 playback rates. They do not establish physical exposure time or distinct sensor frames. An earlier 24 selection still produced 25 fps. Never label a menu selection as a measured result.

The operator fixed screen brightness in Samsung settings. The native histogram disappeared during REC. Previous framebuffer reads did not track scene changes. Stay with [offline meter tests](../live/README.md) until live input is proven. Frame lines never expand sensor coverage.

## Add a result

Append the date, build commit, firmware, test method, observed result, unknowns and next decision. State whether evidence came from a host test, ARM simulation, camera observation, log or original file. Contradictions stay visible until resolved. Use the [hardware template](../.github/ISSUE_TEMPLATE/hardware.md) for field reports. Never publish raw logs, identifiers or media.

## Edge 04 handoff

Control 03 hardware log recorded a fixed eight-second launcher delay, then a mapped tab event 16 ms after the display timer started. The operator requested icons visible without a tap. Manual and Program preference readbacks matched. The process timed out at 180 seconds with exit 0. This does not verify optical exposure or physical power-off.

Edge 04 removes the wait and tab. Mock ARM tests covered deferred display availability, absent and denied endpoints, two edge windows, zero-alpha background, untouched center, selection, cancellation, stale and failed commands, hide and exit. The host launcher test verified one-session logging. Real startup timing, stacking and zero-alpha LCD output remain open.
