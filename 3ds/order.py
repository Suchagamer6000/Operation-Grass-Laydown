# order.py <map>: the squares of ground in strips four wide instead of eight, so that a strip's last row is still remembered when the next one needs it
import struct,sys
import numpy as np
f=sys.argv[1]; d=bytearray(open(f,'rb').read()); H=struct.unpack_from('<IfIIIIII',d,0); nv,ni,nch,nter,nteri,nterc=H[2:8]
o=160+nv*16+((ni+1)&~1)*2+nch*48+nter*16; I=np.frombuffer(d,np.uint16,nteri,o).copy(); c0=o+((nteri+1)&~1)*2
for k in range(nterc):
    i0,n=struct.unpack_from('<2I',d,c0+k*48+24); st=int(round((n/6)**.5)); assert st*st*6==n
    q=I[i0:i0+n].reshape(st,st,6); I[i0:i0+n]=np.concatenate([q[z,x:x+4].reshape(-1) for x in range(0,st,4) for z in range(st)])
d[o:o+nteri*2]=I.tobytes(); open(f,'wb').write(d)
