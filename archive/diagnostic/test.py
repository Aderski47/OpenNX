import subprocess as sp, struct as s
def test(w,h,d,bpp,expected):
 b=bytearray(80)
 s.pack_into('<II',b,4,0x400000,0xfffff)
 s.pack_into('<HBB',b,18,65535,1,1)
 b[32:35]=bytes([d,bpp,32])
 s.pack_into('<HH',b,60,w,h)
 b[78]=d
 data=s.pack('<BBHHH',1,0,11,0,20)+b+bytes([1])+bytes(7)+bytes([1])+bytes(23)
 r=sp.run(['sh','-c','"$1" "$2" 3>/dev/null','sh',qemu,app],input=data,capture_output=True,timeout=6)
 assert r.returncode==0 and ('conditions '+expected).encode() in r.stdout and b'advertised=1' in r.stdout,r
 print(w,h,d,expected)
import sys
qemu,app=sys.argv[1:]
test(480,800,24,32,'MATCH')
test(480,800,16,16,'MATCH')
test(800,480,24,32,'MISMATCH')
test(480,800,32,32,'MISMATCH')
