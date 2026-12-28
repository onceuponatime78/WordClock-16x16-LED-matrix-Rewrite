# The clock with all parts as a Blender scene, 1 unit = 100 mm. Printed parts from ../../stl, bought parts simplified
import bpy,numpy as np,math,sys
from pathlib import Path
from mathutils import Vector,Matrix,Quaternion
U=.01;OUT=HERE/'out';OUT.mkdir(exist_ok=True)
sys.path.insert(0,str(HERE.parent));FRONT=globals().get('FRONT')   # name of another front in ../../prusaslicer/fronts
def stl(f):
    if FRONT and f.startswith('front-'):
        from stl_from_3mf import volumes
        V,p=volumes('fronts/'+FRONT);return V[p[f=='front-face-light']]
    b=(HERE/f'../../stl/{f}.stl').read_bytes();return np.frombuffer(b[84:],dtype=[('n','<f4',3),('v','<f4',(3,3)),('a','<u2')])['v'].astype(float)
def meshes():
    M={}
    for names in([('dark','front-mask-dark'),('light','front-face-light')],[('traeger','carrier')],[('deckel','lid')],[('fuss','stand')]):
        P=[stl(f) for _,f in names];a=np.concatenate([p.reshape(-1,3) for p in P]);lo,hi=a.min(0),a.max(0);c=np.array([(lo[0]+hi[0])/2,(lo[1]+hi[1])/2,lo[2]])
        for (k,_),p in zip(names,P): M[k+'_v'],i=np.unique((p.reshape(-1,3)-c).round(5),axis=0,return_inverse=True);M[k+'_f']=i.reshape(-1,3)
    return M
bpy.ops.wm.read_factory_settings(use_empty=True)
sc=bpy.context.scene;M=meshes()
def mat(n,c,rough=.5,metal=0,em=0,alpha=1):
    m=bpy.data.materials.new(n);m.use_nodes=True;b=m.node_tree.nodes['Principled BSDF']
    c=[int(c[i:i+2],16)/255 for i in(1,3,5)];c=[x/12.92 if x<.04 else ((x+.055)/1.055)**2.4 for x in c]+[1]
    b.inputs['Base Color'].default_value=c;b.inputs['Roughness'].default_value=rough;b.inputs['Metallic'].default_value=metal
    b.inputs['Emission Color'].default_value=c;b.inputs['Emission Strength'].default_value=em
    if alpha<1: b.inputs['Alpha'].default_value=alpha
    return m
CL=bpy.data.objects.new('uhr',None);sc.collection.objects.link(CL)
def add(name,v,f,mats,idx=None,par=CL,smooth=False):
    me=bpy.data.meshes.new(name);me.from_pydata([tuple(p) for p in np.asarray(v)*U],[],[tuple(int(i) for i in q) for q in f])
    for m in(mats if isinstance(mats,list) else [mats]): me.materials.append(m)
    if idx is not None: me.polygons.foreach_set('material_index',idx.astype('int32'))
    me.update();o=bpy.data.objects.new(name,me);sc.collection.objects.link(o)
    if par: o.parent=par
    return o
def box(cx,cy,z0,w,d,h):
    x,y=w/2,d/2;v=[(cx+a*x,cy+b*y,z0+c*h) for c in(0,1) for a,b in((-1,-1),(1,-1),(1,1),(-1,1))]
    return v,[(3,2,1,0),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]
def cyl(cx,cy,z0,r,h,n=28):
    v=[(cx+r*math.cos(2*math.pi*i/n),cy+r*math.sin(2*math.pi*i/n),z0+c*h) for c in(0,1) for i in range(n)]
    return v,[tuple(range(n))[::-1],tuple(range(n,2*n))]+[(i,(i+1)%n,n+(i+1)%n,n+i) for i in range(n)]
def join(parts):
    V=[];F=[];I=[]
    for (v,f),m in parts: F+=[tuple(i+len(V) for i in q) for q in f];V+=v;I+=[m]*len(f)
    return V,F,np.array(I)
