"""Build two original presentation studies from the documented MakeHuman CC0 assets."""
import bpy
import json
import math
import re

import sys
from pathlib import Path
import numpy as np
from mathutils import Vector, Quaternion

src = Path("Saved/Sources")
data = src / "makehuman-master/makehuman/data"
work = Path("Saved/Art061c")
out = Path("Screenshots/0.6.1c")
out.mkdir(parents=True, exist_ok=True)

def obj(path, body=False):
    points, uv, faces, tex = [], [], [], []
    active = True
    for line in path.read_text(encoding="utf8").splitlines():
        row = line.split()
        if not row: continue
        if row[0] == "v": points.append(list(map(float,row[1:4])))
        if row[0] == "vt": uv.append(list(map(float,row[1:3])))
        if body and row[0] == "g": active = row[1] == "body"
        if active and row[0] == "f":
            pairs = [v.split("/") for v in row[1:]]
            faces.append([int(v[0])-1 for v in pairs])
            tex.append([int(v[1])-1 for v in pairs])
    return np.array(points), np.array(uv), faces, tex

def material(name, path, alpha=False, rough=.49):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nodes = m.node_tree.nodes
    shader = nodes.get("Principled BSDF")
    shader.inputs["Roughness"].default_value = rough
    image = nodes.new("ShaderNodeTexImage")
    image.image = bpy.data.images.load(str(path.resolve()),check_existing=True)
    link = m.node_tree.links.new
    link(image.outputs["Color"],shader.inputs["Base Color"])
    if alpha: link(image.outputs["Alpha"],shader.inputs["Alpha"])
    if name == "Piel":
        shader.inputs["Subsurface Weight"].default_value = .085
        shader.inputs["Subsurface Scale"].default_value = .009
        pore = nodes.new("ShaderNodeTexNoise")
        pore.inputs["Scale"].default_value = 640
        bump = nodes.new("ShaderNodeBump")
        bump.inputs["Strength"].default_value = .13
        bump.inputs["Distance"].default_value = .00018
        link(pore.outputs["Fac"], bump.inputs["Height"])
        link(bump.outputs["Normal"], shader.inputs["Normal"])
    return m

def make_variant(label):
    bold = label=="H"
    base, uv, faces, tex = obj(data/"3dobjs/base.obj",True)
    def target(name):
        arr = np.loadtxt(data/"targets"/(name+".target"))
        delta = np.zeros_like(base)
        delta[arr[:,0].astype(int)] = arr[:,1:]
        return delta
    points = base.copy()
    for name,value in [
        ("macrodetails/caucasian-female-young",1.0),("eyes/l-eye-scale-incr",.37 if bold else .15),("eyes/r-eye-scale-incr",.37 if bold else .15),("breast/female-young-averagemuscle-averageweight-maxcup-maxfirmness",.48 if bold else .28),
        ("mouth/mouth-cupidsbow-incr",.42),("mouth/mouth-upperlip-volume-incr",.36),
        ("nose/nose-curve-concave",.42 if bold else .13),("chin/chin-width-decr",.49 if bold else .21),
        ("chin/chin-height-decr",.34 if bold else .12),("mouth/mouth-angles-up",.13),
        ("eyes/l-eye-corner1-up",.18),("eyes/r-eye-corner1-up",.18)]:
        points += value*target(name)
    floor = points[np.unique(np.concatenate(faces)),1].min()
    height=points[np.unique(np.concatenate(faces)),1].max()-floor
    def coords(v):
        x,y,z = v.T
        waist = np.exp(-((y-.77)/1.1)**2)
        hip = np.exp(-((y+1.1)/1.75)**2)
        hands = np.clip((abs(x)-4.1)*1.3,0,1)
        return np.array([x*(1-(.19 if bold else .13)*waist+(.145 if bold else .095)*hip)+np.sign(x)*hands*.06,
                         -z*(1-.08*waist+.055*hip),(y-floor)]).T*(1.65/height)
    objects=[]
    def mesh(name,v,uv,faces,tex,mat,sub=0):
        used=np.unique(np.concatenate(faces))
        lookup=np.zeros(len(v),int)
        lookup[used]=np.arange(len(used))
        geo=bpy.data.meshes.new(name)
        geo.from_pydata(coords(v[used]),[],[lookup[f].tolist() for f in faces])
        geo.update()
        o=bpy.data.objects.new(name,geo)
        bpy.context.collection.objects.link(o)
        layer=geo.uv_layers.new()
        layer.data.foreach_set("uv",uv[np.concatenate(tex)].astype("float32").ravel())
        geo.materials.append(mat)
        for f in geo.polygons: f.use_smooth=True
        if sub:
            mod=o.modifiers.new("Superficie","SUBSURF")
            mod.levels=mod.render_levels=sub
        objects.append(o)
        return o,used
    skin=material("Piel",next((src/"skins/young_caucasian_female2").glob("*.png")))
    body,used=mesh("Cuerpo",points,uv,faces,tex,skin,1)
    body.shape_key_add(name="Basis")
    for label,names in {"Parpadeo":["eye-left-closure","eye-right-closure"],"Sonrisa":["mouth-corner-puller"],"Tristeza":["mouth-depression","eyebrows-left-inner-up","eyebrows-right-inner-up"]}.items():
        key=body.shape_key_add(name=label)
        shaped=points+sum(target("expression/units/caucasian/"+n) for n in names)
        key.data.foreach_set("co",coords(shaped[used]).astype("float32").ravel())
    # The complete native rig and original skin weights follow the sculpted adult anatomy.
    sk=json.loads((data/"rigs/default.mhskel").read_text())
    arm=bpy.data.armatures.new("Rig")
    rig=bpy.data.objects.new("Rig",arm)
    bpy.context.collection.objects.link(rig)
    bpy.context.view_layer.objects.active=rig
    rig.select_set(True)
    bpy.ops.object.mode_set(mode="EDIT")
    def jpos(name): return Vector(coords(points[sk["joints"][name]]).mean(axis=0))
    for name,b in sk["bones"].items():
        bone=arm.edit_bones.new(name)
        bone.head=jpos(b["head"])
        bone.tail=jpos(b["tail"])
        if bone.length<.0001: bone.tail.z+=.001
    for name,b in sk["bones"].items():
        if b["parent"]: arm.edit_bones[name].parent=arm.edit_bones[b["parent"]]
    bpy.ops.object.mode_set(mode="OBJECT")
    source_weights=json.loads((data/"rigs/default_weights.mhw").read_text())["weights"]
    weights=[{} for _ in points]
    for name,rows in source_weights.items():
        for i,w in rows: weights[i][name]=w
    def bind(o, rows):
        groups={}
        for i,row in enumerate(rows):
            top=sorted(row.items(),key=lambda t:-t[1])[:4]
            total=sum(w for k,w in top)
            for name,w in top:
                if w<=0: continue
                if name not in groups: groups[name]=o.vertex_groups.new(name=name)
                groups[name].add([i],w/total,"REPLACE")
        o.parent=rig
        mod=o.modifiers.new("Deformacion","ARMATURE")
        mod.object=rig
    bind(body,(weights[k] for k in used))
    mask=set()
    for kind,name,matname in [("eyes","high-poly","Iris"),("eyebrows","eyebrow012","Cejas"),("eyelashes","eyelashes03","Pestanas"),("hair","bob02","Pelo"),("clothes","female_casualsuit01","Casual"),("clothes","shoes01","Zapatos")]:
        folder=src/kind/name
        v,u,f,t=obj(next(folder.glob("*.obj")))
        recipe=next(folder.glob("*.mhclo")).read_text(encoding="utf8")
        rows=[l.split() for l in recipe.split("verts 0")[1].strip().splitlines() if re.match(r"^\s*\d",l)][:len(v)]
        factors=np.ones(3)
        for ax,i,j,b in re.findall(r"([xyz])_scale (\d+) (\d+) ([\d.]+)",recipe):
            k="xyz".index(ax)
            factors[k]=abs(points[int(i),k]-points[int(j),k])/float(b)
        mapped=[]
        for i,row in enumerate(rows):
            if len(row)==1:
                idx=[int(row[0])]; blend=[1]; v[i]=points[idx[0]]
            else:
                idx=list(map(int,row[:3]));blend=list(map(float,row[3:6]))
                v[i]=np.array(blend)@points[idx]+np.array(row[6:9],float)*factors
            mix={}
            for j,n in zip(idx,blend):
                for bone,w in weights[j].items(): mix[bone]=mix.get(bone,0)+n*w
            mapped.append(mix)
        if kind=="eyes":
            # Keep the two textured iris/sclera islands, leaving off the opaque corneal shell.
            from mathutils import kdtree
            import bmesh
            bm=bmesh.new()
            vs=[bm.verts.new(co) for co in v]
            for face in f: bm.faces.new([vs[i] for i in face])
            bm.verts.index_update()
            islands=[];seen=set()
            for vert in vs:
                if vert.index in seen: continue
                todo=[vert];seen.add(vert.index);island=[]
                while todo:
                    a=todo.pop();island.append(a.index)
                    for edge in a.link_edges:
                        other=edge.other_vert(a)
                        if other.index not in seen:seen.add(other.index);todo.append(other)
                islands.append(island)
            keep=set(islands[1]+islands[3]);bm.free()
            pairs=[(p,q) for p,q in zip(f,t) if p[0] in keep];f,t=zip(*pairs)
        if kind=="clothes" and "delete_verts" in recipe:
            for a,b in re.findall(r"(\d+)(?:\s*-\s*(\d+))?",recipe.split("delete_verts")[1]):
                mask.update(range(int(a),int(b or a)+1))
        path=src/"eyes/materials/bluegreen_eye.png" if kind=="eyes" else next(folder.glob("*diffuse.png"),None) or next(folder.glob("*.png"))
        if kind=="hair":
            fringe=np.exp(-((v[:,0]+.24)/.49)**2)*np.clip((v[:,2]-.65)/.55,0,1)
            v[:,1]+=.58*fringe*np.clip((7.7-v[:,1])/.8,0,1)
        o,ids=mesh(matname,v,u,f,t,material(matname,path,kind in ("eyebrows","eyelashes","hair"),.26 if kind=="eyes" else .55))
        bind(o,(mapped[k] for k in ids))
        if kind=="hair":
            image=next(n.image for n in o.data.materials[0].node_tree.nodes if n.type=="TEX_IMAGE")
            pixels=np.empty(len(image.pixels),dtype=np.float32)
            image.pixels.foreach_get(pixels)
            rgba=pixels.reshape(-1,4)
            value=np.clip(rgba[:,:3].mean(axis=1),0,1)**.60
            rgba[:,:3]=np.array([.12,.063,.025])+value[:,None]*np.array([.78,.61,.36])
            image.pixels.foreach_set(pixels)
            image.filepath_raw=str((work/"Rubio.png").resolve());image.file_format="PNG";image.save();image.pack()
            o.shape_key_add(name="Basis")
            swing=o.shape_key_add(name="Balanceo")
            swing.slider_min=-1
            for vert in o.data.vertices:
                factor=np.clip((1.62-vert.co.z)/.19,0,1)**2
                swing.data[vert.index].co.x+=.015*factor
            rig["IntensidadPelo"]=.6
        if kind in ("eyelashes","eyebrows"):
            o.shape_key_add(name="Basis")
            for pose,targets in {"Parpadeo":["eye-left-closure","eye-right-closure"],"Tristeza":["eyebrows-left-inner-up","eyebrows-right-inner-up"]}.items():
                delta=sum(target("expression/units/caucasian/"+k) for k in targets)
                shifted=v.copy()
                for idx,row in enumerate(rows):
                    indices=list(map(int,row[:3]))
                    blend=[1.] if len(row)==1 else list(map(float,row[3:6]))
                    shifted[idx]+=np.array(blend)@delta[indices]
                key=o.shape_key_add(name=pose)
                key.data.foreach_set("co",coords(shifted[ids]).astype("float32").ravel())
                driver=key.driver_add("value").driver;driver.type="AVERAGE"
                var=driver.variables.new();var.targets[0].id_type="KEY";var.targets[0].id=body.data.shape_keys
                var.targets[0].data_path='key_blocks["'+pose+'"].value'
    group=body.vertex_groups.new(name="Piel_visible")
    visible=[i for i,k in enumerate(used) if k not in mask]
    group.add(visible,1,"REPLACE")
    mod=body.modifiers.new("Ocultar_piel_cubierta","MASK")
    mod.vertex_group=group.name
    # Keep the mask before subdivision.
    body.modifiers.move(len(body.modifiers)-1,0)
    eye=jpos(sk["bones"]["eye.L"]["head"])
    return objects,rig,Vector((0,eye.y,eye.z-.025))

