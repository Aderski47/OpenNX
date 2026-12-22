# OpenNX Alpha 6 | Manual mode calibration

One-shot read-only diagnostic for the NX2000. Alpha 5 reported saved P despite the operator selecting Manual. This build compares settings during one session. Amber values are instructions for the operator. They never set or verify exposure. The MP4 checker is omitted for this test.

## Run

1. Back up the card. With the camera off, use a clean spare card and a charged battery. Save the Alpha 5 logs and keep that installation separate. Never merge OPENNX directories. From the compiled ZIP place the contents of SD_ROOT at the card root. Eject safely.
2. Start normally. The panel should appear after about eight seconds. It allows two minutes in total. If needed use HIDE and Fn while navigating Samsung menus. If the overlay disappears or the camera becomes unresponsive, stop tapping and allow at least 160 seconds from startup for the test to end. Avoid interrupting writes.
3. Use Samsung controls to set each target below. Return to the shooting screen and verify the setting there. Wait a second and tap the amber instruction once to save that reading. Keep other settings unchanged where possible. Do not record during this test.
   1. Manual at 1/50
   2. Manual at 1/100
   3. Program (P), any shutter
   4. Manual at 1/50 again
4. When DONE appears tap EXIT. Wait for card activity to finish, power off normally, then copy OPENNX/A6LOG.TXT. If a step fails or times out please keep the partial log and report the last step. If READ FAILED appears, do not advance the Samsung setting. Exit and send the log. No clip needed.
5. An existing A6LOG.TXT prevents relaunch. Archive and rename it on a computer for a deliberate retry. To uninstall remove only this package's autoexec.sh and OPENNX directory after saving the log. You can also use a clean card. Restore your usual exposure settings manually as needed.

## Interpretation

At startup and at each capture the tool reads Samsung's preference group 1. It logs three observed fields and compares aligned small values in the first 2048 bytes in memory. No raw dump is saved. Candidate mode fields must follow M, M, P, M. The shutter test looks for a 16-unit increase over one stop and a return to baseline. These are hypotheses. Related fields may change together, alternative encodings may be missed, and preferences may not reflect the active recording state. The displayed target comes from the test sequence. Never infer recorded shutter from it.

Field hypotheses use the [NX2000 community project](https://github.com/xuemingyu2009-tech/nx2000-leica-m11-firmware) as a reference. There are no preference writes, firmware changes or key grabs.

## Build and tests

Linux with Python 3, Pillow, DejaVu Sans, ziglang 0.13.0 and qemu-arm on PATH. From this directory run

    sh build.sh
    python3 test.py qemu-arm

The simulated ARM test substitutes synthetic preference rows and X events, exercises a fixed old mode value and changing alternate field, hide/reopen, exit, display error and shortened timeout. It cannot verify hardware behavior. Deploy ../dist/nxcal and a plain A6.TXT marker under OPENNX with autoexec.sh at card root. Include MIT, musl and DejaVu notices when distributing binaries.
