#!/bin/sh
# NX2000 only. Read eight central rows once per interval, aggregate in RAM.
(
 d=/mnt/mmc/OPENNX
 fb=/dev/fb0
 sys=/sys/class/graphics/fb0
 [ -f "$d/P2.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/P2LOG.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX Preview 2"
  sleep 7 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  read size < "$sys/virtual_size"
  read bits < "$sys/bits_per_pixel"
  read stride < "$sys/stride"
  echo "Geometry $size $bits $stride"
  [ "$size/$bits/$stride" = "480,800/32/1920" ] && [ -r "$fb" ] || { echo "Unavailable or geometry mismatch"; exit 1; }
  if command -v awk >/dev/null && echo X | od -An -v -tu1 2>/dev/null | awk 'NR==1{ok=($1==88)} END{exit !ok}'; then
   mode=mean
  elif command -v awk >/dev/null && echo X | hexdump -v -e '4/1 "%u " "\n"' 2>/dev/null | awk 'NR==1{ok=($1==88)} END{exit !ok}'; then
   mode=hex
  elif command -v cksum >/dev/null; then
   mode=cksum
  else
   echo "No supported summary tools"; exit 1
  fi
  echo "Mode $mode. Means by byte position in central 256 x 8 patch, or checksum of full 8 rows"
  dumpbytes(){
   case "$mode" in
    mean) od -An -v -tu1 ;;
    hex) hexdump -v -e '4/1 "%u " "\n"' ;;
   esac
  }
  summary(){
   if [ "$mode" = cksum ]; then
    cksum | (read sum len && [ "$len" = 15360 ] && echo "sum=$sum")
   else
    dumpbytes | awk '{
      for(i=1;i<=NF;i++){
       x=int(n/4)%480
       if(x>=112 && x<368) s[n%4]+=$i
       n++
      }
    } END{
      if(n!=15360) exit 1
      printf "means %.1f %.1f %.1f %.1f\n",s[0]/2048,s[1]/2048,s[2]/2048,s[3]/2048
    }'
   fi
  }
  i=0
  while [ "$i" -lt 24 ]; do
   read up rest < /proc/uptime
   result=$(dd if="$fb" bs=1920 skip=396 count=8 2>/dev/null | summary) || { echo "Incomplete read or unsupported summary"; exit 1; }
   echo "$i uptime=$up $result"
   i=$((i+1))
   sleep 1 || exit 1
  done
  echo END
 ) > "$d/P2RUN.TXT" 2>&1 && mv "$d/P2RUN.TXT" "$d/P2LOG.TXT"
) </dev/null 2>/dev/null &
:
