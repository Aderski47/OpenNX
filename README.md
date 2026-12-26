# OpenNX · Samsung NX2000

A small shooting overlay for the NX2000 running body firmware **1.18**. The aim is to compose, check focus distances and time a shot while Samsung handles capture, playback and power.

**Current build · [Daily 02](daily/README.md) · Experimental · ARM simulation passed · Camera validation pending**

> **Alpha 19 is withdrawn. Do not boot it.** One camera froze at startup and the power switch stopped responding. The archived launcher is inert. Older downloads remain affected. Use a clean card for regular shooting.

<table>
<tr><th width="66%">NX2000 · 20–50 mm ED II</th><th width="34%">Daily 02 · UI simulation</th></tr>
<tr>
<td><img src="blueprint/preview.png" width="100%" alt="Monochrome blueprint of the Samsung NX2000 with its zoom lens"></td>
<td><img src="daily/preview.png" width="100%" alt="Daily 02 home menu and framing controls"></td>
</tr>
</table>

**[Control 03](control/README.md)** is a separate full-screen experiment with confirmed-on-tap requests for P/M and two shutter preferences, plus live debug logging. Camera validation pending. Never mix launchers.

## Start here

| Question | Read |
|---|---|
| What works on a real camera? | [Evidence and known failures](docs/EVIDENCE.md) |
| What should we build next? | [Roadmap and release criteria](ROADMAP.md) |
| Where do I resume development? | [Developer handoff](AGENTS.md) |
| Which community results can we reuse? | [Related projects](docs/REFERENCES.md) |
| Where did the alphas go? | [Archive index](archive/README.md) |

Tap NX to open or dismiss the [Daily menu](daily/DESIGN.md). A/B presets recall framing only. Glass transparency depends on the camera display. Its framing lines, thirds, center mark, independent timer and depth-of-field estimates are display aids. It does not change exposure, focus, frame rate or recorded pixels. The optional trial lasts up to three minutes. Read the [trial instructions](daily/README.md) first. Never combine startup scripts.

## Other work

- [Live metering](live/README.md) and [movie modes](gate/README.md) are research. No verified live zebras, open gate or full-HD 24p.
- [Bench](bench/OpenNX-Bench.html) and [Scopes](scopes/OpenNX-Scopes.html) run on a computer. Download the HTML to use locally.
- Film work is paused. [Video LUTs](film-video/README.md), [desktop simulator](film-studio/README.md) and [Clip Check](film-check/README.md) stay separate from Daily.

The root `SD_ROOT`, `START-HERE.txt`, `Read-log.html` and `build.py` belong to the legacy **0.1.1 boot diagnostic**. Its CI artifact is not a Daily release. No stable daily-use build has been published.

Independent project · [MIT license](LICENSE) · External projects retain their own terms.
