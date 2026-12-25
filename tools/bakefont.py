# Developer tool: bakes the two OFL fonts into src/font.inc (4-bit alpha atlas). Players never need to run it.
import sys
from PIL import Image,ImageDraw,ImageFont
W,H=1024,1024
im=Image.new('L',(W,H));d=ImageDraw.Draw(im);x=y=2;rows=[];
for path,size in((sys.argv[1],44),(sys.argv[2],72)):
    f=ImageFont.truetype(path,size);asc,desc=f.getmetrics();h=asc+desc
    for c in range(32,127):
        w=int(f.getlength(chr(c))+.99)
        if x+w+6>W: x=2;y+=h+3
        d.text((x+1,y),chr(c),font=f,fill=255);rows.append((x,y,w+2,h,f.getlength(chr(c))));x+=w+6
    x=2;y+=h+3
assert y<H,y
b=im.tobytes();p=bytes(((b[i]>>4)<<4)|(b[i+1]>>4) for i in range(0,len(b),2))
with open(sys.argv[3],'w') as o:
    o.write(f'static const int FONT_W={W},FONT_H={H};static const short FONT_G[190][5]={{'+','.join('{%d,%d,%d,%d,%d}'%(a,b_,c,e,round(g*16)) for a,b_,c,e,g in rows)+'};\nstatic const unsigned char FONT_PX[]={\n')
    for i in range(0,len(p),64): o.write(','.join(str(v) for v in p[i:i+64])+',\n')
    o.write('};\n')
