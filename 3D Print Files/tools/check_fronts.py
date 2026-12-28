# Cuts every front in ../prusaslicer/fronts through the mask and compares it with the word fields of the firmware:
# each letter has to look the same everywhere, and the filament change has to be at 0.6 mm
import sys,re,zipfile,numpy as np
from letters import plates,HERE
from multiprocessing import Pool
R=.1;F,T=plates()
FILES=[f'{k}-{l}' for l in 'english german spanish french italian dutch swedish polish'.split() for k in('full-front','bottom-half-clock','office')]
def bild(name,z0=-8.45):
    z=zipfile.ZipFile(HERE/f'../prusaslicer/fronts/{name}.3mf');t=z.read('3D/3dmodel.model').decode()
    v=np.array(re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"',t),float)
    f=np.array(re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"',t),int)
    p=v[f];s=p[:,:,2]>z0;k=s.any(1)&~s.all(1);p=p[k];s=s[k];seg=[]
    for i in range(3):
        a,b=p[:,i],p[:,(i+1)%3];x=s[:,i]!=s[:,(i+1)%3];u=(z0-a[:,2])/np.where(x,b[:,2]-a[:,2],1)
        seg.append(np.where(x[:,None],a+(b-a)*u[:,None],np.nan)[:,:2])
    q=np.stack(seg,1);q=np.array([r[~np.isnan(r[:,0])] for r in q])
    n=1600;y=-80+(np.arange(n)+.5)*R+1e-5;out=np.zeros((n,n),bool)
    for i,yy in enumerate(y):
        h=(q[:,0,1]>yy)!=(q[:,1,1]>yy);a,b=q[h,0],q[h,1];xs=np.sort(a[:,0]+(b[:,0]-a[:,0])*(yy-a[:,1])/(b[:,1]-a[:,1]))
        out[i]=np.searchsorted(xs,y)%2==1   # True = Material
    zz=re.findall(r'print_z="([^"]+)"',z.read('Metadata/Prusa_Slicer_custom_gcode_per_print_z.xml').decode())
    return ~out,zz
def job(i):
    try: return bild(FILES[i])
    except FileNotFoundError: return None
if __name__=='__main__':
    with Pool(4) as p: B=p.map(job,range(24))
    best=None
    for fy in(1,-1):
        for fx in(1,-1):
            ref={};bad=[]
            for i,b in enumerate(B):
                if b is None: continue
                m=b[0][::fy,::fx]
                for r in range(16):
                    for c in range(16):
                        z=m[r*100:r*100+100,c*100:c*100+100];l=F[i][r][c]
                        d=(ref.setdefault(l,z)^z).sum()
                        if d>25: bad.append((T[i],r,c,l,int(d)))
            if best is None or len(bad)<len(best[0]): best=(bad,ref,fy,fx)
    bad,ref,fy,fx=best
    print('files',sum(b is not None for b in B),'missing',[FILES[i] for i,b in enumerate(B) if b is None]);print('filament change at',{tuple(b[1]) for b in B if b})
    print('deviations',len(bad),bad[:8]);k=sorted(ref)
    d=sorted((int((ref[a]^ref[b]).sum()),a+b) for i,a in enumerate(k) for b in k[i+1:]);print(len(k),'letters, most similar pairs',d[:6])
    # thinnest webs of the mask: material that a disc of this width does not fit into
    def morph(a,rad,op):
        o=a.copy();n=int(rad/R)
        for dy in range(-n,n+1):
            for dx in range(-n,n+1):
                if dy*dy+dx*dx<=(rad/R)**2: o=op(o,np.roll(a,(dy,dx),(0,1)))
        return o
    for w in(.4,.6,.8,1.0):
        e=[]
        for l in k:
            m=np.pad(~ref[l],20,constant_values=True);o=morph(morph(m,w/2,np.logical_and),w/2,np.logical_or);x=(m&~o).sum()*R*R
            if x>.25: e.append(f'{l}:{x:.1f}')
        print('web below',w,'mm, area in mm²:',e)
    sys.exit(bool(bad) or any(b is None for b in B))
