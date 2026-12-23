# OpenNX Preview 3 • Menu comparison

Experimental NX2000 one-shot. Back up first and use a clean spare camera-formatted card. Copy SD_ROOT contents to its root. For source installs place autoexec.sh at root with OPENNX/P3.TXT as marker. Do not combine launchers.

Time from power-on. Stay in normal shooting view with Samsung icons for 15 seconds. From 15 to 30 seconds leave a full Samsung settings menu open. At 30 seconds return to shooting view. No need to change settings, cover the lens or shoot. After 50 seconds and once card activity stops, turn off normally. Return OPENNX/P3LOG.TXT or P3RUN.TXT if incomplete. Either prevents repeat runs. Swap back to the original card with power off.

No new overlay. Reads five rows in /dev/fb0 at intervals and saves only timing, geometry and counts of pixels containing any nonzero byte, including alpha. A change with the menu can identify visible UI data. This cannot measure exposure or prove access to live video. Tested on simulated data only.
