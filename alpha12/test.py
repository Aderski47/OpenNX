import subprocess as sp,struct as s,sys
def run(mode):
 p=sp.Popen([sys.argv[1],'../dist/mockzebra'],stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE)
 def send(b):
    p.stdin.write(b)
    p.stdin.flush()
 def request(op):
    data=p.stdout.read(4)
    assert data[0]==op,(op,data)
    return data+p.stdout.read(s.unpack_from('<H',data,2)[0]*4-4)
 assert p.stdout.read(12)==s.pack('<6H',108,11,0,0,0,0)
 b=bytearray(80)
 s.pack_into('<II',b,4,0x400000,0xfffff)
 s.pack_into('<HBB',b,18,65535,1,1)
 b[32:35]=bytes([24,32,32])
 b[40]=42
 s.pack_into('<HH',b,60,480,800)
 b[78]=24
 send(s.pack('<BBHHH',1,0,11,0,20)+b)
 request(55)
 width,height=720,244
 a=request(1)
 wid=a[4:8]
 assert s.unpack_from('<4H',a,12)==(440-height,40,height,width)
 assert request(8)[4:8]==wid
 def frame():
    data=b''
    while len(data)<height*width*4:
        q=request(72)
        assert q[4:8]==wid and len(q)<=16384
        data+=q[24:]
    assert len(data)==height*width*4
    assert data[3::4]==bytes([255])*(height*width)
    assert bytes.fromhex("48b3ffff") in data and bytes.fromhex("161210ff") in data

    return data
 def tap(x,y,kind=4):
    send(bytes([kind,1])+bytes(10)+wid+bytes(8)+s.pack('<HH',height-1-y,x)+bytes(4))
 f=frame()
 if mode=='exit':
    def save(frame,suffix):
        if len(sys.argv)<3:return
        with open(sys.argv[2]+suffix+".ppm","wb") as ppm:
            ppm.write(b'P6\n720 244\n255\n')
            for y in range(height):
                for x in range(width):
                    k=(x*height+height-1-y)*4
                    ppm.write(frame[k:k+3][::-1])
    save(f,'home')
    def bars():
        data=frame()
        req=request(73)
        assert s.unpack_from('<4H',req,8)==(302,214,64,128)
        patch=b''.join(data[(i*244+106)*4:(i*244+170)*4] for i in range(174,302))
        send(bytes([1,24,0,0])+s.pack('<I',8192)+bytes(24)+patch)
        return data
    tap(655,90);f=bars();save(f,'bars')
    tap(120,95);bars()
    tap(120,95);g=bars();save(g,'zebra')
    tap(420,95);bars()
    tap(655,90);j=frame();save(j,'jpeg')
    if len(sys.argv)>2:
        tap(420,95);assert frame()!=j
    tap(663,22);frame()
    tap(663,22);frame()
    for x,y,w,h in [(650,150,80,80),(40,40,720,244)]:
        tap(x,y)
        width,height=w,h
        assert s.unpack('<5I',request(12)[4:])==(int.from_bytes(wid,'little'),13,440-h,h,w)
        frame()
    tap(666,205)
 if mode=='error':send(bytes([0,3])+bytes(30))
 assert p.wait(timeout=8)==(5 if mode=='error' else 0)
 report=p.stderr.read().decode()
 print(report)
 if mode=='exit':
    assert 'Closed exit tapped' in report and 'marked=6048 total=48384' in report and 'reopens=1' in report
    assert report.count('matching=8192/8192')==4
    assert 'marked=18144 total=48384' in report
 if mode=='timeout':assert 'Closed timeout' in report
for mode in ['exit','error','timeout']:run(mode)
