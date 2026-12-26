# OpenNX Cinema on NX Film Studio

Desktop prototype based on [film-only at ce1f9bc](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware/tree/ce1f9bc23d9d7dc9884c00db426d9e16d4414565/nx-film-studio). This desktop experiment is paused. The active camera baseline is [Daily](../daily/README.md). Alpha 19 remains withdrawn. There is no SD launcher or camera executable in this directory.

## Design

The film-only branch retains the native shooting screen and adds a draggable film capsule. Its host bridge renders a pill, selector, stock preview, roll and darkroom screens. Its hardware implementation listens for shutter releases passively. Blind mode can change the quick-view preference. Its launcher tries to close inherited descriptors, checks for display readiness and allows up to five launches. These differences deserve attention after the prior startup freeze. The root cause remains unknown. Future device work should keep native button ownership, leave Blind mode off, avoid retries and require explicit activation.

cinema.c compiles the upstream host bridge into one translation unit. It adds a cinema dashboard, simulated controls and a two-frame RGB blend, and calls the upstream film selector, capsule renderer and darkroom processor. No key interception or device commands are added. The simulated HOME and REC events are desktop inputs only. Resolution pairs, exposure and mode selections are design targets. They do not set any camera preferences or start a recording.

## Build the desktop simulation

Use Linux with GCC, Python 3 and Pillow. Obtain the upstream checkout separately at the pinned revision. Set STUDIO to the absolute path of its nx-film-studio directory. Run from this directory.

    gcc -O1 -shared -fPIC -I"$STUDIO/sim" cinema.c -o /tmp/opennx-film.so
    python3 test.py /tmp/opennx-film.so
    python3 export.py /tmp/opennx-film.so OpenNX-Film-Studio.html

The tests exercise the dashboard, all mode buttons, simulated recording, the film page, three blends and distinct renders through the 16 stock profiles. The export uses simulator-rendered controls and samples synthetic RGB patches into a 13 by 13 by 13 color lattice per stock. The browser interpolates these values for local image previews. The approximation cannot reproduce spatial effects such as grain and halation. The portable page has its own interaction logic and does not execute the upstream binary. Its PNG export saves the visible 720 by 480 crop, including split comparison when selected. Use Full for a complete grade.

Upstream source, firmware, sample photos and compiled binaries are excluded. The upstream project retains its rights. This directory contains independent integration code and tests.
