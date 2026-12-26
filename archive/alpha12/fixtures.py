from PIL import Image,TiffImagePlugin
from pathlib import Path
assert not Path("DCIM").exists() and not Path("mock.txt").exists(), "Use a clean test directory"
import subprocess as sp
p=Path('DCIM/100PHOTO')
p.mkdir(parents=True,exist_ok=True)
e=Image.Exif()
e[0x8769]={0x829a:TiffImagePlugin.IFDRational(1,100),0x829d:TiffImagePlugin.IFDRational(56,10),0x8827:800}
im=Image.linear_gradient('L').resize((2048,1360)).convert('RGB')
im.save(p/'DEMO_001.JPG',exif=e,quality=95)
Path('mock.txt').write_text('[00000010] 5B 00 00 00\n[00000040] 03 00 00 00\n[00000484] 03 00 00 00\n[00000064] 04 00 00 00\n[00000220] 00 00 00 00\n[00000074] 01 00 00 00\n')
sp.run(['ffmpeg','-loglevel','error','-f','lavfi','-i','color=white:s=1920x810:r=24:d=1','-c:v','libx264','-threads','2',str(p/'DEMO_002.MP4')],check=True)
