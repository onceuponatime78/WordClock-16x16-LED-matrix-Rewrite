# Usage: blender -b --factory-startup -P still.py -- hero|inside|back|full-front-english|office-english|...   (result in out/)
import sys
from pathlib import Path
HERE=Path(__file__).resolve().parent;mode=sys.argv[sys.argv.index('--')+1]
FRONT=None if mode in('hero','inside','back') else mode   # any name in ../../prusaslicer/fronts
exec((HERE/'scene.py').read_text())
sc.render.engine='CYCLES' if mode=='hero' or FRONT else 'BLENDER_EEVEE'
bg.inputs[1].default_value=.35
if mode=='hero' or FRONT:
    for o in list(O.values())+SC+SD: o.hide_render=o.name not in('front','light','deckel','fuss')
    for w in sum(WI.values(),[]): w.hide_render=True
    CL.rotation_quaternion=UP;CL.location=(0,0,.96);litb.default_value=6;sc.view_settings.exposure=-1.9;bg.inputs[1].default_value=.55
    area((-3,-3.2,3.6),(0,0,.8),2.5,230);area((3.5,-1,2),(0,0,.8),2,70,(.8,.88,1));area((0,3,3),(0,0,1.2),2,120)
    cam.location=(-2.3,-5.6,1.9);tgt.location=(0.02,.1,.9);cam.data.lens=57
    sc.render.resolution_x,sc.render.resolution_y=1400,800;sc.cycles.samples=48;sc.cycles.use_denoising=True
    if FRONT:   # straight from the front, with an example of the other words in green
        cam.location=(0,-6,1.05);tgt.location=(0,0,.95);cam.data.lens=104;sc.render.resolution_x=sc.render.resolution_y=900
        from firmware_plates import read_plates,place;from letters import ten_past_ten,IDS
        kind,lang=mode.rsplit('-',1);lang=dict(zip('english german spanish french italian dutch swedish polish'.split(),'en de es fr it nl sv pl'.split()))[lang]
        id=lang+{'full-front':'2026full','bottom-half-clock':'2026','office':'2026office'}[kind];p=read_plates()[id]
        n={'en2026':['TOMORROW','PAPER BIN'],'en2026full':['GOOD MORNING'],'en2026office':['COFFEE TIME']}.get(id,[])
        words=' '.join(p['tomorrow'] if x=='TOMORROW' else next(e[1] for e in p['extra'] if e[0]==x) for x in n)
        cells={r*16+c+i for x,r,c in (place(p['rows'],w) for w in words.split()) for i in range(len(x))}
        green=lit.copy();green.node_tree.nodes['Principled BSDF'].inputs['Emission Color'].default_value=(.08,.8,.16,1)
        me=O['light'].data;me.materials.append(green);seen=set()
        for q in me.polygons:
            if q.material_index:
                x,y,_=q.center/U;at=int((80-y)//10)*16+int((80-x)//10)
                if q.material_index==2: seen.add(at)
                elif at in cells: q.material_index=3
        assert seen==set(ten_past_ten([id])[0]),'the letters are not where the firmware has them'
        green.node_tree.nodes['Principled BSDF'].inputs['Emission Strength'].default_value=6
    try:
        p=bpy.context.preferences.addons['cycles'].preferences;p.compute_device_type='METAL';p.get_devices();[setattr(d,'use',True) for d in p.devices];sc.cycles.device='GPU'
    except Exception as e: print(e)
elif mode=='back':
    CL.rotation_quaternion=UP;CL.location=(0,0,.96);area((3,4,3.6),(0,0,.8),2.5,230);cam.location=(2.4,-0+5.2,2.2);tgt.location=(0,.2,.9);sc.render.resolution_x,sc.render.resolution_y=900,600;floor.hide_render=True;bg.inputs[1].default_value=.7
else:
    O['deckel'].hide_render=O['fuss'].hide_render=True
    for o in SD: o.hide_render=True
    area((-3,-2.5,4.5),(0,0,0),3,420);area((3.5,2,3),(0,0,0),2.5,150,(.85,.9,1))
    cam.location=(.55,-2.9,3.1);tgt.location=(0,-.02,.1);sc.render.resolution_x,sc.render.resolution_y=1280,720
sc.render.filepath=str(OUT/f'{mode}.png');bpy.ops.render.render(write_still=True)
