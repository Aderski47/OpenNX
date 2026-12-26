import subprocess as sp, tempfile,sys
from pathlib import Path
def check(expected,prefs=b''):
 result=sp.check_output([sys.argv[1],'../dist/verify9',str(root)],input=prefs,timeout=6).decode().strip()
 print(result)
 assert expected in result
with tempfile.TemporaryDirectory() as tmp:
 root=Path(tmp)
 folder=root/'100PHOTO'
 folder.mkdir()
 check('No MP4')
 path=folder/'SAM_0005.MP4'
 path.write_bytes(b'broken')
 check('Unreadable')
 for fps,height in [('25',1080),('24',810),('24000/1001',810),('30000/1001',1080)]:
  sp.run(['ffmpeg','-loglevel','error','-y','-f','lavfi','-i',f'color=s=1920x{height}:r={fps}:d=1','-f','lavfi','-i','anullsrc=d=1','-map','1:a','-map','0:v','-c:v','libx264','-threads','2','-preset','ultrafast','-c:a','aac',str(path)],check=True)
  from fractions import Fraction
  check(f'{float(Fraction(fps)):.3f} fps | 1920 x {height} | M | 1/50 | 800 | Daylight',b'[00000010] 5B 00 00 00\n[00000064] 04 00 00 00\n[00000074] 01 00 00 00\n[00000220] 00 00 00 00\n[00000040] 03 00 00 00\n[00000484] 03 00 00 00\n')

 for m,n,ss,out in [(3,3,96,"M | ~1/60"),(3,3,101,"M | ~1/80"),(3,3,91,'M | 1/50'),(3,3,107,'M | 1/100'),(0,0,107,'P | --'),(3,0,91,'? | --'),(3,3,99,'M | --'),(0,3,107,'? | --')]:
  check('| '+out+' |',f'[00000010] {ss:02X} 00 00 00\n[00000040] {m:02X} 00 00 00\n[00000480] 00 00 00 00 {n:02X} 00 00 00\n'.encode())
