import struct as s,subprocess as sp,tempfile,pathlib as pl,sys,time
qemu=str(pl.Path(sys.argv[1]).resolve())
binary=str(pl.Path('../dist/mockhome').resolve())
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
  def prefs(name,ss=91,iso=4,wb=2,mode=3,step=0):
   data={16:ss,100:iso,108:10,116:wb,544:step,64:mode,1156:mode}
   (pl.Path(d)/name).write_text(''.join(f'[{k:08x}] '+s.pack('<I',v).hex(' ')+'\n' for k,v in data.items()))
  prefs('prefs')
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
  def tap(i):
   k=9 if i<0 else 10
   x,y=(10,10) if k==9 else (119+187*(i%4),479-(168,299,428)[i//4])
   send(s.pack('<BB10xI8xHH4x',4,1,0x400002+k,y,x))
  wait(lambda:seen=={10} and len(frames)>=2 and len(frames[1])==800*480*4)
  if len(sys.argv)>2:
   from PIL import Image
   Image.frombytes('RGB',(480,800),bytes(frames[1]),'raw','BGRX').transpose(Image.Transpose.ROTATE_90).save(sys.argv[2])
  tap(0);tap(10);wait(lambda:not seen);wait(lambda:9 in seen);tap(-1)
  wait(lambda:len(frames)>=3 and len(frames[-1])==800*480*4)
  (pl.Path(d)/'CONTROL.TXT').touch()
  tap(3);tap(0);tap(10);tap(8)
  prefs('after',107)
  tap(0);tap(10);tap(11)
  wait(lambda:not (pl.Path(d)/'after').exists())
  prefs('after',107,2)
  tap(1);tap(10);tap(11)
  wait(lambda:not (pl.Path(d)/'after').exists())
  prefs('after',107,2,1)
  tap(2);tap(10);tap(11)
  wait(lambda:not (pl.Path(d)/'after').exists())
  # Invalidate the pending change by switching out of M.
  tap(0);tap(10)
  prefs('prefs',mode=0)
  tap(11)
  for i in (4,4,4,4,5,6,7,9,8):tap(i)
  wait(lambda:seen==set(range(8))|{9})
  assert dims[0]==(407,0,2,800),dims
  assert (pl.Path(d)/'HUD.TXT').read_text()=='31111\n'
  clip=root/'SAM_0036.MP4'
  tap(-1);wait(lambda:10 in seen)
  clip.write_bytes(b'a'*512)
  wait(lambda:8 in seen)
  assert 9 not in seen and 10 not in seen
  tap(-1);time.sleep(.025);assert 10 not in seen
  clip.write_bytes(b'a'*4096)
  wait(lambda:8 in seen)
  wait(lambda:8 not in seen and 9 in seen)
  tap(-1);tap(10);wait(lambda:not seen)
  wait(lambda:9 in seen)
  tap(-1);tap(11)
  assert p.wait(timeout=4)==0
  thread.join(2)
  log=p.stderr.read().decode();print(log)
  assert log.count("Mock ")==3 and log.count("Saved match=1")==3 and "Saved match=0" in log
  assert all(x in log for x in ["Mock 16 107","Mock 100 2","Mock 116 1"])
  assert not errors and 'exitTapped=1' in log and 'bytes=4096' in log
  assert all(len(f)==800*480*4 for f in frames)
for case in ('absent','old','error','hud'):run(case)
