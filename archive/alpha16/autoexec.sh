#!/bin/sh
# OpenNX Alpha 16. Static camcorder configuration only.
(
 d=/mnt/mmc/OPENNX
 [ -f "$d/A16.TXT" ] && [ ! -e "$d/DISABLE.TXT" ] && [ ! -e "$d/A16LOG.TXT" ] && [ ! -e "$d/A16RUN.TXT" ] || exit 0
 set -C
 (
  echo "OpenNX A16 | static movie mode declarations"
  sleep 8 || exit 1
  [ ! -e "$d/DISABLE.TXT" ] || exit 1
  command -v awk >/dev/null || { echo "awk unavailable"; exit 1; }
  n=0
  for dir in /usr/etc /etc /opt/etc /usr/etc/multimedia /etc/multimedia /opt/etc/multimedia; do
   for file in "$dir"/mmfw_camcorder.ini "$dir"/mmfw_camcorder_dev_video*.ini; do
    [ -f "$file" ] && [ -r "$file" ] || continue
    if [ "$n" -ge 24 ]; then echo "File limit"; break 2; fi
    n=$((n+1))
    echo "Config $file"
    awk '
    NR>4096 {print "Line limit";exit}
    {
     sub(/[;#].*$/,"")
     sub(/^[ \t]+/,"")
     sub(/[ \t\r]+$/,"")
     if ($0 ~ /^\[[A-Za-z0-9_ -]+\]$/){section=$0;next}
     eq=index($0,"=")
     if(!eq)next
     key=substr($0,1,eq-1); sub(/[ \t]+$/,"",key)
     k=tolower(key); gsub(/[ _-]/,"",k)
     if(k !~ /^(useconfctrl|confctrlfile[01]|videosrcelement|modelname|fps|framerate|previewfps|videofps|videoframerate|previewframerate|resolution|((recommend)?(preview|capture|record|video|movie|sensor|recording)(resolution|size))|crop|cropmode|croprect|cropregion|aspectratio|scalingmode|scalemode|resizemode|videoscale|videocrop|videoratio|videoaspectratio)[0-9]*$/)next
     v=substr($0,eq+1); sub(/^[ \t]+/,"",v)
     if(++hits>128){print "Key limit";exit}
     if(section!=prev){print section;prev=section}
     print substr(key,1,80) "=" substr(v,1,1024)
    }
    END{print "Matched keys=" hits+0}
    ' "$file" || exit 1
   done
  done
  echo "Files=$n"
  echo END
 ) > "$d/A16RUN.TXT" 2>&1 && mv "$d/A16RUN.TXT" "$d/A16LOG.TXT"
) </dev/null 2>/dev/null &
:
