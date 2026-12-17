"""Render actual shape-key poses in the saved three-quarter lighting setup."""
from pathlib import Path
import bpy
from mathutils.kdtree import KDTree

work=Path("Saved/Art061b")
out=Path("Screenshots/0.6.1b")
for candidate in "EF":
    bpy.ops.wm.open_mainfile(filepath=str((work/(candidate+".blend")).resolve()),use_scripts=False)
    scene=bpy.context.scene
    mesh=bpy.data.objects["E_Cuerpo" if candidate=="E" else "Face"]
    keys=mesh.data.shape_keys.key_blocks
    if candidate=="E":
        tree=KDTree(len(mesh.data.vertices))
        for v in mesh.data.vertices:tree.insert(v.co,v.index)
        tree.balance()
        for name in ("Cejas","Pestanas"):
            item=bpy.data.objects[name]
            if item.data.shape_keys:continue
            item.shape_key_add(name="Basis")
            for pose in ("Parpadeo","Sonrisa","Tristeza"):
                anchor=item.shape_key_add(name=pose)
                for v in item.data.vertices:
                    neighbours=tree.find_n(v.co,4)
                    weights=[1/max(.0001,d)**2 for _,i,d in neighbours]
                    delta=v.co*0
                    for (_,i,d),w in zip(neighbours,weights):
                        delta+=(keys[pose].data[i].co-keys["Basis"].data[i].co)*(w/sum(weights))
                    anchor.data[v.index].co=v.co+delta
                driver=anchor.driver_add("value").driver
                driver.type="AVERAGE"
                var=driver.variables.new()
                var.targets[0].id_type="KEY"
                var.targets[0].id=mesh.data.shape_keys
                var.targets[0].data_path='key_blocks["'+pose+'"].value'
        rig=bpy.data.objects["E_Rig"]
        for name in ("Rizos_esculpidos","Base_rizos"):
            hair=bpy.data.objects[name]
            matrix=hair.matrix_world.copy()
            hair.parent=rig;hair.parent_type="BONE";hair.parent_bone="head"
            bpy.context.view_layer.update()
            hair.matrix_world=matrix
        bpy.ops.wm.save_as_mainfile(filepath=str((work/"E.blend").resolve()))
    expressions={"sonrisa":{"Sonrisa":.90},"parpadeo":{"Parpadeo":1},"tristeza":{"Tristeza":.74}} if candidate=="E" else {
        "sonrisa":{"Fcl_ALL_Joy":.65},"parpadeo":{"Fcl_EYE_Close":1},"tristeza":{"Fcl_ALL_Sorrow":.72}}
    for label,values in expressions.items():
        for key in keys:key.value=0
        for part,weight in values.items():
            found=next(k for k in keys if k.name.endswith(part))
            found.value=weight
        scene.render.filepath=str((out/(candidate+"-"+label+".png")).resolve())
        bpy.ops.render.render(write_still=True)
