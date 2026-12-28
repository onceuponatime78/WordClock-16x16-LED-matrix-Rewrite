# Turns a 3MF that 3D Builds exports for one part into a project for PrusaSlicer with the settings of prusaslicer.ini
# Usage: prusaslicer_project.py <export.3mf> <result.3mf> <walls> <infill %> [front]
# front: two volumes (mask and light face), 8 solid bottom layers and the pause for the filament change at 0.6 mm
import re,sys,zipfile
from collections import Counter
from pathlib import Path
src,dst,walls,infill=sys.argv[1:5];front=sys.argv[5:]==['front'];name=Path(dst).stem
TYPES='<?xml version="1.0" encoding="UTF-8"?>\n<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension="model" ContentType="application/vnd.ms-package.3dmanufacturing-3dmodel+xml"/></Types>'
RELS='<?xml version="1.0" encoding="UTF-8"?>\n<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Target="/3D/3dmodel.model" Id="rel-1" Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/></Relationships>'
CHANGE='''<?xml version="1.0" encoding="utf-8"?>
<custom_gcodes_per_print_z bed_idx="0">
<code print_z="0.60000002384185791" type="0" extruder="1" color="#1A1A1A" extra="" gcode="M600
G1 E0.3 F1500 ; prime after color change"/>
<mode value="SingleExtruder"/>
</custom_gcodes_per_print_z>
'''
t=zipfile.ZipFile(src).read('3D/3dmodel.model').decode();assert t.count('<mesh>')==1
V=[tuple(map(float,m)) for m in re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"',t)]
T=[tuple(map(int,m)) for m in re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"',t)]
if front:
    lowz=[min(V[j][2] for j in q) for q in T];n1=max(i for i,z in enumerate(lowz) if max(V[j][2] for j in T[i])>.5)+1
    while n1<len(T) and min(V[j][2] for j in T[n1])>=.3999 and min(T[n1])<=max(max(q) for q in T[:n1]): n1+=1
    parts=[(0,n1-1,'Mask and light grid (black)'),(n1,len(T)-1,'Face (light)')]
    assert max(V[j][2] for q in T[n1:] for j in q)<=.4001 and min(V[j][2] for q in T[:n1] for j in q)>=.3999
else: parts=[(0,len(T)-1,name)]
for a,b,n in parts:
    e=Counter((q[i],q[(i+1)%3]) for q in T[a:b+1] for i in range(3));assert all(e[k]==e[k[1],k[0]] for k in e),n
lo=[min(v[k] for v in V) for k in range(3)];hi=[max(v[k] for v in V) for k in range(3)]
c=[(a+b)/2 for a,b in zip(lo,hi)];cz=(hi[2]-lo[2])/2
cfg=(Path(__file__).parent/'prusaslicer.ini').read_text()
pin={'perimeters':walls,'fill_density':infill+'%','bottom_solid_layers':'8' if front else '5','bottom_solid_min_thickness':'1.6' if front else '1','top_solid_layers':'5','layer_height':'0.2','first_layer_height':'0.2','support_material':'0'}
if front: pin['fill_pattern']='rectilinear'
for k,v in {**pin,'filament_colour':'#EFE9DC' if front else '#1A1A1A'}.items():
    cfg,n=re.subn(rf'(?m)^; {k} = .*$',lambda m:f'; {k} = {v}',cfg);assert n==1,(k,n)
m='<?xml version="1.0" encoding="UTF-8"?>\n<model unit="millimeter" xml:lang="en-US" xmlns="http://schemas.microsoft.com/3dmanufacturing/core/2015/02" xmlns:slic3rpe="http://schemas.slic3r.org/3mf/2017/06">\n <metadata name="slic3rpe:Version3mf">1</metadata>\n <metadata name="Title">'+name+'</metadata>\n <metadata name="Application">PrusaSlicer-2.9.2</metadata>\n <resources>\n  <object id="1" type="model">\n   <mesh>\n    <vertices>\n'
m+='\n'.join(f'     <vertex x="{v[0]-c[0]:.6f}" y="{v[1]-c[1]:.6f}" z="{v[2]-c[2]:.6f}"/>' for v in V)+'\n    </vertices>\n    <triangles>\n'
m+='\n'.join(f'     <triangle v1="{a}" v2="{b}" v3="{d}"/>' for a,b,d in T)
m+=f'\n    </triangles>\n   </mesh>\n  </object>\n </resources>\n <build>\n  <item objectid="1" transform="1 0 0 0 1 0 0 0 1 125 110 {cz}" printable="1"/>\n </build>\n</model>\n'
mc=f'<?xml version="1.0" encoding="UTF-8"?>\n<config>\n <object id="1" instances_count="1">\n  <metadata type="object" key="name" value="{name}"/>\n  <metadata type="object" key="extruder" value="1"/>\n'
mc+=''.join(f'  <metadata type="object" key="{k}" value="{v}"/>\n' for k,v in pin.items())
for a,b,n in parts: mc+=f'  <volume firstid="{a}" lastid="{b}">\n   <metadata type="volume" key="name" value="{n}"/>\n   <metadata type="volume" key="volume_type" value="ModelPart"/>\n   <metadata type="volume" key="matrix" value="1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"/>\n   <mesh edges_fixed="0" degenerate_facets="0" facets_removed="0" facets_reversed="0" backwards_edges="0"/>\n  </volume>\n'
mc+=' </object>\n</config>\n'
with zipfile.ZipFile(dst,'w',zipfile.ZIP_DEFLATED) as z:
    z.writestr('[Content_Types].xml',TYPES);z.writestr('_rels/.rels',RELS)
    z.writestr('3D/3dmodel.model',m);z.writestr('Metadata/Slic3r_PE.config',cfg);z.writestr('Metadata/Slic3r_PE_model.config',mc)
    if front: z.writestr('Metadata/Prusa_Slicer_custom_gcode_per_print_z.xml',CHANGE)
