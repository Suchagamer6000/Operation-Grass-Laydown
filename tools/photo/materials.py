#!/usr/bin/env python3
"""Turns public-domain (CC0) scans from Poly Haven and ambientCG into assets/world.bin.
   usage: materials.py <folder with tx/ lf/ pr/> <world.bin> [preview.png]
   Every layer: colour JPEG, bumps JPEG (nx, ny, gloss), crevices JPEG, cut-out PNG for foliage."""
import sys,io,struct,numpy as np
from PIL import ImageFile;ImageFile.MAXBLOCK=1<<22
from PIL import Image
from scipy import ndimage as nd
D,OUT=sys.argv[1:3]; S=512
N="GRASS DIRT GRAVEL SOIL CONCRETE BURLAP PLANK CORRUG ODMETAL BRICK PLASTER TILE BARK HAY CAMO KHAKI SKIN GUNMETAL POLYMER LAQUER WEB LEAF PINE BLADE WHEAT NET WIRE RUBBER FLAG MAP CRATE LEATHER EYE MITCH BLACK CHECK BAMBOO RICE STENCIL OLDCONC STONE BURNWOOD BURNT ASH TARP FLOORT CROSS PAINT STUCCO ASPHALT PAVER CLOTH GLASS HEDGE SLATE SHUTTER SIGN LAWN ENAMEL HAIR".split()
rng=np.random.default_rng(7)
def tex(i,k):
    try:a=np.asarray(Image.open(f'{D}/tx/{i}_{k}.jpg').convert('RGB' if k!='Displacement' else 'L'),np.float32)/255
    except FileNotFoundError:return None
    return a
def load(i):
    c=tex(i,'Diffuse');n=tex(i,'nor_gl');r=tex(i,'arm');h=tex(i,'Displacement')
    if r is None:r=np.dstack([np.ones(c.shape[:2]),np.full(c.shape[:2],.8),np.zeros(c.shape[:2])]).astype(np.float32)
    if h is None:h=c.mean(2)
    h=(h-np.percentile(h,2))/max(.01,np.percentile(h,98)-np.percentile(h,2))
    nx,ny=n[...,0]*2-1,n[...,1]*2-1
    return np.dstack([c,nx,ny,1-r[...,1],np.clip(h,0,1),r[...,0]])      # rgb nx ny gloss height ao
def crop(a,x0,x1,y0,y1):h,w=a.shape[:2];return a[int(y0*h):int(y1*h),int(x0*w):int(x1*w)]
def rot(a):                                                             # quarter turn; the bumps turn with it
    b=np.rot90(a).copy();nx,ny=b[...,3].copy(),b[...,4].copy();b[...,3],b[...,4]=-ny,nx;return b
def size(a,s=S):
    if a.shape[:2]==(s,s):return a
    return np.dstack([np.asarray(Image.fromarray(a[...,k].astype(np.float32),'F').resize((s,s),Image.LANCZOS)) for k in range(a.shape[2])])
def blendedge(a,f=.08):                                                 # hide the seam a crop leaves
    h,w=a.shape[:2];b=a.copy()
    for ax,n in((1,w),(0,h)):
        m=int(n*f);t=np.linspace(.5,1,m);t=t[None,:,None] if ax==1 else t[:,None,None]
        first=b.take(range(m),ax);last=b.take(range(n-m,n),ax);rf=np.flip(last,ax);rl=np.flip(first,ax)
        i=[slice(None)]*3;i[ax]=slice(0,m);j=[slice(None)]*3;j[ax]=slice(n-m,n)
        b[tuple(i)]=first*t+rf*(1-t);b[tuple(j)]=last*np.flip(t,ax)+rl*np.flip(1-t,ax)
    return b
