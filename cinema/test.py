"""Simulated X server. Run with python3 test.py qemu-arm ../dist/testpanel"""
import struct as s, subprocess as sp,sys
for depth,bits in ((24,32),(16,16)):
 p=sp.Popen(sys.argv[1:],stdin=sp.PIPE,stdout=sp.PIPE)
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
 b[32:35]=bytes([depth,bits,32])
 b[40]=42
 s.pack_into('<HH',b,60,480,800)
 b[78]=depth
 send(s.pack('<BBHHH',1,0,11,0,20)+b)
 request(55)
 previous=0
 for x,y,count in [(115,340,1),(380,340,1),(112,420,1),(388,420,1),(700,420,1),(565,275,1),(740,421,9),(733,277,1)]:
    for _ in range(previous):request(4)
    windows=[]
    for _ in range(count):
        a=request(1)
        wid=a[4:8]
        assert request(8)[4:8]==wid
        w,h=s.unpack_from('<HH',a,16)
        windows.append((wid,w,h))
    for wid,w,h in windows:
        send(bytes([12,0,0,0])+wid+bytes(24))
        total=0
        while total<h:
            data=request(72)
            assert data[4:8]==wid
            width,rows,_,offset=s.unpack_from('<4H',data,12)
            assert width==w and offset==total and len(data)==24+4*((w*bits+31)//32)*rows
            total+=rows
        assert total==h
    previous=count
    send(bytes([4,1])+bytes(10)+wid+bytes(4)+s.pack('<HH',479-y,x)+bytes(8))
 assert p.wait(timeout=3)==0
 print('PASS',depth)
