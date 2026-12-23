import subprocess as sp,struct as s,sys
def run(mode):
 p=sp.Popen([sys.argv[1],'../dist/mockgate'],stdin=sp.PIPE,stdout=sp.PIPE,stderr=sp.PIPE)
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
 width=416
 a=request(1)
 wid=a[4:8]
 assert s.unpack_from('<4H',a,12)==(208,8,80,width)
 assert request(8)[4:8]==wid
 def frame():
    data=b''
    while len(data)<80*width*4:
        q=request(72)
        assert q[4:8]==wid and len(q)<=16384
        data+=q[24:]
    assert len(data)==80*width*4
    assert data[3::4]==bytes([255])*(80*width)
    assert bytes.fromhex("48b3ffff") in data and bytes.fromhex("161210ff") in data
    request(14)
    send(bytes([1,24])+bytes(10)+s.pack('<4H',208,8,80,width)+bytes(12))
    return data
 def tap(x,kind=4):
    send(bytes([kind,1])+bytes(10)+wid+bytes(8)+s.pack('<HH',39,x)+bytes(4))
 f=frame()
 if mode=='exit':
    send(bytes([19])+bytes(31)+bytes([15])+bytes(31))
    send(bytes([12])+bytes(3)+wid+bytes(24))
    assert frame()==f
    tap(100)
    changed=frame()
    assert changed!=f
    tap(100,5)
    for _ in range(3):
        for x,width in [(260,80),(40,416)]:
            tap(x)
            assert s.unpack('<III',request(12)[4:])==(int.from_bytes(wid,'little'),8,width)
            result=frame()
            if width==416:assert result==changed
            tap(x,5)
    for _ in range(3):
        tap(100)
        if _<2:frame();tap(100,5)
 if mode=='error':send(bytes([0,3])+bytes(30))
 assert p.wait(timeout=68)==(5 if mode=='error' else 0)
 report=p.stderr.read().decode()
 print(report)
 if mode=="exit":
    assert "Candidate 490 1 3 6 1" in report and "Reversible candidates=1" in report and "Field APPPREF_CROP_SIZE" in report and "secret" not in report and "value=" not in report
 assert {'timeout':'Closed timeout','exit':'presses=10 releases=9 changes=4 reopens=3','error':'Closed error'}[mode] in report
for mode in ['exit','error','timeout']:run(mode)