def aim(obj,target):obj.rotation_euler=(target-obj.location).to_track_quat("-Z","Y").to_euler()

def build(label):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    work.mkdir(parents=True,exist_ok=True)
    meshes,rig,face=make_variant(label)
    body=meshes[0]
    keys=body.data.shape_keys.key_blocks
    for side,deg in [("L",20),("R",-20)]:
        arm=rig.pose.bones["upperarm01."+side]
        axes=arm.bone.matrix_local.to_quaternion()
        arm.rotation_mode="QUATERNION"
        arm.rotation_quaternion=Quaternion(axes.inverted()@Vector((0,1,0)),math.radians(deg))
    bpy.context.view_layer.update()
    scene=bpy.context.scene
    scene.world=bpy.data.worlds.new("Estudio");scene.world.use_nodes=True
    scene.world.node_tree.nodes["Background"].inputs["Color"].default_value=(.29,.29,.29,1)
    for loc,power,size in [((-2,-3,3.4),230,2.5),((2,-1,2),115,2),((0,2,3),190,2)]:
        bpy.ops.object.light_add(type="AREA",location=loc)
        lamp=bpy.context.object;lamp.data.energy=power;lamp.data.size=size;aim(lamp,face)
    bpy.ops.object.camera_add()
    cam=scene.camera=bpy.context.object;cam.data.type="ORTHO"
    scene.render.engine="CYCLES";scene.cycles.samples=12
    scene.render.resolution_x=600;scene.render.resolution_y=720;scene.render.resolution_percentage=100
    scene.render.threads_mode="FIXED";scene.render.threads=10
    deps=bpy.context.evaluated_depsgraph_get()
    report={}
    for o in meshes:
        evaluated=o.evaluated_get(deps);g=evaluated.to_mesh();g.calc_loop_triangles()
        report[o.name]=len(g.loop_triangles);evaluated.to_mesh_clear()
    meta=dict(triangles=report,bones=len(rig.data.bones),textures={i.name:list(i.size) for i in bpy.data.images if i.size[0]},shape_keys={o.name:[k.name for k in o.data.shape_keys.key_blocks] for o in meshes if o.data.shape_keys})
    (out/(label+".json")).write_text(json.dumps(meta,indent=2),encoding="utf8")
    meta["estatura_base_cm"]=100*(max(v.co.z for v in body.data.vertices)-min(v.co.z for v in body.data.vertices))
    meta["centro_cara_cm"]=list(face*100)
    (out/(label+".json")).write_text(json.dumps(meta,indent=2),encoding="utf8")
    for name,deg,scale in [("rostro",0,.35),("tres-cuartos",39,.35),("perfil",90,.35),("frente",0,2.02),("lateral",90,2.02),("espalda",180,2.02),("detalle",15,.23),("tercera",162,2.80),("sonrisa",12,.36),("parpadeo",12,.36),("tristeza",12,.36)]:
        for k in ("Sonrisa","Parpadeo","Tristeza"): keys[k].value=(.85 if k=="Sonrisa" else 1) if name==k.lower() else 0
        center=face if scale<1 else Vector((0,0,face.z*.55))
        a=math.radians(deg);cam.location=center+Vector((3*math.sin(a),-3*math.cos(a),0))
        aim(cam,center);cam.data.ortho_scale=scale
        if name=="tres-cuartos":
            bpy.ops.wm.save_as_mainfile(filepath=str((work/(label+".blend")).resolve()))
        scene.render.filepath=str((out/(label+"-"+name+".png")).resolve())
        bpy.ops.render.render(write_still=True)

    def snapshot(suffix):
        bpy.context.view_layer.update()
        bpy.ops.object.select_all(action="DESELECT")
        copies=[]
        for o in meshes:
            ev=o.evaluated_get(deps)
            copy=bpy.data.objects.new("Vista_"+o.name,bpy.data.meshes.new_from_object(ev,depsgraph=deps))
            scene.collection.objects.link(copy);copy.matrix_world=o.matrix_world;copy.select_set(True)
            copies.append(copy)
        bpy.ops.export_scene.gltf(filepath=str((work/(label+suffix+".glb")).resolve()),use_selection=True,export_animations=False)
        for o in copies:bpy.data.objects.remove(o,do_unlink=True)
    keys["Tristeza"].value=0
    snapshot("-preview")
    keys["Sonrisa"].value=.85
    snapshot("-smile")
    keys["Sonrisa"].value=0
    # Author a short gaze, blink and hand gesture in the actual rig.
    cam.location=face+Vector((.1,-3,-.08));aim(cam,face-Vector((0,0,.12)));cam.data.ortho_scale=.76
    head=rig.pose.bones["head"];hand=rig.pose.bones["wrist.L"]
    hair=next(o for o in meshes if o.name=="Pelo").data.shape_keys.key_blocks["Balanceo"]
    for frame,yaw,blink,smile in [(1,0,0,0),(9,7,0,.3),(13,12,1,.5),(16,13,0,.7),(24,3,0,.9),(32,0,0,0)]:
        for bone,angle,axis in [(head,yaw,(0,0,1)),(hand,yaw*1.5,(0,1,0)),(rig.pose.bones["finger2-2.L"],yaw,(1,0,0))]:
            bone.rotation_mode="QUATERNION"
            bone.rotation_quaternion=Quaternion(bone.bone.matrix_local.to_quaternion().inverted()@Vector(axis),math.radians(angle))
            bone.keyframe_insert("rotation_quaternion",frame=frame)
        for k,val in [(keys["Parpadeo"],blink),(keys["Sonrisa"],smile),(hair,yaw/15*rig["IntensidadPelo"])]:
            k.value=val;k.keyframe_insert("value",frame=frame)
    scene.frame_start=1;scene.frame_end=32;scene.render.fps=16;scene.frame_set(1)
    bpy.ops.wm.save_as_mainfile(filepath=str((work/(label+".blend")).resolve()))
    scene.cycles.samples=5;scene.render.resolution_percentage=60
    for f in range(1,33):
        scene.frame_set(f);scene.render.filepath=str((work/label/f"{f:03}.png").resolve())
        bpy.ops.render.render(write_still=True)

if __name__=="__main__":build(sys.argv[-1])