def proc(name):
    L=N.index(name);a=np.fromfile(f'{D}/pr/{L}.rgba',np.uint8).reshape(S,S,4).astype(np.float32)/255
    h=np.fromfile(f'{D}/pr/{L}.hg',np.float32).reshape(S,S,2);H=h[...,0]
    k=S/128*1.1;dx=(np.roll(H,-1,1)-np.roll(H,1,1))*k;dy=-(np.roll(H,-1,0)-np.roll(H,1,0))*k;l=np.sqrt(dx*dx+dy*dy+1)
    return np.dstack([a[...,:3],-dx/l,-dy/l,h[...,1],np.clip((H-H.min())/max(1e-3,H.max()-H.min()),0,1),np.ones((S,S),np.float32)]),a[...,3]
def tone(a,target,k=.9,con=1.,sat=1.):
    c=a[...,:3];m=c.reshape(-1,3).mean(0);t=np.array(target);c=c*(t/np.maximum(m,.02))**k;m=c.reshape(-1,3).mean(0);c=m+(c-m)*con
    g=c.mean(2,keepdims=True);a=a.copy();a[...,:3]=np.clip(g+(c-g)*sat,0,1);return a
def over(name,photo,rep,k=.8,bump=.8):                                  # photographed weave or grain laid over a painted pattern
    p,al=proc(name);f=size(load(photo),S//rep) if rep>1 else size(load(photo));f=np.tile(f,(rep,rep,1))[:S,:S];f=size(f)
    g=f[...,:3].mean(2);r=np.clip(g/g.mean(),.35,1.9)**k;p[...,:3]=np.clip(p[...,:3]*r[...,None],0,1);p[...,3]=p[...,3]*.7+f[...,3]*bump;p[...,4]=p[...,4]*.7+f[...,4]*bump;p[...,6]=p[...,6]*.5+f[...,6]*.5;p[...,5]=p[...,5]*.75+f[...,5]*.25;return p
def mottled(a,amt=.35,seed=1,f=4):                                      # large soft stains, so the tile does not read as wallpaper
    r=np.random.default_rng(seed);z=np.zeros((S,S))
    for o in range(4):
        q=r.random((f<<o,f<<o));z+=nd.zoom(np.pad(q,1,'wrap'),S/(f<<o),order=3,mode='grid-wrap')[:S,:S]/2**o if False else np.asarray(Image.fromarray(np.tile(q,(3,3)).astype(np.float32),'F').resize((3*S,3*S),Image.BICUBIC))[S:2*S,S:2*S]/2**o
    z=(z-z.mean())/z.std();a=a.copy();a[...,:3]*=(1+np.clip(z,-2,2)*amt*.5)[...,None];return a
def waves(i,n=12):                                                      # cut exactly n corrugations, crest where the model puts its crest
    a=load(i);p=nd.uniform_filter1d(a[...,6].mean(0),3,mode='wrap');f=np.abs(np.fft.rfft(p-p.mean()));f[:6]=0;c=int(f.argmax());W=a.shape[1];per=W/c
    ph=np.angle(np.fft.rfft(p-p.mean())[c]);x0=(-ph/(2*np.pi)*per)%per-per/4;x0%=per;w=per*min(n,c-1)
    rep=n/min(n,c-1);xs=((np.arange(S)+.5)/S*per*n+x0)%(per*c);xi=np.clip(xs.astype(int),0,W-1);print(i,'waves',c);b=size(a[:, :])if False else a[:,xi];return size(b)
L={}
def put(n,a,al=None):L[n]=(a,al)
P=lambda i:size(load(i))
put('GRASS',mottled(tone(P('withered_grass'),(.42,.37,.215),.95,1.25,.9),.25,3))
put('DIRT',mottled(tone(P('red_dirt_mud_01'),(.395,.262,.168),.95,1.05,.85),.30,4))
put('GRAVEL',tone(P('rocky_trail'),(.40,.345,.275),.95,1.1))
put('SOIL',tone(P('farm_soil'),(.30,.215,.14),.95,1.5))
put('CONCRETE',tone(P('dirty_concrete'),(.47,.455,.41),.95,1.15))
put('BURLAP',mottled(tone(P('hessian_230'),(.47,.405,.285),.95,1.1),.30,5))
a=load('brown_planks_03');put('PLANK',tone(size(rot(crop(a,.122,.687,0,1))),(.42,.335,.235),.95,1.15,1.1))
a=waves('worn_corrugated_iron');put('CORRUG',tone(a,(.42,.415,.375),.9,1.0,.75))
a=P('green_metal_rust');put('ODMETAL',mottled(tone(a,(.285,.285,.185),1.,1.5,.9),.25,6))
put('BRICK',tone(P('red_brick_03'),(.44,.265,.20),.9,1.1))
put('PLASTER',tone(P('damaged_plaster'),(.58,.545,.475),.95,1.05,.9))
put('TILE',tone(P('clay_roof_tiles_03'),(.42,.235,.165),.9,1.1,.85))
a=load('bark_brown_02');put('BARK',tone(P('bark_brown_02'),(.31,.27,.21),.95,1.,.45))
a=load('reed_roof_03');put('HAY',tone(blendedge(size(crop(a,0,1,.34,1))),(.50,.40,.225),.95,1.5))
for n in('CAMO','KHAKI','MITCH','BLACK','CHECK'):put(n,over(n,'rough_linen',2,1.6,.9))
put('WEB',over('WEB','caban',2,1.4,1.));put('CLOTH',over('CLOTH','rough_linen',1,1.4,1.));put('FLAG',over('FLAG','rough_linen',2,1.2,.7))
a=tone(size(load('rough_linen')),(.30,.305,.195),1.,1.6,.4);t,_=proc('TARP');a[...,:3]=np.clip(t[...,:3]*(a[...,:3]/a[...,:3].reshape(-1,3).mean(0)),0,1);a[...,3:5]=a[...,3:5]*.6+t[...,3:5]*.9;put('TARP',a)
def steel(n,photo,k,b):p=over(n,photo,1,k,b);p[...,3:5]*=.30;p[...,5]=np.clip(proc(n)[0][...,5]*(.65+.7*load_g(photo)),0,1);return p
def load_g(i):g=size(load(i))[...,5];return np.clip(g/max(.02,g.mean()),0,2)*.5
put('GUNMETAL',steel('GUNMETAL','concrete_wall_005',.55,.16));put('POLYMER',steel('POLYMER','concrete_wall_005',.45,.10));put('LAQUER',over('LAQUER','lacquered_cherry_wood',1,.8,.4))
put('RUBBER',over('RUBBER','rubber_tiles',2,.6,.5))
put('CRATE',tone(P('green_rough_planks'),(.30,.30,.19),.95,.75,.75))
put('LEATHER',tone(P('brown_leather'),(.15,.125,.10),.9,1.2))
a=load('bamboo_wall');put('BAMBOO',tone(blendedge(size(crop(a,.05,.52,.1,.57)),.04),(.47,.385,.235),.95,1.3))
put('OLDCONC',tone(P('worn_mossy_plasterwall'),(.375,.355,.29),.9,1.15,.9))
put('STONE',tone(P('old_stone_wall'),(.375,.335,.27),.95,1.15))
a,_=proc('BURNWOOD');put('BURNWOOD',a)
put('BURNT',mottled(tone(P('rusty_metal_04'),(.225,.155,.115),.95,.85,.8),.35,8))
put('ASH',tone(P('burned_ground_01'),(.27,.25,.23),.9,1.1,.8))
put('FLOORT',tone(P('floor_tiles_08'),(.42,.33,.25),.9,1.1))
put('STUCCO',tone(P('white_plaster_rough_01'),(.66,.632,.575),1.,.85,.15))
put('ASPHALT',tone(P('asphalt_02'),(.215,.212,.208),.95,1.25,.8))
put('PAVER',tone(P('concrete_pavers_02'),(.40,.375,.33),.9,1.2,.8))
put('SHUTTER',mottled(tone(P('painted_metal_shutter'),(.46,.465,.44),.9,1.2,.7),.08,9))
a=load('roof_slates_03');put('SLATE',tone(size(crop(a,0,1,.10,.96)),(.225,.228,.232),.9,1.1))
put('HEDGE',tone(P('leafy_grass'),(.115,.165,.06),1.,1.6));put('LAWN',tone(P('leafy_grass'),(.165,.225,.075),1.,1.15,.8))
a=tone(P('blue_metal_plate'),(.78,.78,.78),1.,.6,0);a[...,5]=np.clip(a[...,5]*1.1,.45,.72);put('ENAMEL',mottled(a,.05,12))
# ---- foliage: photographed leaves and grass, scattered into cards
def atlas(i):
    c=np.asarray(Image.open(f'{D}/lf/{i}_1K-JPG_Color.jpg').convert('RGB'),np.float32)/255;o=np.asarray(Image.open(f'{D}/lf/{i}_1K-JPG_Opacity.jpg').convert('L'),np.float32)/255
    lb,n=nd.label(nd.binary_dilation(o>.4,iterations=2));out=[]
    for s in nd.find_objects(lb):
        if (s[0].stop-s[0].start)*(s[1].stop-s[1].start)>900:out.append(np.dstack([c[s],o[s]]))
    return out
def stamp(cv,p,x,y,ang,ln,br,piv,flip=False):                           # x,y in 0..1, image space; piv: which end is the stalk
    im=Image.fromarray((np.clip(p,0,1)*255).astype(np.uint8),'RGBA');k=ln*S/max(im.size);w,h=max(2,int(im.width*k)),max(2,int(im.height*k));im=im.resize((w,h),Image.LANCZOS)
    if flip:im=im.transpose(Image.FLIP_LEFT_RIGHT)
    px,py=piv[0]*w,piv[1]*h;R=int(np.hypot(w,h))+2;big=Image.new('RGBA',(2*R,2*R));big.paste(im,(int(R-px),int(R-py)));big=big.rotate(ang,Image.BICUBIC);b=np.asarray(big,np.float32)/255
    X,Y=int(x*S)-R,int(y*S)-R;x0,y0,x1,y1=max(0,X),max(0,Y),min(S,X+2*R),min(S,Y+2*R)
    if x1<=x0 or y1<=y0:return
    q=b[y0-Y:y1-Y,x0-X:x1-X];a=q[...,3:4];d=cv[y0:y1,x0:x1];d[...,:3]=d[...,:3]*(1-a)+q[...,:3]*br*a;d[...,3:4]=np.maximum(d[...,3:4],a)
def card(cv,bg,gl=.16):
    a=np.zeros((S,S,8),np.float32);al=cv[...,3];m=al>.3;ix=nd.distance_transform_edt(~m,return_distances=False,return_indices=True);a[...,:3]=cv[...,:3][ix[0],ix[1]] if m.any() else bg;a[...,5]=gl;a[...,6]=.75;a[...,7]=1;return a,al
def desat(p,t,k):q=p.copy();g=q[...,:3].mean(2,keepdims=True);q[...,:3]=(g+(q[...,:3]-g)*(1-k))*np.array(t);return q
lv=[p for p in atlas('LeafSet022')+atlas('LeafSet024')];tw=atlas('LeafSet002')
cv=np.zeros((S,S,4),np.float32)
for k in range(9):
    a=rng.random()*6.28
    for t in np.linspace(0,.40,60):X,Y=int((.5+np.cos(a)*t)*S),int((.5+np.sin(a)*t)*S);cv[Y-1:Y+2,X-1:X+2]=(.20,.16,.12,1)
for k in range(170):
    d=np.sqrt(rng.random())*.41;a=rng.random()*6.28;p=lv[rng.integers(len(lv))];br=.45+.75*(k/170)*rng.uniform(.8,1.15);stamp(cv,desat(p,(1.02,.95,.84),.72),.5+np.cos(a)*d,.5+np.sin(a)*d,rng.random()*360,rng.uniform(.085,.125),br,(.5,.95))
put('LEAF',*card(cv,(.3,.33,.2)))
nd_=sorted(atlas('LeafSet019'),key=lambda p:-p.shape[1]);cv=np.zeros((S,S,4),np.float32);cv[:, S//2-3:S//2+3]=(.17,.13,.10,1);cv[:int(.05*S)]=0
for k in range(34):
    t=k/34;y=.985-t*.93;w=(1-t*.80)*.47
    for s in(-1,1):p=nd_[rng.integers(min(2,len(nd_)))];stamp(cv,desat(p,(.92,.92,.76),.55),.5,y,rng.uniform(4,40)*(1 if s>0 else -1),w*rng.uniform(.85,1.08),.45+.55*rng.random(),(0.02 if s>0 else .98,.6),s<0)
put('PINE',*card(cv,(.2,.26,.16)))
bl=[]
for i in('Foliage001','Foliage006'):bl+=[p for p in atlas(i) if p.shape[0]>p.shape[1]*7]
SDA=0
def grass(n,tint,ds,lo,hi,seedh=None,lean=16):
    cv=np.zeros((S,S,4),np.float32)
    for k in range(n):
        p=bl[rng.integers(len(bl))];h=rng.uniform(lo,hi);stamp(cv,desat(p,tint,ds),rng.uniform(.06,.94),1.01,rng.uniform(-lean,lean),h,.5+.7*rng.random(),(.5,1.))
    if seedh:
        for k in range(seedh):p=sd[rng.integers(len(sd))];stamp(cv,desat(p,(1.18,.95,.56),.2),rng.uniform(.08,.92),1.01,rng.uniform(-14,14)+SDA,rng.uniform(.80,.96),.65+.5*rng.random(),(.95,1.) if p.shape[1]>40 else (.5,1.))
    return cv
sd=[p for p in atlas('Foliage002') if max(p.shape[:2])>300]
put('BLADE',*card(grass(62,(1.42,1.16,.62),.62,.40,.97,5),(.5,.44,.26)))
put('WHEAT',*card(grass(26,(1.5,1.18,.62),.70,.45,.82,34,9),(.6,.5,.3)))
# ---- write
def jpg(a,q,sub=0):b=io.BytesIO();Image.fromarray((np.clip(a,0,1)*255+.5).astype(np.uint8)).save(b,'JPEG',quality=q,subsampling=sub,optimize=True);return b.getvalue()
def png(a):b=io.BytesIO();Image.fromarray((np.clip(a,0,1)*255+.5).astype(np.uint8)).save(b,'PNG',optimize=True);return b.getvalue()
rec=[]
for n,(a,al) in L.items():
    a=a[::-1];cav=np.clip(.46+.54*np.clip(a[...,6],0,1)**.8,0,1)*np.clip(np.nan_to_num(a[...,7],nan=1),.3,1)**.8;gl=np.clip(a[...,5],0,1)
    if n not in('GUNMETAL','POLYMER','LAQUER','LEATHER','CAMO','KHAKI','MITCH','BLACK','CHECK','WEB','CLOTH','TARP','RUBBER','FLAG','BURNWOOD','ENAMEL'):gl=np.clip(gl*.62,.03,.60)
    rec.append((N.index(n),[jpg(a[...,:3],90),jpg(np.dstack([a[...,3]*.5+.5,a[...,4]*.5+.5,gl]),90),jpg(cav,82) if al is None else b'',png(al[::-1]) if al is not None else b'']))
with open(OUT,'wb') as f:
    f.write(b'OGLW'+struct.pack('<II',1,len(rec)));
    for L_,b in rec:f.write(struct.pack('<5I',L_,*[len(x) for x in b]))
    for _,b in rec:
        for x in b:f.write(x)
print(len(rec),'layers',sum(len(x) for _,b in rec for x in b)//1024,'KB')
if len(sys.argv)>3:
    o=Image.new('RGB',(10*180,((len(L)+9)//10)*194))
    from PIL import ImageDraw
    d=ImageDraw.Draw(o)
    for k,(n,(a,al)) in enumerate(L.items()):
        c=a[...,:3] if al is None else a[...,:3]*(al[...,None]>.45)+.1*(al[...,None]<=.45);o.paste(Image.fromarray((np.clip(c,0,1)*255).astype(np.uint8)).resize((180,180)),(k%10*180,k//10*194));d.text((k%10*180,k//10*194+180),n)
    o.save(sys.argv[3])
