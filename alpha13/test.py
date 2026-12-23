import struct as s,subprocess as sp,tempfile,pathlib as pl,sys,time
qemu=str(pl.Path(sys.argv[1]).resolve())
binary=str(pl.Path('../dist/mockguide').resolve())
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
  assert req(98)[8:13]==b'SHAPE'
  send(bytes([1])+bytes(7)+bytes([case!='absent',129])+bytes(22))
  if case=='absent':return finish(7)
  assert req(129)[1]==0
  send(bytes([1])+bytes(7)+s.pack('<HH',1,case!='old')+bytes(20))
  if case=='old':return finish(7)
  for i,x in enumerate([85,393] if width==720 else [68,410]):
   a=req(1)
   assert s.unpack_from('<4H',a,12)==(x,(800-width)//2,2,width)
   assert req(129)==s.pack('<4I',129+256+4*65536,512,0x400002+i,0)
  req(43)
  if case=='error':
   send(bytes([0,2])+bytes(30));return finish(8)
  send(bytes([1])+bytes(31))
  for i in range(2):
   assert req(8)[4:]==s.pack('<I',0x400002+i)
   send(s.pack('<BBHII20x',19,0,0,0,0x400002+i))
  send(s.pack('<BBHIB23x',15,0,0,0x400002,2))
  if case=='unmap':
   send(bytes([18])+bytes(31));return finish(0)
  time.sleep(.2)
  clip=root/'SAM_0010.MP4'
  clip.write_bytes(b'x'*512)
  time.sleep(.4)
  clip.write_bytes(b'x'*2048)
  log=finish(0)
  assert all(t in log for t in ('visibility=2','mapped=1','bytes=512','bytes=2048','Closed events=3'))
for c in ('absent','old','error','unmap','record'):run(c)
run('wide',800)
