import struct as s,subprocess as sp,tempfile,pathlib as pl,sys,time
qemu=str(pl.Path(sys.argv[1]).resolve())
binary=str(pl.Path('../dist/mockquick').resolve())
def run(case,width=720):
 with tempfile.TemporaryDirectory() as d:
  root=pl.Path(d)/'DCIM/100PHOTO'
  root.mkdir(parents=True)
  if len(sys.argv)>3:
   import shutil
   shutil.copyfile(sys.argv[3],root/'ORIGINAL.MP4')
  p=sp.Popen([qemu,binary,str(width)],cwd=d,stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE)
  def read(n):
   b=p.stdout.read(n)
   assert len(b)==n,b
   return b
  def req(op):
   a=read(4)
   assert a[0]==op,a
   return a+read(s.unpack_from('<H',a,2)[0]*4-4)
  def send(b):
   p.stdin.write(b);p.stdin.flush()
  def finish(code):
   assert p.wait(timeout=6)==code
   assert not p.stdout.read()
   log=p.stderr.read().decode()
   print(case,log)
   return log
  assert read(12)==s.pack('<6H',108,11,0,0,0,0)
  b=bytearray(80)
  s.pack_into('<II',b,4,0x400000,0xfffff)
  s.pack_into('<HBB',b,18,65535,1,1)
  b[32:35]=bytes([24,32,32]);b[40]=42
  s.pack_into('<HH',b,60,480,800);b[78]=24
  send(s.pack('<BBHHH',1,0,11,0,20)+b)
  req(55)
  assert req(98)[8:13]==b'SHAPE'
  send(bytes([1])+bytes(7)+bytes([case!='absent',129])+bytes(22))
  if case=='absent':return finish(7)
  assert req(129)[1]==0
  send(bytes([1])+bytes(7)+s.pack('<HH',1,case!='old')+bytes(20))
  if case=='old':return finish(7)
  for i in range(11):
   a=req(1)
   assert s.unpack_from('<I',a,4)[0]==0x400002+i
   if i<9:assert req(129)==s.pack('<4I',129+256+4*65536,512,0x400002+i,0)
  req(43)
  if case=='error':
   send(bytes([0,2])+bytes(30));return finish(8)
  def prefs(name,ss=91,iso=4,wb=2,mode=3,step=0,format_id=1):
   data={16:ss,100:iso,108:10,116:wb,544:step,64:mode,1156:mode,1168:format_id}
   (pl.Path(d)/name).write_text(''.join(f'[{k:08x}] '+s.pack('<I',v).hex(' ')+'\n' for k,v in data.items()))
  prefs('prefs')
  send(bytes([1])+bytes(31))
  assert req(101)[4:6]==bytes([225,1])
  send(s.pack('<BBHI24xI',1,1,0,1,0x1008ff1b))
  grab=req(33)
  assert grab[10:13]==bytes([225,1,1]) and grab[8:10]==bytes(2)
  req(43)
  if case=='busy':send(bytes([0,10])+bytes(30))
  send(bytes([1])+bytes(31))
  import threading
  seen=set();dims={};frames=[];errors=[]
  def consume():
   try:
    while True:
     h=p.stdout.read(4)
     if not h:return
     v=h+read(4*s.unpack_from('<H',h,2)[0]-4)
     k=s.unpack_from('<I',v,4)[0]-0x400002
     if h[0]==8:seen.add(k)
     elif h[0]==10:seen.discard(k)
     elif h[0]==12:dims[k]=s.unpack_from('<4I',v,12)
     elif h[0]==72:
      assert len(v)<=16384
      if k==10:
       if s.unpack_from('<H',v,18)[0]==0:frames.append(bytearray())
       frames[-1].extend(v[24:])
     else:raise ValueError(h)
   except Exception as e:errors.append(e)
  thread=threading.Thread(target=consume,daemon=True);thread.start()
  def wait(fn):
   for _ in range(250):
    if fn():return
    time.sleep(.01)
   raise AssertionError((seen,dims,errors))
  def tap(x,y):
   send(s.pack('<BB10xI8xHH4x',4,1,0x40000c,479-y,x))
  def foot(j):tap(110+j*188,425)
  def key(stamp):
   send(s.pack('<BB2xI24x',2,225,stamp))
  def loaded():return frames and len(frames[-1])==800*480*4
  from PIL import Image
  def preview(n):
   if len(sys.argv)>2:
    wait(loaded)
    Image.frombytes('RGB',(480,800),bytes(frames[-1]),'raw','BGRX').transpose(Image.Transpose.ROTATE_90).save(sys.argv[2]+n+'.png')
  wait(lambda:seen=={10} and len(frames)>=2 and loaded())
  if case=='busy':
   foot(3);thread.join(3);assert 'touch fallback' in finish(0);return
  preview('Home')
  key(500);wait(lambda:seen=={9})
  key(610);key(1200);wait(lambda:10 in seen)
  for j in range(1,6):
   tap(70+125*j,140);foot(3)
  for j,(ss,iso,wb) in enumerate([(107,4,2),(107,2,2),(107,2,1)]):
   prefs('after',ss,iso,wb)
   tap(90+j*188,245);tap(285 if j==0 else 95,190);foot(3)
   wait(lambda:not (pl.Path(d)/'after').exists())
  tap(90,245);tap(90,190)
  prefs('prefs',mode=0);foot(3)
  prefs('after',format_id=3)
  tap(60,137);tap(260,145);foot(3)
  wait(lambda:not (pl.Path(d)/'after').exists())
  time.sleep(.07);preview('Video');foot(3);foot(1)
  Image.new('RGB',(640,480),(255,0,0)).save(root/'A.JPG')
  Image.new('RGB',(640,480),(0,0,255)).save(root/'B.JPG')
  foot(1);foot(2)
  time.sleep(.1);preview('Double')
  for j in range(3):
   if j:tap(530,190)
   foot(3)
   f=pl.Path(d)/('DUO%03d.JPG'%(j+1))
   wait(lambda:f.exists() and f.stat().st_size>0)
   with Image.open(f) as im:
    assert im.size==(160,120)
    expected=[(127,0,127),(254,0,254),(0,0,0)][j]
    assert max(abs(a-b) for a,b in zip(im.getpixel((0,0)),expected))<=4
  foot(1);tap(630,240)
  for x in [90]*4+[280,470,650]:tap(x,180)
  foot(2);foot(0)
  wait(lambda:seen==set(range(8))|{9})
  assert (pl.Path(d)/'HUD.TXT').read_text()=='31111\n'
  key(2300);wait(lambda:10 in seen)
  clip=root/'SAM_0036.MP4';clip.write_bytes(b'a'*512)
  wait(lambda:8 in seen)
  key(3200);time.sleep(.025);assert 10 not in seen
  wait(lambda:9 in seen)
  key(4400);wait(lambda:10 in seen);foot(3)
  thread.join(3);log=finish(0)
  if len(sys.argv)>3:assert "MP4 frames=" in log
  assert log.count('Mock mode')==5 and 'Mock preset 3' in log
  assert all(x in log for x in ['Mock 16 107','Mock 100 2','Mock 116 1','readback=0'])
  assert not errors and 'exitTapped=1' in log
for case in ('absent','old','error','busy','hud'):run(case)
