# Usage: stl_from_3mf.py   writes ../stl from the projects in ../prusaslicer, one file for each volume
import re,zipfile
import numpy as np
from collections import Counter
from pathlib import Path
R=Path(__file__).resolve().parent.parent
FILES={'fronts/bottom-half-clock-english':['front-mask-dark','front-face-light'],'carrier':['carrier'],'lid':['lid'],'stand':['stand']}
def volumes(src):
    # corners and triangles of each volume of a project
    z=zipfile.ZipFile(R/f'prusaslicer/{src}.3mf'); t=z.read('3D/3dmodel.model').decode()
    V=np.array(re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"',t),float); V[:,2]-=V[:,2].min()
    T=np.array(re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"',t),int)
    return V,[T[int(a):int(b)+1] for a,b in re.findall(r'<volume firstid="(\d+)" lastid="(\d+)"',z.read('Metadata/Slic3r_PE_model.config').decode())]
if __name__=='__main__':
    for src,names in FILES.items():
        V,parts=volumes(src); assert len(parts)==len(names)
        for name,Q in zip(names,parts):
            e=Counter((q[i],q[(i+1)%3]) for q in Q.tolist() for i in range(3))
            assert all(e[k]==e[k[1],k[0]] for k in e),f'{name} is not closed'
            P=V[Q].astype('<f4'); n=np.cross(P[:,1]-P[:,0],P[:,2]-P[:,0]); l=np.linalg.norm(n,axis=1,keepdims=True)
            r=np.zeros(len(Q),dtype=[('n','<f4',3),('v','<f4',(3,3)),('a','<u2')]); r['n']=n/np.where(l==0,1,l); r['v']=P
            (R/f'stl/{name}.stl').write_bytes(b'\0'*80+np.uint32(len(Q)).tobytes()+r.tobytes())
            print(name,len(Q),'triangles',np.ptp(P.reshape(-1,3),0).round(2))
