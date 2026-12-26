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
