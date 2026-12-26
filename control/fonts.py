from PIL import Image,ImageDraw,ImageFont
print('static const unsigned char font[3][95][32*32+1]={')
for size,style in [(14,''),(17,'-Bold'),(23,'-Bold')]:
    f=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans'+style+'.ttf',size)
    print('{')
    for code in range(32,127):
        im=Image.new('L',(32,32))
        ImageDraw.Draw(im).text((0,0),chr(code),font=f,fill=255)
        print('{',round(f.getlength(chr(code))),',',','.join(map(str,im.tobytes())),'},')
    print('},')
print('};')
# Edge glyphs. Draw at double resolution for a consistent silhouette.
print('static const unsigned char icons[][32*32]={')
for name in ['mode','shutter','iso','sun','movie','refresh','frame','grid','center','width','eye','exit','check','back','alert']:
    im=Image.new('L',(64,64))
    d=ImageDraw.Draw(im)
    def line(*ps):d.line(ps,fill=255,width=4,joint='curve')
    def rect(*ps):d.rounded_rectangle(ps,5,outline=255,width=4)
    def circle(r):d.ellipse((32-r,32-r,32+r,32+r),outline=255,width=4)
    if name=='mode':
        circle(24);circle(11);line(32,6,32,17);line(12,17,20,23);line(52,17,44,23)
    if name=='shutter':
        circle(21);line(23,4,41,4);line(32,12,32,34,44,27);line(46,18,52,12)
    if name=='iso':
        rect(3,14,61,50)
        d.text((32,32),'ISO',anchor='mm',font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',22),fill=255)
    if name=='sun':
        circle(13)
        for i in range(4):
            line(32,4,32,12);line(47,17,52,12);im=im.transpose(Image.Transpose.ROTATE_90);d=ImageDraw.Draw(im)
    if name=='movie':rect(5,15,41,49);line(41,25,57,17,57,47,41,39)
    if name=='refresh':
        d.arc((10,10,54,54),-45,240,fill=255,width=4);line(39,17,50,17,50,6)
    if name=='frame':
        for a in [0,1]:
            line(5,27,5,12,21,12);line(43,12,59,12,59,27);im=im.transpose(Image.Transpose.FLIP_TOP_BOTTOM);d=ImageDraw.Draw(im)
    if name=='grid':
        rect(6,10,58,54)
        for i in [23,41]:line(i,11,i,53);line(7,i,57,i)
    if name=='center':circle(17);line(32,5,32,59);line(5,32,59,32)
    if name=='width':line(6,15,6,49);line(58,15,58,49);line(12,32,52,32);line(22,22,12,32,22,42);line(42,22,52,32,42,42)
    if name=='eye':line(4,32,18,18,32,14,46,18,60,32,46,46,32,50,18,46,4,32);circle(9)
    if name=='exit':line(34,10,10,10,10,54,34,54);line(23,32,56,32);line(44,19,57,32,44,45)
    if name=='check':line(8,30,25,48,55,14)
    if name=='back':line(29,12,9,32,29,52);line(10,32,56,32)
    if name=='alert':circle(24);line(32,16,32,36);line(32,41,32,47)
    print('{'+','.join(map(str,im.resize((32,32),Image.Resampling.LANCZOS).tobytes()))+'},')
print('};')
