import json,sys,os,struct,numpy as np,glob
CT={5120:np.int8,5121:np.uint8,5122:np.int16,5123:np.uint16,5125:np.uint32,5126:np.float32};NC={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4,'MAT4':16}
def load(i):
    g=json.load(open(f'md/{i}/{i}.gltf'));B=[open(f'md/{i}/'+b['uri'],'rb').read() for b in g['buffers']]
    def acc(k):
        a=g['accessors'][k];v=g['bufferViews'][a['bufferView']];t=CT[a['componentType']];n=NC[a['type']];o=v.get('byteOffset',0)+a.get('byteOffset',0);st=v.get('byteStride',0) or n*np.dtype(t).itemsize
        r=np.lib.stride_tricks.as_strided(np.frombuffer(B[v['buffer']],np.uint8)[o:],(a['count'],n*np.dtype(t).itemsize),(st,1)).copy().view(t).reshape(a['count'],n)
        return r
    out=[]
    def mat(n):
        if 'matrix' in n:return np.array(n['matrix']).reshape(4,4).T
        M=np.eye(4)
        if 'rotation' in n:
            x,y,z,w=n['rotation'];M[:3,:3]=[[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]]
        if 'scale' in n:M[:3,:3]=M[:3,:3]*np.array(n['scale'])
        if 'translation' in n:M[:3,3]=n['translation']
        return M
    def walk(k,P):
        n=g['nodes'][k];M=P@mat(n)
        if 'mesh' in n:
            for p in g['meshes'][n['mesh']]['primitives']:
                a=p['attributes'];pos=acc(a['POSITION'])@M[:3,:3].T+M[:3,3];N=acc(a['NORMAL'])@np.linalg.inv(M[:3,:3]);N/=np.linalg.norm(N,axis=1,keepdims=True)+1e-9
                m=g['materials'][p['material']];out.append((n.get('name','?'),pos.astype(np.float32),N.astype(np.float32),acc(a['TEXCOORD_0']).astype(np.float32),acc(p['indices']).astype(np.uint32).ravel(),m['name']))
        for c in n.get('children',[]):walk(c,M)
    for k in g['scenes'][g.get('scene',0)]['nodes']:walk(k,np.eye(4))
    def img(m,key):
        mm=[x for x in g['materials'] if x['name']==m][0];t=mm.get(key) or mm.get('pbrMetallicRoughness',{}).get(key)
        return None if t is None else f"md/{i}/"+g['images'][g['textures'][t['index']]['source']]['uri']
    return out,img
if __name__=='__main__':
    for d in sorted(os.listdir('md')):
        o,img=load(d);print(f"== {d}: {len(set(x[5] for x in o))} mats")
        for n,p,_,_,ix,m in o[:9]:
            a,b=p.min(0),p.max(0);print(f"   {n[:34]:34s} tri {len(ix)//3:6d} size {np.round(b-a,2)} min {np.round(a,2)} {m if len(set(x[5] for x in o))>1 else ''}")
