import struct as s,subprocess as sp,tempfile,pathlib as pl,sys,time
qemu=str(pl.Path(sys.argv[1]).resolve())
binary=str(pl.Path('../dist/mockdaily').resolve())
def run(case,width=720):
 with tempfile.TemporaryDirectory() as d:
  root=pl.Path(d)/'DCIM/100PHOTO'
  root.mkdir(parents=True)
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
  if case=='disconnect':
   p.stdin.close();return finish(4)
  if case=='partial':
   send(bytes([1,0]));return finish(4)
  if case=='stall':return finish(4)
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
  wait(lambda:seen=={9})
  size=332*348*4
  def tap(i,x=260,name=None,closed=False):
   k=9 if i<0 else 10
   y=10 if i<0 else 347-(i*58+29)
   count=len(frames)
   send(s.pack('<BB10xI8xHH4x',4,1,0x400002+k,y,x if i>=0 else 10))
   if closed:return
   wait(lambda:len(frames)>count and len(frames[-1])==size)
   if name and len(sys.argv)>2:
    from PIL import Image
    im=Image.frombytes('RGBA',(348,332),bytes(frames[-1]),'raw','BGRA').transpose(Image.Transpose.ROTATE_90)
    im.save(sys.argv[2]+name+'.png')
  tap(-1,name='Home')
  assert 212 in frames[-1][3::4] and 255 in frames[-1][3::4]
  tap(0,25,closed=True);wait(lambda:seen=={9})
  tap(-1);tap(1,name='Frame');tap(1);tap(2);tap(3);tap(4)
  assert seen==set(range(8))|{10}
  assert dims[0]==(465,0,2,800)
  tap(4);tap(1);tap(1);tap(1);tap(1)
  assert dims[0]==(37,284,406,2) and dims[1]==(37,514,406,2)
  tap(0);tap(2,name='Presets');tap(3);tap(0);tap(1);tap(5)
  assert seen=={10}
  tap(0);tap(2);tap(1,closed=True);wait(lambda:9 in seen)
  assert seen==set(range(8))|{9}
  tap(-1);tap(3,name='Focus');initial=frames[-1]
  for i in (1,2,3):
   tap(i);assert frames[-1]!=initial
   tap(i,40);assert frames[-1]==initial
  tap(4);assert frames[-1]==initial
  tap(0);tap(4,name='Tools');tap(2)
  assert set(frames[-1][3::4])=={255}
  tap(1,closed=True);wait(lambda:8 in seen and 9 in seen)
  tap(-1);tap(4);tap(1,closed=True);wait(lambda:8 not in seen and 9 in seen)
  tap(-1);tap(5,name='Camera');tap(5,closed=True)
  wait(lambda:not seen);wait(lambda:9 in seen)
  tap(-1);wait(lambda:9 in seen)
  tap(-1);tap(4);tap(5,closed=True)
  assert p.wait(timeout=3)==0
  thread.join(1)
  assert not errors and 'exitTapped=1' in p.stderr.read().decode()
  assert not list(pl.Path(d).rglob('*.TXT'))
  print('HUD pass')
for case in ('disconnect','partial','stall','absent','old','error','hud'):run(case)
