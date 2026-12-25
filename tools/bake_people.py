"""Developer tool: turns MakeHuman's CC0 human, clothes and skins into assets/people.bin.
usage: bake_people.py <makehuman/data dir (CC0 base mesh, targets, weights)> <unpacked CC0 system asset pack> <out.bin>
Players never run this. Everything it reads is CC0 1.0 (public domain dedication)."""
import sys,io,struct,json,re
import numpy as np
from PIL import Image,ImageFilter
import meshoptimizer as mo
D,SYS,OUT=sys.argv[1:4]
# ------------------------------------------------------------ obj / targets / proxies
def obj(p):
    v=[];vt=[];f=[];g=None
    for l in open(p,encoding='utf8',errors='ignore'):
        s=l.split()
        if not s: continue
        if s[0]=='v': v.append([float(x) for x in s[1:4]])
        elif s[0]=='vt': vt.append([float(x) for x in s[1:3]])
        elif s[0]=='g': g=s[1]
        elif s[0]=='f': f.append((g,[(int(a.split('/')[0])-1,int(a.split('/')[1])-1 if '/' in a and a.split('/')[1] else 0) for a in s[1:]]))
    return np.array(v),np.array(vt),f
BV,BT,BF=obj(D+'/3dobjs/base.obj')
def target(n):
    d=np.zeros_like(BV)
    for l in open(D+'/targets/'+n+'.target'):
        s=l.split()
        if len(s)==4 and s[0][0]!='#': d[int(s[0])]=[float(x) for x in s[1:]]
    return d
_c={}
def T(n):
    if n not in _c:_c[n]=target(n)
    return _c[n]
def human(race,old=0,muscle='average',weight='average',mods=()):
    m='%smuscle-%sweight'%('max' if weight=='average' else muscle,weight); p=BV.copy()
    for age,w in(('young',1-old),('old',old)):
        if w>0: p+=w*(T('macrodetails/universal-male-%s-%s'%(age,m)))
        for r,rw in race.items():
            if w*rw>0: p+=w*rw*T('macrodetails/%s-male-%s'%(r,age))
    for n,w in mods: p+=w*T(n)
    return p
JG={}
for g,f in BF:
    if g.startswith('joint'): JG.setdefault(g,set()).update(a for a,_ in f)
JG={k:sorted(v) for k,v in JG.items()}
def J(p,n): return p[JG['joint-'+n]].mean(0)
class Proxy:
    def __init__(s,path,name):
        s.v,s.vt,s.f=obj(path+'/'+name+'.obj'); s.sc={}; s.ix=[]; s.w=[]; s.o=[]; on=False; s.dele=set(); dl=False
        for l in open(path+'/'+name+'.mhclo',encoding='utf8',errors='ignore'):
            q=l.split()
            if not q or q[0][0]=='#': continue
            if q[0] in('x_scale','y_scale','z_scale'): s.sc[q[0][0]]=(int(q[1]),int(q[2]),float(q[3])); continue
            if q[0]=='verts': on=True;continue
            if q[0]=='delete_verts': dl=True;on=False;continue
            if dl:
                i=0
                while i<len(q):
                    if i+2<len(q) and q[i+1]=='-': s.dele.update(range(int(q[i]),int(q[i+2])+1)); i+=3
                    else: s.dele.add(int(q[i])); i+=1
            elif on:
                if len(q)>=9: s.ix.append([int(x) for x in q[:3]]);s.w.append([float(x) for x in q[3:6]]);s.o.append([float(x) for x in q[6:9]])
                elif len(q)==1: s.ix.append([int(q[0])]*3);s.w.append([1,0,0]);s.o.append([0,0,0])
                else: on=False
        s.ix=np.array(s.ix);s.w=np.array(s.w);s.o=np.array(s.o)
    def fit(s,p):
        k=np.array([abs(p[s.sc[a][0],i]-p[s.sc[a][1],i])/s.sc[a][2] if a in s.sc else 1 for i,a in enumerate('xyz')])
        return (p[s.ix]*s.w[:,:,None]).sum(1)+s.o*k
