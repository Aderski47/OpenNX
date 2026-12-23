#!/bin/sh
# One-shot display metadata check. No video device is opened.
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/P1.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] || exit 0
 [ ! -e "$d/P1LOG.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX Preview 1"
  sleep 10 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  for f in /dev/video* /dev/media* /dev/v4l* /dev/fb* /dev/graphics/fb* /dev/dri/card* /dev/*drime* /dev/*d4* /dev/*preview* /dev/*jpeg* /dev/*disp*; do
   if [ -e "$f" ]; then echo "Node $f"; fi
  done
  for p in /sys/class/graphics/fb* /sys/class/video4linux/* /sys/class/drm/card* /sys/class/media/*; do
   [ -d "$p" ] || continue
   echo "Interface $p"
   for k in name virtual_size bits_per_pixel stride mode status; do
    [ -r "$p/$k" ] || continue
    if IFS= read -r value < "$p/$k"; then echo "$k=$value"; fi
   done
  done
  if [ -r /proc/fb ]; then
   while IFS= read -r line; do echo "Framebuffer $line"; done < /proc/fb
  fi
  for f in /usr/lib/*[Pp]review*.so* /usr/lib/*[Cc]amera*.so* /usr/lib/*[Vv]iewfinder*.so* /usr/lib/*[Vv]4l*.so* /usr/lib/*drime*.so*; do
   if [ -f "$f" ]; then echo "Library ${f##*/}"; fi
  done
  echo "END"
 ) > "$d/P1RUN.TXT" && mv "$d/P1RUN.TXT" "$d/P1LOG.TXT"
) </dev/null 2>/dev/null &
:
