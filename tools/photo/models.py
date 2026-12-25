#!/usr/bin/env python3
"""Unpacks CC0 glTF scans from Poly Haven for props.cpp: one merged raw mesh and three JPEGs per prop.
   usage: models.py <folder with md/ and gl.py> <out folder>"""
import sys,os,numpy as np
from PIL import Image,ImageFile
ImageFile.MAXBLOCK=1<<22
D,O=sys.argv[1:3];sys.path.insert(0,D);os.chdir(D);os.makedirs(O,exist_ok=True)
import gl
# name: asset, node filter, tris at three distances, final height or longest side (0 keep), mean colour target or None, saturation
K=[('milcrate','old_military_crate',lambda n:n.endswith('_a') and 'cloth' not in n,(1500,420,60),1,(.27,.27,.165),.8),
('milopen','old_military_crate',lambda n:n.endswith('_b'),(1900,500,90),1,(.27,.27,.165),.8),
('chest','wooden_crate_01',None,(1500,420,70),1,(.30,.24,.165),.7),
('ammobox','ammo_box',None,(1300,300,40),1,None,1),
('drum','barrel_03',None,(1200,380,110),1,(.40,.40,.38),.08),
('jerrycan','metal_jerrycan_green',None,(1700,420,70),1,(.17,.185,.12),1),
('case1','vintage_suitcase',lambda n:'_01_' in n,(1300,320,40),1,None,1),
('case2','vintage_suitcase',lambda n:'_02_' in n,(1300,320,40),1,(.24,.16,.10),1),
('radio','vintage_radio_transceiver',lambda n:n in('vintage_radio_transceiver','vintage_radio_transceiver_dial'),(3000,700,90),1.35,None,1),
('tyre','old_tyre',None,(1300,420,140),1,None,1),
('coveredcar','covered_car',None,(4200,1100,260),.93,(.24,.25,.19),.9),
('aircon','exterior_aircon_unit',lambda n:n.endswith('rusted'),(1300,300,60),1,None,1),
('basket','wicker_basket_01',None,(3600,800,120),1.15,None,1),
('rock1','rock_07',None,(1100,300,70),4.0,(.36,.27,.20),.8),
('rock2','rock_09',None,(1100,300,70),7.0,(.38,.29,.22),.8),
('carton','cardboard_box_01',None,(900,240,40),1,None,1),
('desk','metal_office_desk',None,(1700,420,80),.85,(.28,.29,.24),1),
('table','wooden_table_02',None,(700,260,60),1,None,1),
('bed','old_bed_frame',None,(3600,900,160),1,None,1),
('bucket','wooden_bucket_02',None,(900,260,60),1,None,1),
('trashcan','metal_trash_can',lambda n:'rust' in n,(1500,400,80),1,None,1),
('chair','painted_wooden_chair_01',None,(724,300,80),1,None,1),
('branch','dry_branches_medium_01',lambda n:n.endswith('_a'),(1100,300,60),1.5,None,1),
('medbox','medical_box',None,(1000,260,40),1,None,.9),
('stump','tree_stump_01',None,(1500,400,90),.8,None,.8),
('meterbox','utility_box_01',None,(700,200,40),1,(.36,.37,.33),.8),
('cement','cement_bag',None,(700,220,50),1,None,.6)]
with open(O+'/list.txt','w') as L:
    for k,(name,a,f,tri,sc,tone,sat) in enumerate(K):
        o,img=gl.load(a);o=[x for x in o if f is None or f(x[0])];V=[];I=[];b=0
        for n,p,N,uv,ix,m in o:V.append(np.hstack([p,N,uv]));I.append(ix+b);b+=len(p)
        V=np.vstack(V).astype(np.float32);I=np.concatenate(I).astype(np.uint32);V[:,:3]*=sc;c=(V[:,:3].min(0)+V[:,:3].max(0))/2;V[:,0]-=c[0];V[:,2]-=c[2];V[:,1]-=V[:,1].min();V[:,7]=1-V[:,7]
        if name=='tyre':V[:,1]-=V[:,1].max()/2
        open(f'{O}/{name}.raw','wb').write(np.array([len(V),len(I)],np.uint32).tobytes()+V.tobytes()+I.tobytes())
        m=o[0][5];C=np.asarray(Image.open(img(m,'baseColorTexture')).convert('RGB').resize((512,512),Image.LANCZOS),np.float32)/255;NM=np.asarray(Image.open(img(m,'normalTexture')).convert('RGB').resize((512,512),Image.LANCZOS),np.float32)/255
        r=img(m,'metallicRoughnessTexture');R=np.asarray(Image.open(r).convert('RGB').resize((512,512),Image.LANCZOS),np.float32)/255 if r else np.dstack([np.ones((512,512)),np.full((512,512),.8),np.zeros((512,512))])
        ij=(np.clip(V[:,6:8]%1,0,.999)*512).astype(int);mean=C[511-ij[:,1],ij[:,0]].mean(0)
        if tone:C=np.clip(C*(np.array(tone)/np.maximum(mean,.03)),0,1)
        g=C.mean(2,keepdims=True);C=np.clip(g+(C-g)*sat,0,1)
        s=lambda q,f,Q=90:Image.fromarray((np.clip(q,0,1)[::-1]*255+.5).astype(np.uint8)).save(f,'JPEG',quality=Q,subsampling=0)
        s(C,f'{O}/{name}_c.jpg');s(np.dstack([NM[...,0],NM[...,1],np.clip((1-R[...,1])*.75+.12*R[...,2],.03,.75)]),f'{O}/{name}_n.jpg');s(np.clip(.25+.75*R[...,0],0,1),f'{O}/{name}_v.jpg',82)
        L.write(f'{name} {tri[0]} {tri[1]} {tri[2]}\n');q=V[:,:3];print(name,np.round(q.max(0)-q.min(0),2),len(I)//3)