# ------------------------------------------------------------ weights -> the game's 13 bones
W=json.load(open(D+'/rigs/default_weights.mhw'))['weights']
B=dict(P=0,C=1,H=2,UAL=3,UAR=4,FAL=5,FAR=6,THL=7,THR=8,SHL=9,SHR=10,FTL=11,FTR=12)
def bone(n):
    s='L' if n.endswith('.L') else 'R'; b=n.lower()
    if re.match(r'(finger|metacarpal|wrist|lowerarm)',b): return B['FA'+s]
    if b.startswith('upperarm'): return B['UA'+s]
    if re.match(r'(clavicle|shoulder|breast|spine0[123])',b): return B['C']
    if b.startswith('spine04'): return B['C']
    if re.match(r'(spine05|pelvis|root)',b): return B['P']
    if b.startswith('upperleg'): return B['TH'+s]
    if b.startswith('lowerleg'): return B['SH'+s]
    if re.match(r'(foot|toe)',b): return B['FT'+s]
    return B['H']
WB=np.zeros((len(BV),13))
for n,l in W.items():
    b=bone(n)
    for i,w in l: WB[i,b]+=w
s=WB.sum(1);WB[s==0,1]=1;WB/=WB.sum(1)[:,None]
def fw(n):
    a=np.zeros(len(BV))
    for i,w in W.get(n,[]): a[i]=w
    return a
def rot(ax,a):
    ax=ax/np.linalg.norm(ax);K=np.array([[0,-ax[2],ax[1]],[ax[2],0,-ax[0]],[-ax[1],ax[0],0]]);return np.eye(3)+np.sin(a)*K+(1-np.cos(a))*K@K
def grip(p):
    """curl the fingers as if round a rifle; right index lies along the trigger"""
    p=p.copy();src=p.copy()
    for S,sx in(('L','l'),('R','r')):
        h=J(src,sx+'-hand'); a=J(src,sx+'-finger-2-1')-h; b=J(src,sx+'-finger-5-1')-h; pn=np.cross(a,b); pn/=np.linalg.norm(pn)
        if pn[1]>0: pn=-pn
        for f in range(1,6):
            js=[J(src,'%s-finger-%d-%d'%(sx,f,k)) for k in(1,2,3,4)]
            an=[.95,1.10,.70] if f>1 else [.25,.45,.55]
            if f==2: an=[.62,.80,.45] if S=='R' else [.85,1.0,.62]
            M=np.eye(4)
            for k in range(3):
                d=js[k+1]-js[k]; d/=np.linalg.norm(d)
                ax=np.cross(d,pn) if f>1 else np.cross(d,(J(src,sx+'-finger-3-1')+pn*.25-js[1]))
                ax/=np.linalg.norm(ax)
                L=np.eye(4);R=rot(ax,an[k]);L[:3,:3]=R;L[:3,3]=js[k]-R@js[k]; M=M@L
                w=fw('finger%d-%d.%s'%(f,k+1,S)); q=(np.c_[src,np.ones(len(src))]@M.T)[:,:3]; p+=w[:,None]*(q-src)
    return p
