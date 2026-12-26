# Related projects and reuse decisions

Reviewed 2026-12-26. Links pin the revisions examined. These are reference projects. No external source or camera binaries were added in this cleanup.

| Project | Useful evidence | OpenNX decision |
|---|---|---|
| [NX Film Studio, film-only](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/blob/ce1f9bc23d9d7dc9884c00db426d9e16d4414565/nx-film-studio/src/nx_film.c) | The operator preferred the small floating entry over the full replacement. Upstream separates tap and drag. | Preserve native key ownership. Prototype moving the NX tab and test drag versus tap in the simulator. Exclude repeated launches and photo processing. |
| [NX2000 HDMI live](https://github.com/michumichifu/nx2000-hdmi-live/tree/ca7959629150c9eebd42bec1cd8e121778dd3bb1) | The author reports 720 × 480 preview data on 1.18 despite a 1080 HDMI signal. | Keep preview, encoded resolution and panel dimensions separate. Test padding and luma range in [live](../live/README.md). LCD access during recording remains unverified. No HDMI dependency. |
| [NX2000 Moding Hack](https://github.com/hunkreborn/Samsung-NX2000-Moding-Hack/tree/96aced39765f3490369b54f54748cdeea3b6e2de) | NX2000 1.18. The bundled launcher starts network services and remote helpers. Keep it out of Daily. Community preset references informed the [Alpha 15 comparison](../archive/alpha15/results.md). | Use independent readback and original recordings. No automatic developer settings or record-limit changes. |
| [Samsung NX hacks](https://github.com/ge0rg/samsung-nx-hacks/blob/c4587838970a5d5bed4ed373b8b71cde122b6997/README.mdwn) | The support table lists NX2000 on DRIMeIV. A [shutter example](https://github.com/ge0rg/samsung-nx-hacks/blob/c4587838970a5d5bed4ed373b8b71cde122b6997/sdcard/shutter.sh) describes timed Manual/Bulb input. No NX2000-specific timing validation is included there. | Use it to identify model-specific questions. Reproduce findings on 1.18 before relying on them. |
| [Samsung NX kernel](https://github.com/atsidaev/samsung-nx-kernel/commit/780274609c6c874d08ea9007a53cfbb3231cefa5) | The cited snapshot comes from the NX300 source package. | Treat driver names as research leads. Do not assume NX2000 compatibility or transplant a kernel. |

For each future adoption, record the exact revision, license for the files concerned, attribution, local reproduction and failure behavior. If redistribution terms are unclear, keep a link and independently implement the behavior.
