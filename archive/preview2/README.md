# OpenNX Preview 2 • NX2000 display check

Experimental one-shot test. No overlay appears. Use a clean spare camera-formatted card after backup. Copy SD_ROOT contents to the root. From source use autoexec.sh at the root and create OPENNX/P2.TXT. Keep other launchers off this card.

Prepare the unlocked lens and a bright evenly lit wall. Start timing at power-on. Keep the camera still in shooting mode. For the first 15 seconds leave the lens clear. From 15 to 25 seconds hold an opaque card close in front of the lens without touching it. Remove the card and keep aiming at the same wall until 45 seconds. Avoid menus, recording and button presses. After card writes finish, switch off normally. Send OPENNX/P2LOG.TXT or P2RUN.TXT if interrupted. Either prevents repeat runs. Return to your previous card with power off.

Reads 8 rows of /dev/fb0 about once a second for 24 samples after a 7 second launch delay. Saves only timing, diagnostics and channel averages or checksums. No pictures saved or camera settings written. The 4 bytes are uncalibrated. A matching bright-dark-bright response is evidence for further testing. UI changes alone may affect these numbers. A flat result cannot exclude a separate video layer. A read failure is inconclusive. Tested on a simulated framebuffer only.