# ------------------------------------------------------------ texture work
def load(p,n=1024,mode='RGB'): return np.asarray(Image.open(p).convert(mode).resize((n,n),Image.LANCZOS)).astype(np.float32)/255
def blur(a,r): return np.asarray(Image.fromarray((np.clip(a,0,1)*255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(r))).astype(np.float32)/255
rng=np.random.default_rng(3)
def noise(n,cells,oct=4):
    o=np.zeros((n,n));am=1;t=0
    for k in range(oct):
        c=cells*2**k; o+=am*np.asarray(Image.fromarray((rng.random((c,c))*255).astype(np.uint8)).resize((n,n),Image.BICUBIC)).astype(np.float32)/255;t+=am;am*=.55
    return (o/t)[:,:,None]
def islands(name):
    from PIL import ImageDraw
    P=Proxy(SYS+'/clothes/'+name,name); im=Image.new('L',(1024,1024)); d=ImageDraw.Draw(im)
    for _,q in P.f: d.polygon([(P.vt[b][0]*1024,(1-P.vt[b][1])*1024) for _,b in q],fill=255,outline=255)
    return np.asarray(im.filter(ImageFilter.MaxFilter(5))).astype(np.float32)/255
def dye(rgb,m,col,hi=.9,low=.15,plain=None):
    """keep a garment's photographed creases and seams, replace its colour; plain marks printed patterns to drop"""
    L=rgb@np.array([.3,.59,.11],np.float32); w=np.maximum(blur(m,16),1e-3); lw=np.maximum(blur(L*m,16)/w,.03); mean=(L*m).sum()/m.sum(); k=hi*(L-lw)/lw+low*np.clip((lw-mean)/mean,-.8,.8)
    if plain is not None: k=k*(1-plain)
    return np.clip(1+k,.45,1.6)[:,:,None]*np.array(col)
def cloth(name,rules,dirt=.5):
    b=SYS+'/clothes/'+name+'/'+name; c=load(b+'_diffuse.png'); n=load(b+'_normal.png'); ao=load(b+'_ao.png',mode='L')[:,:,None]; r,g,bl=c[:,:,0],c[:,:,1],c[:,:,2]; c=rules(c,r,g,bl)
    sh=(n[:,:,1:2]-.5)*.55+(n[:,:,2:3]-.95)*1.1; c=c*(.55+.45*ao)*np.clip(1+sh,.5,1.4)
    c*=.86+.28*noise(1024,10); d=np.clip((noise(1024,7,5)-.50)*4,0,1)*dirt; c=c*(1-d*.55)+np.array([.33,.235,.155])*d*.55*(.6+.8*(c@np.array([.3,.59,.11]))[:,:,None]*2)
    return np.clip(c,0,1),n
def png(a,q=82):
    f=io.BytesIO(); Image.fromarray((np.clip(a,0,1)*255+.5).astype(np.uint8)).save(f,'JPEG',quality=q,subsampling=2); return f.getvalue()
# skin atlas: only what a clothed soldier shows. name:(source box u0,v0,u1,v1 with v down)->(dest box)
REG=[('head',(.630,.165,1.0,.870),(0,0,.66,1)),('hand',(.355,.815,.785,1.0),(.665,0,1,.30)),('foot',(.0,.815,.372,1.0),(.665,.30,1,.55)),('body',(.0,.0,.76,.87),(.665,.55,1,.84)),('eye',(0,0,1,1),(.665,.845,.82,1))]
def region(uv): # one triangle's uvs, v down
    c=uv.mean(0)
    if c[0]>.632 and .168<c[1]<.866 and not(c[0]>.75 and c[1]>.855): return 0
    if .355<c[0]<.785 and c[1]>.80: return 1
    if c[0]<.372 and c[1]>.82: return 2
    return 3
def remap(uv,r):
    s,d=REG[r][1],REG[r][2]; return np.c_[d[0]+(uv[:,0]-s[0])/(s[2]-s[0])*(d[2]-d[0]),d[1]+(uv[:,1]-s[1])/(s[3]-s[1])*(d[3]-d[1])]
def brows(o,hp,name,col):
    P=Proxy(SYS+'/eyebrows/'+name,name); v=P.fit(hp); im=np.asarray(Image.open(SYS+'/eyebrows/'+name+'/'+name+'.png').convert('RGBA')).astype(np.float32)/255; H,Wd=im.shape[:2]; pts=[];al=[]
    r=np.random.default_rng(1)
    for t in tris(P.f):
        q=v[[a for a,_ in t]]; u=np.array([P.vt[b] for _,b in t]); n=max(8,int(np.linalg.norm(np.cross(q[1]-q[0],q[2]-q[0]))*60000)); w=r.dirichlet([1,1,1],min(n,4000)); uu=w@u; pts.append(w@q); al.append(im[np.clip(((1-uu[:,1])*H).astype(int),0,H-1),np.clip((uu[:,0]*Wd).astype(int),0,Wd-1),3])
    from scipy.spatial import cKDTree
    pts=np.vstack(pts);al=np.concatenate(al);T_=cKDTree(pts); lo,hi=pts.min(0)-.05,pts.max(0)+.05
    for t in tris([f for f in BF if f[0]=='body']):
        ids=[a for a,_ in t]; q=hp[ids]
        if (q.max(0)<lo).any() or (q.min(0)>hi).any(): continue
        uv=np.array([[BT[b][0],1-BT[b][1]] for _,b in t])
        if region(uv)!=0: continue
        U=remap(uv,0)*1024; x0,y0=np.floor(U.min(0)).astype(int);x1,y1=np.ceil(U.max(0)).astype(int); X,Y=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); d=(U[1,1]-U[2,1])*(U[0,0]-U[2,0])+(U[2,0]-U[1,0])*(U[0,1]-U[2,1])
        if abs(d)<1e-9: continue
        a=((U[1,1]-U[2,1])*(X+.5-U[2,0])+(U[2,0]-U[1,0])*(Y+.5-U[2,1]))/d; b=((U[2,1]-U[0,1])*(X+.5-U[2,0])+(U[0,0]-U[2,0])*(Y+.5-U[2,1]))/d; c=1-a-b; m=(a>=-.01)&(b>=-.01)&(c>=-.01)&(X<1024)&(Y<1024)
        if not m.any(): continue
        w=np.c_[a[m],b[m],c[m]]; ps=w@q; ds,ix=T_.query(ps,k=6); A=np.where(ds[:,0]<.06,al[ix].mean(1),0)*.88; o[Y[m],X[m]]=o[Y[m],X[m]]*(1-A[:,None])+np.array(col)*A[:,None]
    return o
