import subprocess as sp,struct as s,sys
def run(mode):
 p=sp.Popen([sys.argv[1],'../dist/mockcheck9'],stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE)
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
 width,height=720,144
 a=request(1)
 wid=a[4:8]
 assert s.unpack_from('<4H',a,12)==(424-height,40,height,width)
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
    request(14)
    send(bytes([1,24])+bytes(10)+s.pack('<4H',424-height,40,height,width)+bytes(12))
    return data
 def tap(x,y,kind=4):
    send(bytes([kind,1])+bytes(10)+wid+bytes(8)+s.pack('<HH',height-1-y,x)+bytes(4))
 f=frame()
 if mode=='exit':
    if len(sys.argv)>2:
        with open(sys.argv[2],"wb") as ppm:
            ppm.write(b'P6\n720 144\n255\n')
            for y in range(height):
                for x in range(width):
                    k=(x*height+height-1-y)*4
                    ppm.write(f[k:k+3][::-1])
    send(bytes([19])+bytes(31)+bytes([15])+bytes(31))
    send(bytes([12])+bytes(3)+wid+bytes(24))
    assert frame()==f
    tap(540,105)
    changed=frame()
    assert changed==f
    tap(540,105,5)
    for _ in range(3):
        for x,w,h in [(658,80,80),(40,720,144)]:
            tap(x,30)
            width,height=w,h
            assert s.unpack('<5I',request(12)[4:])==(int.from_bytes(wid,'little'),13,424-h,h,w)
            result=frame()
            if width==720:assert result==changed
            tap(x,30,5)
    def click(x,y):
        tap(x,y);v=frame();tap(x,y,5);return v
    click(150,30);click(280,100);click(70,100) # cancel
    click(150,30);click(280,100);click(510,100) # shutter
    click(46,30);click(75,100);click(510,100) # Program
    click(46,30);click(256,100);click(510,100) # Manual
    tap(666,108)
 if mode=='error':send(bytes([0,3])+bytes(30))
 assert p.wait(timeout=68)==(5 if mode=='error' else 0)
 report=p.stderr.read().decode()
 print(report)
 if mode=='exit':
    import os
    assert report.count("Confirmed request")==(2 if os.getenv("FAIL") or os.getenv("STALE") else 3)
    if os.getenv("FAIL"): assert "Command ok=0" in report
    elif os.getenv("STALE"):assert "Command ok=1 preference match=0" in report
    else: assert report.count("Command ok=1 preference match=1")==3
 assert {'timeout':'Closed timeout','exit':'presses=20 releases=19 changes=1 reopens=3','error':'Closed error'}[mode] in report
import os
for mode in (['exit'] if os.getenv("START_SS") else ['exit','error','timeout']):run(mode)
