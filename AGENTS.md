# OpenNX developer handoff

Read [the project overview](README.md), [roadmap](ROADMAP.md) and [evidence](docs/EVIDENCE.md) before proposing changes. Check the latest commits and open issues for newer results. Update those records in the same change when a milestone, failure or decision changes. Keep one ordered queue in ROADMAP.md.

## Resume here

Use [Control 03](control/README.md) for the full-screen dashboard and streamed logs. Keep its settings experiments separate from Daily. For the display-only fallback work in [Daily 02](daily/README.md). Preserve the [menu conventions](daily/DESIGN.md). Baseline [007e86c](https://github.com/Aderski47/OpenNX/commit/007e86c5faf2310600731db766d7a040d033d943) derives from Alpha 17. The active trial is experimental, with no on-camera result yet. See the first open roadmap task. The archive is historical source. Never use the highest alpha number to select a build.

- Preserve native startup, touch outside the tab, physical REC, playback, sleep and shutdown. Keep Alpha 19 inert. Avoid startup retries and camera preference writes in Daily.
- Validate the smallest change offline first. Separate host, simulated ARM and actual camera results. Do not repeat field work already answered by the evidence log.
- Consult [related projects](docs/REFERENCES.md) before adopting a technique. Record the revision, scope, license and independent test. Keep proprietary firmware, binaries from others, private logs, photos, video, serials and network identifiers out of Git.
- Keep the field workflow usable with Windows and a spare card. Film work is paused. Do not change the legacy diagnostic while packaging Daily.

## Checks from repository root

```sh
python3 tools/check_daily.py
cc -std=c99 -Wall -Wextra -Werror live/meter.c live/test.c -o /tmp/opennx-meter
/tmp/opennx-meter
(cd daily && sh build.sh && python3 test.py /absolute/path/to/qemu-arm)
```

Daily ARM checks need Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm. Run the launcher check on a host with dash. It substitutes a temporary directory and a harmless stub. Never run the real card launcher on a development host. The existing GitHub workflow builds the 0.1.1 diagnostic only.
