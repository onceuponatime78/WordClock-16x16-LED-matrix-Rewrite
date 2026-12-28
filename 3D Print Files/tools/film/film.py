# Usage: blender -b --factory-startup -P film.py -- all <n> <of>     every <of>th frame from n, to render in parallel
#        blender -b --factory-startup -P film.py -- test <seconds> ...   single frames
from pathlib import Path
HERE=Path(__file__).resolve().parent;exec((HERE/'scene.py').read_text())
a=sys.argv[sys.argv.index('--')+1:];FPS=24;OUT=str(OUT/'frames')+'/'
sc.render.engine='BLENDER_EEVEE';sc.eevee.taa_render_samples=24;sc.render.fps=FPS;sc.render.resolution_x,sc.render.resolution_y=1280,720
bg.inputs[1].default_value=.45;area((-3,-2.5,4.5),(0,0,.3),3,400);area((3.5,2,3),(0,0,.3),2.5,140,(.85,.9,1));area((-1.5,-4.5,2.2),(0,0,.9),2.5,60)
F=lambda s:round(s*FPS)
def hide(o,s):
    o.hide_render=True;o.keyframe_insert('hide_render',frame=0);o.hide_render=False;o.keyframe_insert('hide_render',frame=F(s))
def drop(o,s,dist=1.1,dur=1.1,ax=2):
    hide(o,s);o.location[ax]=dist;o.keyframe_insert('location',frame=F(s));o.location[ax]=0;o.keyframe_insert('location',frame=F(s+dur))
for k in('front','light'): drop(O[k],.1)
drop(O['matrix'],2.8);drop(O['traeger'],5.4)
for i,j in enumerate([0,7,2,5,1,4,3,6]): drop(SC[j],8+i*.14,.7,.8)
drop(O['usb'],10.6,.9);drop(O['esp'],13.1,.9);drop(O['tie_a'],14.4,.6,.8);drop(O['tie_b'],14.7,.6,.8)
for i,k in enumerate(('w5','wg','wd')): drop(O[k],16.1+i*.6,.8,.9)
drop(O['plug'],19.0,.5,.7,0)
for s,k in((19.7,'power'),(22.1,'gnd'),(24.6,'usbdata'),(27.1,'data')):
    for i,w in enumerate(WI[k]):
        q=s+i*.45;hide(w,q);c=w.data;c.bevel_factor_end=0;c.keyframe_insert('bevel_factor_end',frame=F(q));c.bevel_factor_end=1;c.keyframe_insert('bevel_factor_end',frame=F(q+1.0))
drop(O['deckel'],30.2,1.2,1.4)
for i in range(4): drop(SD[i],32.8+i*.2,.7,.8)
f=O['fuss'];hide(f,35.5);f.location[0]=4;f.keyframe_insert('location',frame=F(35.5));f.location[0]=0;f.keyframe_insert('location',frame=F(36.5))
from math import cos
Q0=Quaternion((1,0,0,0));
for n in range(F(34.8),F(37.6)+1):
    x=(n/FPS-34.8);r=min(1,max(0,x/1.5));r=r*r*(3-2*r);CL.rotation_quaternion=Q0.slerp(UP,r);CL.keyframe_insert('rotation_quaternion',frame=n)
for s,z in((34.8,0),(35.9,1.28),(36.6,1.25),(37.6,.96)): CL.location[2]=z;CL.keyframe_insert('location',frame=F(s))
litb.default_value=0
for i,(s,e) in enumerate(((38.2,0),(38.8,6))): litb.default_value=e;litb.keyframe_insert('default_value',frame=F(s))
def cam_k(s,c,t,l):
    cam.location=c;cam.keyframe_insert('location',frame=F(s));tgt.location=t;tgt.keyframe_insert('location',frame=F(s));cam.data.lens=l;cam.data.keyframe_insert('lens',frame=F(s))
cam_k(0,(1.0,-3.1,3.1),(0,.02,.12),50);cam_k(10.2,(.3,-3.0,3.2),(0,.02,.12),50);cam_k(11.2,(.35,-2.4,2.6),(.02,.02,.2),50);cam_k(18.8,(-.35,-2.4,2.6),(.02,.05,.2),50)
cam_k(19.6,(-.1,-1.95,2.5),(.05,.02,.22),50);cam_k(29.6,(.4,-1.95,2.5),(.05,.02,.22),50);cam_k(30.6,(.5,-3.0,3.2),(0,.02,.2),50);cam_k(34.8,(-.2,-3.1,3.2),(0,.02,.2),50)
cam_k(36.0,(-2.1,-6.2,2.2),(0,.1,1.05),46);cam_k(37.8,(-2.0,-5.9,2.0),(0,.1,.92),50);cam_k(42.5,(-1.1,-5.8,1.75),(0,.1,.92),52)
for s,e in((37.8,.45),(38.7,-1.9)): sc.view_settings.exposure=e;sc.keyframe_insert('view_settings.exposure',frame=F(s))
sc.render.image_settings.file_format='JPEG';sc.render.image_settings.quality=95
for n in (range(int(a[1]),F(42.5),int(a[2])) if a[0]=='all' else [F(float(x)) for x in a[1:]]):
    sc.frame_set(n);sc.render.filepath=OUT+('' if a[0]=='all' else 't')+f'{n:04d}.jpg';bpy.ops.render.render(write_still=True)