def crop(o,hp,col):
    """short regulation haircut painted by where each texel sits on the skull"""
    e=(J(hp,'l-eye')+J(hp,'r-eye'))/2; g=noise(1024,90,3)[:,:,0]
    for t in tris([f for f in BF if f[0]=='body']):
        uv=np.array([[BT[b][0],1-BT[b][1]] for _,b in t])
        if region(uv)!=0: continue
        q=hp[[a for a,_ in t]]-e
        if (q[:,1].max()<-.6): continue
        U=remap(uv,0)*1024; x0,y0=np.floor(U.min(0)).astype(int);x1,y1=np.ceil(U.max(0)).astype(int); X,Y=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); d=(U[1,1]-U[2,1])*(U[0,0]-U[2,0])+(U[2,0]-U[1,0])*(U[0,1]-U[2,1])
        if abs(d)<1e-9: continue
        a=((U[1,1]-U[2,1])*(X+.5-U[2,0])+(U[2,0]-U[1,0])*(Y+.5-U[2,1]))/d; b=((U[2,1]-U[0,1])*(X+.5-U[2,0])+(U[0,0]-U[2,0])*(Y+.5-U[2,1]))/d; c=1-a-b; m=(a>=-.02)&(b>=-.02)&(c>=-.02)&(X<676)&(Y<1024)&(X>=0)&(Y>=0)
        if not m.any(): continue
        P=np.c_[a[m],b[m],c[m]]@q; n=(g[Y[m],X[m]]-.5)*.10; dy=P[:,1]+n; z=P[:,2]+n; ax=abs(P[:,0]); f=np.maximum.reduce([dy-.66,np.minimum(dy-.02,-z-.62),np.minimum(dy+.42,-z-1.02)]); ear=(ax>.74)&(dy<.18)&(z>-1.12); k=np.clip(f/.10+.5,0,1)*np.where(ear,0,1)*.90
        done=DONE[Y[m],X[m]]; k=np.where(done,0,k); DONE[Y[m],X[m]]=True; o[Y[m],X[m]]=o[Y[m],X[m]]*(1-k[:,None])+np.array(col)*(.65+.7*g[Y[m],X[m]])[:,None]*k[:,None]
    return o
def skin(path,eye,tone,stub):
    im=Image.open(path).convert('RGB'); N=im.size[0]; o=np.zeros((1024,1024,3),np.float32); o[:]=np.asarray(im.resize((8,8)))[1,1]/255
    for n,s,d in REG:
        x0,y0,x1,y1=[round(v*1024) for v in d]
        q=(Image.open(SYS+'/eyes/materials/%s_eye.png'%eye).convert('RGB') if n=='eye' else im.crop([round(v*N) for v in s])).resize((x1-x0,y1-y0),Image.LANCZOS); a=np.asarray(q).astype(np.float32)/255
        if n!='eye':
            a=a*np.array(tone); g=noise(1024,14,5)[y0:y1,x0:x1]; f=np.clip((g-.50)*3.2,0,1)*.10; a=a*(1-f)+np.array([.36,.27,.19])*f # field grime
        else: a=a*.80
        o[y0:y1,x0:x1]=a
    return np.clip(o,0,1),None
# ------------------------------------------------------------ assemble meshes
def tris(f): 
    for _,q in f:
        for k in range(1,len(q)-1): yield q[0],q[k],q[k+1]
class Out:
    def __init__(s): s.m={};s.p=[];s.uv=[];s.w=[];s.l=[];s.i=[]
    def add(s,key,p,uv,w,l):
        k=(key,round(float(uv[0]),5),round(float(uv[1]),5),l)
        if k not in s.m: s.m[k]=len(s.p);s.p.append(p);s.uv.append(uv);s.w.append(w);s.l.append(l)
        return s.m[k]
