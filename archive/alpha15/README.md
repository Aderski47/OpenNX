# OpenNX Alpha 15 • Movie mode comparison

One-shot diagnostic, NX2000 1.18. ARM emulation tested. [Four-step test completed on one NX2000.](results.md) This reads saved movie preferences and writes a log on microSD. It cannot enable open gate, change exposure or verify live sensor settings. Changes made in Samsung's menu persist as usual. Note your original movie size before starting.

1. Back up the card. Use a separate clean camera-formatted card. With power off copy the contents of SD_ROOT to the root, keeping autoexec.sh alongside OPENNX. Keep Alpha 14 separate.
2. Boot normally. The panel should appear after about eight seconds. The amber words prompt you to choose a Samsung mode. They are not a live reading. Allow two minutes for the sequence. No recording, HDMI or extra computer software required.
3. For each step use Samsung Menu > Movie Size. If necessary tap HIDE first and tap the small NX tab after closing Samsung's menu. Return to shooting view, wait a second, then tap the amber target once. Keep other settings unchanged.
   - 1920 × 1080
   - 1920 × 810 at 24 fps
   - 640 × 480
   - 1920 × 1080 again
4. The fourth successful tap closes the panel. EXIT stops early. If hidden or unresponsive, avoid blind taps and allow 160 seconds from power-on for timeout. Restore your preferred movie size if needed. Wait for card activity to finish, then power off normally.
5. Return OPENNX/A15LOG.TXT or A15RUN.TXT if interrupted. Either file prevents automatic relaunch. Copy the log before removing it for another run. Switching cards with power off returns to your usual setup.

The reader filters prefman info 1 for selected field names. Each tap parses prefman dump 1 in memory. Only the candidate movie field and small numeric fields that change then return are logged, never the complete table. Names and numeric offsets are independent observations. A missing field, cached values or no change cannot rule out a scaler. One changing preset can drive many internal controls.

The [archived IPCM build file](https://github.com/atsidaev/samsung-nx-kernel/blob/780274609c6c874d08ea9007a53cfbb3231cefa5/drivers/media/video/drime4/ipcm/Makefile) excludes V4L2 and framework objects. The [IOCTL header](https://github.com/atsidaev/samsung-nx-kernel/blob/780274609c6c874d08ea9007a53cfbb3231cefa5/include/media/drime4/ipcm/d4_ipcm_ioctl.h) includes resize completion events. Neither proves independent aspect control in production firmware.

Build with Linux, ziglang 0.13.0, Python 3, Pillow, DejaVu Sans. Run sh build.sh then python3 test.py /usr/bin/qemu-arm. Install ../dist/nxgate with A15.TXT in OPENNX. Test data are simulated.