black=mat('schwarz','#17181a',.55);white=mat('hell','#f4f0e6',.42);faint=mat('blass','#d9d2c3',.5);lit=mat('leucht','#d9d2c3',.5);lit.node_tree.nodes['Principled BSDF'].inputs['Emission Color'].default_value=(1,.42,.07,1)
orange=mat('orange','#d9773f',.55);green=mat('deckel','#2f4a43',.6);steel=mat('stahl','#c4c7cb',.3,1);foil=mat('folie','#26282c',.5);led=mat('led','#f3efe2',.4)
pcb=mat('pcb','#1d2430',.5);tin=mat('zinn','#c9ccd0',.3,.8);wbody=mat('wago','#c9ccd2',.25);lever=mat('hebel','#ef7d1a',.45);tie=mat('binder','#efece2',.5);blue=mat('blau','#1f4e8c',.5)
W={'red':mat('rot','#c8261d',.45),'black':mat('ader_schwarz','#101113',.45),'white':mat('ader_weiss','#eeeeee',.45),'green':mat('ader_gruen','#2c9a4b',.45),'yellow':mat('ader_gelb','#e8c21c',.45)}
def tri(k): return M[k+'_v'],M[k+'_f']
O={}
v,f=tri('dark');O['front']=add('front',v*[-1,-1,1],f,black)
v,f=tri('light');zc=v[f][:,:,2];flat=np.ptp(zc,1)<1e-4;z=zc.mean(1);idx=np.where(flat&(abs(z-.02)<.003),1,np.where(flat&(abs(z-.04)<.003),2,0));print('Flächen',np.bincount(idx))
O['light']=add('light',v*[-1,-1,1],f,[white,faint,lit],idx)
v,f=tri('traeger');O['traeger']=add('traeger',v+[0,0,12],f,orange)
v,f=tri('deckel');O['deckel']=add('deckel',v*[-1,1,-1]+[0,0,36],f,green)
v,f=tri('fuss');O['fuss']=add('fuss',v+[0,18,0],f,orange,par=None)
g=[-75+10*i for i in range(16)]
O['matrix']=add('matrix',*(lambda q:(q[0],q[1],[foil,led,tin],q[2]))(join([(box(0,0,11.4,160,160,.6),0)]+[(box(x,y,9.8,5,5,1.6),1) for x in g for y in g]+[(box(-41,y,12,5,9,1.5),2) for y in(-40,0,40)])))
ts=[(-85.5,-50),(-85.5,50),(85.5,-50),(85.5,50),(-50,-85.5),(50,-85.5),(-50,85.5),(50,85.5)];ds=[(a,b) for a in(-83.5,83.5) for b in(-83.5,83.5)]
SC=[add(f'st{i}',*join([(cyl(x,y,4,1.5,10),0),(cyl(x,y,14,2.8,2.2),0)])[:2],steel) for i,(x,y) in enumerate(ts)]
SD=[add(f'sd{i}',*join([(cyl(x,y,8.4,1.5,12),0),(cyl(x,y,20.4,2.8,2.2),0)])[:2],steel) for i,(x,y) in enumerate(ds)]
# USB-Buchse: lokal (x,y,z) -> (y,-x,z)
def usb(p): return [(b,-51.8-a,27.5+c) for a,b,c in p]
def ub(x0,x1,w,h,z=0):
    v,f=box((x0+x1)/2,0,z-h/2,x1-x0,w,h);return usb(v),f
O['usb']=add('usb',*(lambda q:(q[0],q[1],[mat('flansch','#2b2d31',.45),tin,blue],q[2]))(join([(ub(-1.9,0,20,7),0),(ub(-8.7,.5,8.9,3.2),1),(ub(-13.9,-1.9,9.9,.9,-1.9),2)])))
ex,ey,ez=-1.4,30,24.5
O['esp']=add('esp',*(lambda q:(q[0],q[1],[pcb,tin],q[2]))(join([(box(ex,ey,ez,53,28.5,1.6),0),(box(ex-9,ey,ez+1.6,18,16,3.1),1),(box(ex+23,ey,ez+1.6,8,9,3.2),1)]+[(box(ex-17+2.54*i,ey+s*12.7,ez+1.5,1.4,1.4,.5),1) for i in range(14) for s in(-1,1)])))
def band(x):
    z0=ez-2.9;a=[(box(x,ey,z0,2.5,30.8,1),0),(box(x,ey,z0+5.6,2.5,30.8,.8),0),(box(x,ey-15,z0,2.5,1,6),0),(box(x,ey+15,z0,2.5,1,6),0),(box(x,ey+16.7,z0+.6,4.4,3.6,4.4),0)];return join(a)[:2]
O['tie_a']=add('tie_a',*band(-25),tie);O['tie_b']=add('tie_b',*band(15),tie)
def wago(x,n):
    w=18.8 if n==3 else 13.2;p=[(box(x,-10,21,w,18.8,7.9),0)]+[(box(x+(i-(n-1)/2)*5.6,-12.2,28.9,5,12.5,.9),1) for i in range(n)]
    p+=[(box(x+(i-(n-1)/2)*5.6,-19.45,23.6,3.4,.15,3.2),2) for i in range(n)];V,F,I=join(p);return V,F,[wbody,lever,black],I