def world(p,foot): return np.c_[-p[:,0],p[:,1]-foot,-p[:,2]]*.1
def pack(name,o,bind,lods):
    P=np.array(o.p,np.float32);U=np.array(o.uv,np.float32);I=np.array(o.i,np.uint32).reshape(-1,3); n=np.zeros_like(P); fn=np.cross(P[I[:,1]]-P[I[:,0]],P[I[:,2]]-P[I[:,0]]); q={}
    pk=[tuple(np.round(x,5)) for x in P]; acc={}
    for t,N in zip(I,fn):
        for v in t: acc[pk[v]]=acc.get(pk[v],0)+N
    n=np.array([acc.get(k,np.array([0,1,0])) for k in pk]);n/=np.maximum(np.linalg.norm(n,axis=1),1e-12)[:,None]
    tan=np.zeros_like(P); e1=P[I[:,1]]-P[I[:,0]];e2=P[I[:,2]]-P[I[:,0]];u1=U[I[:,1]]-U[I[:,0]];u2=U[I[:,2]]-U[I[:,0]];det=u1[:,0]*u2[:,1]-u2[:,0]*u1[:,1]; det=np.where(abs(det)<1e-12,1e-12,det); t=(e1*u2[:,1:2]-e2*u1[:,1:2])/det[:,None]; hand=np.sign((np.cross(fn,t)*((e2*u1[:,0:1]-e1*u2[:,0:1])/det[:,None])).sum(1)); hv=np.zeros(len(P))
    for k in range(3): np.add.at(tan,I[:,k],t);np.add.at(hv,I[:,k],hand)
    tan-=n*(tan*n).sum(1)[:,None];tan/=np.maximum(np.linalg.norm(tan,axis=1),1e-9)[:,None]
    WW=np.array(o.w); b0=WW.argmax(1);t2=WW.copy();t2[np.arange(len(t2)),b0]=0;b1=t2.argmax(1);w1=t2[np.arange(len(t2)),b1];w0=WW[np.arange(len(t2)),b0];w1=w1/(w0+w1)
    idx=[I.reshape(-1).astype(np.uint32)]
    for r in lods:
        dst=np.zeros(I.size,np.uint32); c=mo.simplify(dst,idx[0],P,target_index_count=int(I.size*r)//3*3,target_error=.06); idx.append(dst[:c].copy())
    r=struct.pack('<16sII',name.encode(),len(P),len(idx))+np.array(bind,np.float32).tobytes()
    n8=lambda a:np.clip(np.round(a*127),-127,127).astype(np.int8)
    rec=np.zeros(len(P),dtype=[('p','<f4',3),('n','i1',4),('t','i1',4),('uv','<f4',2),('c','u1',4),('x','u1',4),('w','u1',4)]); rec['p']=P;rec['n'][:,:3]=n8(n);rec['t'][:,:3]=n8(tan);rec['t'][:,3]=np.where(hv<0,-127,127);rec['uv']=U;rec['c']=[200,200,200,255];rec['x'][:,0]=np.array(o.l);rec['x'][:,2]=b0;rec['x'][:,3]=b1;rec['w'][:,1]=np.round(w1*255);rec['w'][:,0]=255-rec['w'][:,1]
    r+=rec.tobytes()
    for i in idx: r+=struct.pack('<I',len(i))+i.tobytes()
    print(name,len(P),'verts',[len(i)//3 for i in idx],'tris height %.2f'%P[:,1].max()); return r
def binds(p,foot):
    X=lambda n:world(J(p,n)[None],foot)[0]; m=lambda a,b,t:a+(b-a)*t; hl,hr=X('l-upper-leg'),X('r-upper-leg'); hip=(hl+hr)/2; nk=X('neck'); ey=(X('l-eye')+X('r-eye'))/2; pel=np.array([0,hip[1]+.035,hip[2]]); hd=np.array([0,ey[1],nk[2]-.015])
    return [pel,m(pel,nk,.46),nk,hd,X('l-shoulder'),X('r-shoulder'),X('l-elbow'),X('r-elbow'),X('l-hand'),X('r-hand'),hl,hr,X('l-knee'),X('r-knee'),X('l-ankle'),X('r-ankle'),X('l-foot-2'),X('r-foot-2')]+[X(a+b) for a in('l','r') for b in('-finger-3-1','-finger-2-1','-finger-5-1')]
GRIM=[('expression/units/caucasian/eye-left-slit',.30),('expression/units/caucasian/eye-right-slit',.30),('expression/units/caucasian/eyebrows-left-down',.45),('expression/units/caucasian/eyebrows-right-down',.45),('expression/units/caucasian/mouth-compression',.25)]
# faction bodies: (name, race for the build, garment, shoes)
C,A,F='caucasian','asian','african'
BODY=[('us',{C:.7,F:.3},'average','male_casualsuit05','shoes04',0,3),('pavn',{A:1},'min','male_casualsuit01','shoes04',1,4),('vc',{A:1},'min','male_casualsuit03',None,2,None)]
def h(n,w): return ('head/head-'+n,w)
sym=lambda n,w:[(n.replace('@','l'),w),(n.replace('@','r'),w)]
HEAD=[ # name, body it belongs to, race, age, modifiers, skin, eye colour, tone
 ('boone',0,{C:1},.42,[h('rectangular',.5),('chin/chin-jaw-drop-incr',.4),('nose/nose-scale-vert-incr',.3)],'middleage_caucasian_male','blue',(.90,.84,.80)),
 ('kowalski',0,{C:1},0,[h('oval',.5),('nose/nose-scale-horiz-decr',.3)],'young_caucasian_male','blue',(.94,.89,.86)),
 ('reyes',0,{C:.6,A:.25,F:.15},.12,[h('square',.4),('nose/nose-scale-horiz-incr',.4)],'young_caucasian_male2','brown',(.74,.63,.55)),
 ('washington',0,{F:1},.12,[h('diamond',.3)],'young_african_male','brown',(1.15,1.12,1.10)),
 ('tran',0,{A:1},.18,[h('oval',.4)],'young_asian_male','brown',(.84,.77,.70)),
 ('minh',1,{A:1},.0,[h('diamond',.3)],'young_asian_male','brown',(.82,.74,.66)),
 ('duc',1,{A:1},.30,[h('square',.5)]+sym('cheek/@-cheek-bones-incr',.5),'middleage_asian_male','brown',(.76,.67,.58)),
 ('hai',2,{A:1},.48,[h('triangular',.4)]+sym('cheek/@-cheek-bones-incr',.6),'middleage_asian_male','brown',(.70,.61,.52)),
 ('nam',2,{A:1},.05,[h('oval',.6)],'young_asian_male','brown',(.78,.69,.60))]
NBODY=len(BODY);HP={}
wp,tx=[],[]
def bodyverts(k): b=BODY[k]; return human(b[1],0,'average',b[2])
NK=np.clip(WB[:,2]*2.2,0,1)
garm={}
for k,(name,race,wt,g,sh,lay,shl) in enumerate(BODY):
    p=grip(bodyverts(k)); foot=p[JG['joint-ground'] if 'joint-ground' in JG else [np.argmin(p[:13380,1])]][:,1].mean(); o=Out(); cover=set()
    for pn,lr in((g,lay),(sh,shl)):
        if pn is None: continue
        P=Proxy(SYS+'/clothes/'+pn,pn); cover|=P.dele; v=P.fit(p); wv=world(v,foot); w=np.maximum((WB[P.ix]*P.w[:,:,None]).sum(1),0); w/=w.sum(1)[:,None]
        for t in tris(P.f):
            if g=='male_casualsuit01' and pn==g and np.mean([wv[a][1] for a,_ in t])<.085: continue # that suit's own street shoes
            o.i+= [o.add((pn,a),wv[a],(P.vt[b][0],1-P.vt[b][1]),w[a],lr) for a,b in t]
    garm[k]=(cover,foot); wp.append(pack(name,o,binds(p,foot),(.45,.16)))
eye=Proxy(SYS+'/eyes/low-poly','low-poly')
for j,(name,bk,race,old,mods,sk,ec,tone) in enumerate(HEAD):
    b=bodyverts(bk); hp=human(race,old,'average',BODY[bk][2],mods+GRIM); HP[name]=hp; hp+= (b[JG['joint-neck']].mean(0)-hp[JG['joint-neck']].mean(0))*1.0
    p=b+(hp-b)*NK[:,None]; p=grip(p); cover,foot=garm[bk]; wv=world(p,foot); o=Out(); L=5+j
    for t in tris([f for f in BF if f[0]=='body']):
        ids=[a for a,_ in t]; c=wv[ids].mean(0); w=WB[ids].mean(0); vis=w[2]>.02 or (w[5]+w[6]>.35 and abs(c[0])>abs(binds_wr)-.045 if (binds_wr:=world(J(p,'l-hand')[None],foot)[0][0]) else False) or (bk==2 and w[9]+w[10]+w[11]+w[12]>.6 and c[1]<.22) or (w[1]>.5 and c[1]>1.26 and c[2]<.03 and abs(c[0])<.065)
        if not vis: continue
        uv=np.array([[BT[b_][0],1-BT[b_][1]] for _,b_ in t]); r=region(uv); uv=remap(uv,r); o.i+=[o.add(('b',a),wv[a],uv[q],WB[a],L) for q,(a,_) in enumerate(t)]
    ev=world(eye.fit(p),foot)
    for t in tris(eye.f):
        uv=remap(np.array([[eye.vt[b_][0],1-eye.vt[b_][1]] for _,b_ in t]),4); hw=np.zeros(13);hw[2]=1; o.i+=[o.add(('e',a),ev[a],uv[q],hw,L) for q,(a,_) in enumerate(t)]
    wp.append(pack(name,o,binds(p,foot),(.45,.14)))
# ------------------------------------------------------------ textures, in layer order
OD=(.265,.275,.165);PG=(.36,.375,.235);BK=(.085,.082,.085)
stripes=lambda c,r,g,b: np.clip(blur(((r>g*1.3)&(r>.15)).astype(np.float32),7)*5,0,1)
def r_us(c,r,g,b): return dye(c,islands('male_casualsuit05'),OD,.75,.12,stripes(c,r,g,b))
def r_pavn(c,r,g,b): return dye(c,islands('male_casualsuit01'),PG,.85,.10)
def r_vc(c,r,g,b): return dye(c,islands('male_casualsuit03'),BK,.6,.10,stripes(c,r,g,b))
def boots(upper,shaft):
    b=SYS+'/clothes/shoes04/shoes04'; c=load(b+'_diffuse.png'); n=load(b+'_normal.png'); y,x=np.mgrid[0:1024,0:1024]; so=(y<205); L=(c@np.array([.3,.59,.11]))[:,:,None]; base=L/ max(L[~so].mean(),.02); o=np.where(so[:,:,None],np.array(shaft)*(.8+.35*noise(1024,40,3)),np.array(upper)*np.clip(.55+.45*base,.4,2.2)); d=np.clip((noise(1024,8,5)-.45)*3,0,1); o=o*(1-d*.6)+np.array([.36,.25,.165])*d*.6; n[so]=(.5,.5,1); return np.clip(o,0,1),n
for a in(cloth('male_casualsuit05',r_us),cloth('male_casualsuit01',r_pavn),cloth('male_casualsuit03',r_vc,.4),boots((.105,.092,.080),(.235,.245,.150)),boots((.29,.30,.19),(.28,.29,.18))): tx.append(a)
import glob
for name,bk,race,old,mods,sk,ec,tone in HEAD: q=skin(glob.glob(SYS+'/skins/'+sk+'/*.png')[0],ec,tone,0); DONE=np.zeros((1024,1024),bool); HC={'boone':(.26,.20,.15),'kowalski':(.36,.27,.17)}.get(name,(.065,.055,.05)); tx.append((np.clip(brows(crop(q[0].copy(),HP[name],HC),HP[name],'eyebrow012',(.20,.145,.10) if name in('boone','kowalski') else (.075,.06,.055)),0,1),None))
with open(OUT,'wb') as f:
    f.write(struct.pack('<4sIII',b'PPL1',len(tx),len(wp),NBODY))
    for c,n in tx:
        for a,q in((c,82),(n,76)):
            if n is None and a is None: f.write(struct.pack('<I',0)); continue
            d=png(a,q); f.write(struct.pack('<I',len(d))+d)
    for m in wp: f.write(m)
    print('bytes',f.tell(),'textures',len(tx))
Image.fromarray((np.hstack([a[0][::2,::2] for a in tx[:6]])*255).astype(np.uint8)).save(OUT+'.preview.png')
