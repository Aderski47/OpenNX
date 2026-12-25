import ctypes as ct
import sys
from PIL import Image
app=ct.CDLL(sys.argv[1])
app.sim_init()
pixels=(ct.c_ubyte*(800*480*4))()
def frame():
    app.sim_render_rgba(pixels)
    return Image.frombytes("RGBA",(800,480),bytes(pixels))
def tap(x,y):
    app.sim_touch(4,x,y)
    app.sim_touch(5,x,y)
home=frame()
if len(sys.argv)>2:home.save(sys.argv[2])
for x,y in [(100,175),(350,175),(600,175),(100,260),(350,260),(600,260)]:
    before=frame()
    tap(x,y)
    assert frame().tobytes()!=before.tobytes()
for i in range(6):
    tap(62+i*126,90)
    assert frame().getpixel((26+i*126,76))[:3]==(255,180,72)
app.sim_key(1)
live=frame()
app.sim_key(3)
rec=frame()
assert rec.tobytes()!=live.tobytes()
app.sim_key(1)
assert frame().tobytes()==rec.tobytes()
app.sim_key(3)
app.sim_key(1)
tap(400,415)
assert frame().tobytes()!=home.tobytes()
app.sim_key(1)
tap(620,415)
for slot,color in enumerate([(200,0,0),(0,0,200)]):
    data=bytes(color)*(360*240)
    assert app.cinema_image(slot,data,len(data))
for expected in [(100,0,100),(200,0,200),(0,0,0)]:
    assert frame().getpixel((320,190))[:3]==expected
    tap(330,410)
print('Simulator checks passed')
import hashlib
samples=set()
for stock in range(1,17):
    rgb=ct.create_string_buffer(bytes(range(256))*1013)
    assert app.cinema_develop(stock,rgb,259200)
    samples.add(hashlib.sha256(rgb.raw).digest())
assert len(samples)==16
assert not app.cinema_develop(17,rgb,259200)
print('16 distinct darkroom renders')