O['w5']=add('w5',*wago(50,3));O['wg']=add('wg',*wago(10,3));O['wd']=add('wd',*wago(-20,2))
O['plug']=add('plug',*(lambda q:(q[0],q[1],[black,tin],q[2]))(join([(box(ex+37,ey,ez-.2,16,10,6),0),(box(ex+26,ey,ez+2,6,8,2.4),1)])))
def wire(n,c,pts,d):
    cu=bpy.data.curves.new(n,'CURVE');cu.dimensions='3D';cu.bevel_depth=d/2*U;cu.bevel_resolution=3;cu.resolution_u=16;cu.use_fill_caps=True
    s=cu.splines.new('BEZIER');s.bezier_points.add(len(pts)-1)
    for b,p in zip(s.bezier_points,pts): b.co=Vector(p)*U;b.handle_left_type=b.handle_right_type='AUTO'
    cu.materials.append(W[c]);o=bpy.data.objects.new(n,cu);sc.collection.objects.link(o);o.parent=CL;return o
su=lambda y:(y,-63.5+0,25.8) if 0 else (y,-39.5,26)
def cl(x,i,n): return x+(i-(n-1)/2)*5.6
WI={'power':[],'gnd':[],'usbdata':[],'data':[]}
end=lambda x:[(x,-26,26.5),(x,-19,25)]
WI['power']+=[wire('p1','red',[(-3.3,-39.5,26),(6,-34,29),(34,-31,28.5)]+end(cl(50,0,3)),1.8),wire('p2','red',[(-41,-2,13.5),(-40,-6,24),(-34,-27,29),(20,-29,29.5)]+end(50),1.8),wire('p3','red',[(43.5,29,27.6),(58,27,29),(70,2,29),(66,-27,28)]+end(cl(50,2,3)),1.8)]
WI['gnd']+=[wire('g1','black',[(3.3,-39.5,26),(4,-33,28)]+end(cl(10,0,3)),1.8),wire('g2','black',[(-41,2,13.5),(-43,-4,24),(-37,-31,27),(-6,-31,27.5)]+end(10),1.8),wire('g3','black',[(43.5,31,27.6),(62,29,27),(76,0,27),(68,-34,27),(30,-34,27)]+end(cl(10,2,3)),1.8)]
WI['usbdata']+=[wire('u1','white',[(-1.1,-39.5,26),(8,-37,30),(60,-38,29),(80,-6,29),(66,31,29),(43.5,30.5,28)],1.2),wire('u2','green',[(1.1,-39.5,26),(10,-39,28),(62,-41,27),(83,-6,27),(68,33,27),(43.5,29.5,28)],1.2)]
WI['data']+=[wire('d1','yellow',[(ex-5,ey-12.7,26.5),(-8,12,30),(-34,4,29),(-34,-24,28)]+end(cl(-20,1,2)),1.2),wire('d2','green',[(-41,40,13.5),(-43,34,24),(-52,6,28),(-44,-26,28)]+end(cl(-20,0,2)),1.2)]
# Licht, Boden
wl=bpy.data.worlds.new('w');sc.world=wl;wl.use_nodes=True;bg=wl.node_tree.nodes['Background'];bg.inputs[0].default_value=(.8,.87,1,1)
def area(loc,to,size,e,c=(1,1,1)):
    l=bpy.data.lights.new('a','AREA');l.size=size;l.energy=e;l.color=c;o=bpy.data.objects.new('a',l);sc.collection.objects.link(o);o.location=loc;o.rotation_euler=(Vector(to)-Vector(loc)).to_track_quat('-Z','Y').to_euler();return o
# Hohlkehle statt Horizont
pr=[(-900,0),(300,0)]+[(300+400*math.sin(a),400-400*math.cos(a)) for a in[math.pi/2*i/16 for i in range(1,17)]]+[(700,1800)]
floor=add('boden',[(x,y,z) for y,z in pr for x in(-3000,3000)],[(2*i,2*i+1,2*i+3,2*i+2) for i in range(len(pr)-1)],mat('tisch','#dfe3e8',.7),par=None)
for q in floor.data.polygons: q.use_smooth=True
cam=bpy.data.objects.new('cam',bpy.data.cameras.new('cam'));sc.collection.objects.link(cam);sc.camera=cam;cam.data.lens=50;cam.data.clip_end=200
tgt=bpy.data.objects.new('ziel',None);sc.collection.objects.link(tgt);k=cam.constraints.new('TRACK_TO');k.target=tgt;k.track_axis='TRACK_NEGATIVE_Z';k.up_axis='UP_Y'
UP=Matrix(((-1,0,0),(0,0,1),(0,1,0))).to_quaternion();CL.rotation_mode='QUATERNION'
litb=lit.node_tree.nodes['Principled BSDF'].inputs['Emission Strength']
sc.view_settings.view_transform='AgX';sc.render.image_settings.file_format='PNG'

try: sc.view_settings.look='AgX - Medium High Contrast'
except Exception as e: print('look',e)
sc.view_settings.exposure=.45
