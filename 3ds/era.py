# The light of a shooter from the PlayStation 2's years, applied to the art on its way into the game.
# Measured against captures of those games: about half the colour ours had, one tint to a level, and nothing vivid but fire.
# era.py <in.png|in.map> <out>
import sys,os,struct
import numpy as np
a,b=sys.argv[1:3]; n=os.path.basename(a); W=np.array([.30,.59,.11])
def mute(c,keep,dark=1.0): L=(c@W)[...,None]; return (L+(c-L)*keep)*dark
if a.endswith('.png'):
    from PIL import Image
    k={'atlas':(.50,.94),'cut':(.46,.86),'treeline':(.40,.84),'ground0':(.6,1),'ground1':(.6,1),'city':(.45,.92),'town0':(.45,.92),'town1':(.45,.92),'plane':(.5,.92),'people':(.60,.90),'friends':(.60,.90),'friendsv':(.60,.90)}
    s=n[:-4]; g=k.get(s)
    if s.startswith('g_'): g=(.70,.95)
    if 'macro' in s or 'near' in s: g=(.46,.88)
    if 'sky' in s: g=(.34,.90)
    if not g: open(b,'wb').write(open(a,'rb').read()); sys.exit()
    i=Image.open(a); al=i.getchannel('A') if i.mode=='RGBA' else None; c=np.asarray(i.convert('RGB')).astype(float)/255; c=mute(c,*g)
    o=Image.fromarray((np.clip(c,0,1)*255+.5).astype(np.uint8)); 
    if al is not None: o.putalpha(al)
    o.save(b,format='PNG',compress_level=1)
else:
    d=bytearray(open(a,'rb').read()); H=struct.unpack_from('<IfIIIIIIIIIIIII',d,0); nv,ni,nch,nter,nteri,nterc=H[2:8]
    f=lambda o,k:np.array(struct.unpack_from('<%df'%k,d,o)); sun=60; sc,am,fg=72,84,96
    for o,keep,dk in((sc,.50,1.0),(am,.45,.92),(fg,.38,.86)): struct.pack_into('<3f',d,o,*mute(f(o,3),keep,dk))
    nfar,nfari,ngr,ngri=struct.unpack_from('<4I',d,112+32)
    def colours(o,cnt,keep):
        v=np.frombuffer(d,np.uint8,cnt*16,o).reshape(cnt,16).copy(); c=v[:,12:15].astype(float); L=(c@W)[:,None]; v[:,12:15]=np.clip(L+(c-L)*keep,0,255); d[o:o+cnt*16]=v.tobytes()
    e=lambda k:((k+1)&~1)*2
    o=112+48; colours(o,nv,.52); o+=nv*16+e(ni)+nch*48+nter*16+e(nteri)+nterc*48; colours(o,nfar,.42); o+=nfar*16+e(nfari); colours(o,ngr,.52)
    open(b,'wb').write(d)
