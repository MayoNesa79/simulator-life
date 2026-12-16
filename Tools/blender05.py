"""Read CC0 Blender Studio base meshes without evaluating file scripts or drivers."""
import bpy
from pathlib import Path
import numpy as np
bpy.ops.wm.open_mainfile(filepath=str(Path('Saved/Sources/Human05.blend').resolve()),use_scripts=False)
for key in ('realistic','stylized'):
 obj=bpy.data.objects['GEO-body_female_'+key]
 data=obj.data
 data.calc_loop_triangles()
 v=np.array([list(a.co) for a in data.vertices])[:,[0,2,1]]*[10,10,-10]
 faces=np.array([list(t.vertices) for t in data.loop_triangles])
 print(key,v.min(0),v.max(0),[g.name for g in obj.vertex_groups],list(data.attributes.keys()))
 np.savez('Saved/'+key+'05.npz',v=v,f=faces)
for o in bpy.data.objects:
 if 'eye' in o.name.lower() and o.type=='MESH':print(o.name,o.location[:],o.dimensions[:])
for t in bpy.data.texts:print(t.name,t.as_string()[:400])
