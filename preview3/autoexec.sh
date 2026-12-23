#!/bin/sh
# Read only. Compare Samsung shooting view and an opaque menu.
(
 d=/mnt/mmc/OPENNX
 fb=/dev/fb0
 sys=/sys/class/graphics/fb0
 [ -f "$d/P3.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/P3LOG.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX Preview 3"
  read start rest < /proc/uptime
  echo "start=$start"
  sleep 7 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  read size < "$sys/virtual_size"
  read bits < "$sys/bits_per_pixel"
  read stride < "$sys/stride"
  echo "Geometry $size $bits $stride"
  [ "$size/$bits/$stride" = "480,800/32/1920" ] && [ -r "$fb" ] || exit 1
  echo "Rows 24 200 400 600 775. Each lists nonzero pixels in three 160 pixel sections"
  i=0
  while [ "$i" -lt 14 ]; do
   read up rest < /proc/uptime
   echo "sample=$i uptime=$up"
   for row in 24 200 400 600 775; do
    dd if="$fb" bs=1920 skip="$row" count=1 2>/dev/null |
    od -An -v -tu1 | awk -v r="$row" '{
     for(i=1;i<=NF;i++){
      if($i>0) a=1
      if(++n%4==0){b[int((n-1)/640)]+=a; a=0}
     }
    } END{
      if(n!=1920) {print "Incomplete read",r,n;exit 1}
      printf "%d %d %d %d\n",r,b[0],b[1],b[2]
    }' || exit 1
   done
   i=$((i+1))
   sleep 2 || exit 1
  done
  echo END
 ) > "$d/P3RUN.TXT" 2>&1 && mv "$d/P3RUN.TXT" "$d/P3LOG.TXT"
) </dev/null 2>/dev/null &
:
