"""Export rendered controls for a portable review page without shipping the upstream library."""
import ctypes as ct,io,base64,json,sys
from pathlib import Path
from PIL import Image
app=ct.CDLL(sys.argv[1])
pixels=(ct.c_ubyte*(800*480*4))()
def tap(x,y):
    app.sim_touch(4,x,y)
    app.sim_touch(5,x,y)
def pic(rect=None):
    app.sim_render_rgba(pixels)
    im=Image.frombytes("RGBA",(800,480),bytes(pixels))
    if rect:im=im.crop(rect)
    data=io.BytesIO()
    im.save(data,format='PNG')
    return 'data:image/png;base64,'+base64.b64encode(data.getvalue()).decode()
def mode(n):
    app.sim_init()
    tap(60+n*126,100)
    return pic()
assets={'modes':[mode(i) for i in range(6)]}
app.sim_init()
for k,(x,y,count) in enumerate([(24,148,4),(277,148,7),(530,148,8),(24,230,5),(277,230,2),(530,230,4)]):
    assets[k]=[]
    for i in range(count):
        assets[k].append(pic((x,y,x+246,y+74)))
        tap(x+40,y+20)
app.sim_init()
tap(320,410)
# Export color approximations sampled from the branch on synthetic RGB patches.
app.cinema_name.restype=ct.c_char_p
assets['stocks']=['Original']
assets['tables']=['']
for stock in range(1,17):
    assets['stocks'].append(app.cinema_name(stock).decode())
    data=bytearray(360*240*3)
    for i in range(13**3):
        color=bytes(round(v*255/12) for v in (i//169,(i//13)%13,i%13))
        for y in range(6):
            p=3*((i//60*6+y)*360+i%60*6)
            data[p:p+18]=color*6
    rgb=ct.create_string_buffer(bytes(data))
    assert app.cinema_develop(stock,rgb,len(data))
    data=rgb.raw
    table=bytearray()
    for i in range(13**3):
        p=3*(i//60*6*360+i%60*6)
        for c in range(3):
            table.append(round(sum(data[p+c+3*(y*360+x)] for y in range(1,5) for x in range(1,5))/16))
    assets['tables'].append(base64.b64encode(table).decode())
app.sim_key(1)
app.sim_key(1)
assets['pill']=pic((316,6,484,50))
app.sim_init()
tap(600,420)
assets['blend']=[]
for i in range(3):
    assets['blend'].append(pic())
    tap(400,420)
Path(sys.argv[2]).write_text(Path('preview.html').read_text().replace('/*ASSETS*/null',json.dumps(assets)),encoding='utf8')
