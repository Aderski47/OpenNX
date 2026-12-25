"""Desktop processing with NX Film Studio. Raw RGB24 input and output."""
import ctypes as ct
import sys,re
from pathlib import Path
import numpy as np
lib=ct.CDLL(str(Path(sys.argv[1]).resolve()))
lib.stock_name.restype=ct.c_char_p
lib.develop.argtypes=[ct.c_void_p]+[ct.c_int]*4
def process(x,stock,halation=0):
    h,w=x.shape[:2]
    if x.dtype!=np.uint8 or not x.flags.c_contiguous or x.shape!=(h,w,3) or not x.flags.writeable:
        raise ValueError("Expected writable packed RGB24")
    if lib.develop(x.ctypes.data,w,h,stock,halation)!=1:raise ValueError("Unsupported frame")
def cubes(dest):
    dest.mkdir(parents=True,exist_ok=True)
    # Red varies fastest in .cube files.
    ramp=np.rint(np.linspace(0,255,33)).astype(np.uint8)
    grid=np.stack(np.meshgrid(ramp,ramp,ramp,indexing='ij'),-1).reshape(-1,3)[:,::-1]
    for n in range(1,17):
        data=np.zeros((192,192,3),np.uint8)
        data.reshape(-1,3)[:len(grid)]=grid
        process(data,n)
        name=lib.stock_name(n).decode()
        file=dest/('NX_%02d_'%n+re.sub('[^A-Za-z0-9]+','_',name)+'.cube')
        with file.open('w',encoding='ascii') as fp:
            fp.write(f'TITLE "NX {name}"\nLUT_3D_SIZE 33\n')
            np.savetxt(fp,data.reshape(-1,3)[:len(grid)]/255.,fmt='%.7f')
def stream(w,h,stock):
    if not (8<=w<=3840 and 8<=h<=2160):raise ValueError('Frame dimensions')
    while True:
        buf=sys.stdin.buffer.read(w*h*3)
        if not buf:break
        if len(buf)!=w*h*3:raise ValueError('Incomplete frame')
        frame=np.frombuffer(buf,np.uint8).reshape(h,w,3)
        full=np.pad(frame,((0,-h%8),(0,-w%8),(0,0)),mode='edge')
        process(full,stock,1)
        sys.stdout.buffer.write(full[:h,:w].tobytes())
if sys.argv[2]=='cubes':cubes(Path(sys.argv[3]))
elif sys.argv[2]=='rgb':stream(*map(int,sys.argv[3:6]))
else:raise SystemExit('Provide library path and cubes DIRECTORY or rgb WIDTH HEIGHT STOCK')
