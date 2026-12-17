"""Build two original presentation studies from documented CC0 and VRM sources."""
import bpy
import json
import math
import re
import struct
import sys
from pathlib import Path
import numpy as np
from mathutils import Vector, Quaternion

src = Path("Saved/Sources")
data = src / "makehuman-master/makehuman/data"
work = Path("Saved/Art061b")
out = Path("Screenshots/0.6.1b")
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

def make_e():
    base, uv, faces, tex = obj(data/"3dobjs/base.obj",True)
    def target(name):
        arr = np.loadtxt(data/"targets"/(name+".target"))
        delta = np.zeros_like(base)
        delta[arr[:,0].astype(int)] = arr[:,1:]
        return delta
    points = base.copy()
    for name,value in [
        ("macrodetails/african-female-young",.77),("macrodetails/asian-female-young",.23),
        ("mouth/mouth-cupidsbow-incr",.42),("mouth/mouth-upperlip-volume-incr",.36),
        ("nose/nose-curve-concave",.27),("chin/chin-width-decr",.39),
        ("chin/chin-height-decr",.17),("mouth/mouth-angles-up",.13),
        ("eyes/l-eye-corner1-up",.18),("eyes/r-eye-corner1-up",.18)]:
        points += value*target(name)
    floor = points[np.unique(np.concatenate(faces)),1].min()
    def coords(v):
        x,y,z = v.T
        waist = np.exp(-((y-.77)/1.1)**2)
        hip = np.exp(-((y+1.1)/1.35)**2)
        hands = np.clip((abs(x)-4.1)*1.3,0,1)
        return np.array([x*(1-.065*waist+.035*hip)+np.sign(x)*hands*.06,
                         -z*(1-.035*waist),(y-floor)*1.035]).T*.106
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
    skin=material("Piel",next((src/"skins/young_african_female").glob("*.png")))
    body,used=mesh("E_Cuerpo",points,uv,faces,tex,skin,1)
    body.shape_key_add(name="Basis")
    for label,names in {"Parpadeo":["eye-left-closure","eye-right-closure"],"Sonrisa":["mouth-corner-puller"],"Tristeza":["mouth-depression","eyebrows-left-inner-up","eyebrows-right-inner-up"]}.items():
        key=body.shape_key_add(name=label)
        shaped=points+sum(target("expression/units/caucasian/"+n) for n in names)
        key.data.foreach_set("co",coords(shaped[used]).astype("float32").ravel())
    # The complete native rig and original skin weights follow the sculpted adult anatomy.
    sk=json.loads((data/"rigs/default.mhskel").read_text())
    arm=bpy.data.armatures.new("E_Rig")
    rig=bpy.data.objects.new("E_Rig",arm)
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
    for kind,name,matname in [("eyes","high-poly","Iris"),("eyebrows","eyebrow012","Cejas"),("eyelashes","eyelashes03","Pestanas"),("hair","afro01","Rizos"),("clothes","female_casualsuit02","Casual"),("clothes","shoes06","Zapatos")]:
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
        path=src/"eyes/materials/brownlight_eye.png" if kind=="eyes" else next(folder.glob("*diffuse.png"),None) or next(folder.glob("*.png"))
        o,ids=mesh(matname,v,u,f,t,material(matname,path,kind in ("eyebrows","eyelashes","hair"),.26 if kind=="eyes" else .55))
        bind(o,(mapped[k] for k in ids))
    group=body.vertex_groups.new(name="Piel_visible")
    visible=[i for i,k in enumerate(used) if k not in mask]
    group.add(visible,1,"REPLACE")
    mod=body.modifiers.new("Ocultar_piel_cubierta","MASK")
    mod.vertex_group=group.name
    # Keep the mask before subdivision.
    body.modifiers.move(len(body.modifiers)-1,0)
    eye=jpos(sk["bones"]["eye.L"]["head"])
    # Replace the source hair cards with a fitted scalp and individual coiled locks.
    cards=next(o for o in objects if o.name=="Rizos")
    objects.remove(cards)
    bpy.data.objects.remove(cards,do_unlink=True)
    rng=np.random.default_rng(61)
    center=np.array([0,eye.y+.059,eye.z+.012])
    axes=np.array([.099,.112,.119])
    def surface(theta,phi):
        n=np.array([math.sin(theta)*math.cos(phi),math.sin(theta)*math.sin(phi),math.cos(theta)])
        return center+axes*n,n
    def extent(phi):
        front=max(0,-math.sin(phi))
        return 1.99-.92*front**2+.07*math.sin(3*phi)
    def pigment(name,color):
        mat=bpy.data.materials.new(name)
        mat.diffuse_color=(*color,1);mat.use_nodes=True
        shader=mat.node_tree.nodes.get("Principled BSDF")
        shader.inputs["Base Color"].default_value=(*color,1)
        shader.inputs["Roughness"].default_value=.62
        return mat
    pigments=[pigment("Bucle_"+str(i),c) for i,c in enumerate([(.023,.009,.006),(.043,.018,.011),(.072,.029,.014)])]
    verts=[];polys=[]
    for row in range(25):
        for col in range(80):
            phi=2*math.pi*col/80
            pos,n=surface(.001+(extent(phi)-.001)*row/24,phi)
            verts.append(pos)
            if row:
                k=row*80+col;j=row*80+(col+1)%80
                polys.append((k-80,k,j,j-80))
    scalp=bpy.data.meshes.new("Cuero_cabelludo");scalp.from_pydata(verts,[],polys)
    cap=bpy.data.objects.new("Base_rizos",scalp);bpy.context.collection.objects.link(cap)
    cap.data.materials.append(pigments[0]);objects.append(cap)
    for face_poly in scalp.polygons:face_poly.use_smooth=True
    curve=bpy.data.curves.new("Espirales","CURVE");curve.dimensions="3D"
    curve.bevel_depth=.00096;curve.bevel_resolution=1;curve.resolution_u=1
    curls=bpy.data.objects.new("Rizos_esculpidos",curve);bpy.context.collection.objects.link(curls)
    for m in pigments:curve.materials.append(m)
    for _ in range(4200):
        phi=rng.uniform(0,2*math.pi)
        theta=math.acos(rng.uniform(math.cos(extent(phi)),1))
        pos,n=surface(theta,phi)
        tangent=np.array([-math.sin(phi),math.cos(phi),0]);cross=np.cross(n,tangent)
        length=rng.uniform(.011,.025)*(1+.65*max(0,n[2]))
        rad=rng.uniform(.0016,.0038)
        spline=curve.splines.new("POLY");spline.points.add(18)
        phase=rng.uniform(0,6.28)
        for i,pt in enumerate(spline.points):
            t=i/18;a=t*11+phase
            p=pos+n*(length*t-.002)+rad*(math.cos(a)*tangent+math.sin(a)*cross)+t*t*.006*tangent
            pt.co=(*p,1);pt.radius=.35+.65*math.sin(math.pi*(.08+.84*t))
        spline.material_index=int(rng.choice(3,p=[.60,.32,.08]))
    bpy.context.view_layer.objects.active=curls;curls.select_set(True)
    for o in bpy.context.selected_objects:
        if o!=curls:o.select_set(False)
    bpy.ops.object.convert(target="MESH");objects.append(curls)
    return objects,rig,Vector((0,eye.y,eye.z-.025))

def make_f():
    content=(work/"source.vrm").read_bytes()
    size=struct.unpack_from("<I",content,12)[0]
    spec=json.loads(content[20:20+size])
    glb=work/"F-source.glb"
    glb.write_bytes(content)
    bpy.ops.import_scene.gltf(filepath=str(glb.resolve()))
    rig=next(o for o in bpy.context.scene.objects if o.type=="ARMATURE")
    objects=[o for o in bpy.context.scene.objects if o.type=="MESH" and o.name in ("Face","Body","Hair")]
    # VRM 1.0 avatars face +Z in glTF (+Y after import); align to the studio.
    eye_name=spec["nodes"][spec["extensions"]["VRMC_vrm"]["humanoid"]["humanBones"]["leftEye"]["node"]]["name"]
    head_name=spec["nodes"][spec["extensions"]["VRMC_vrm"]["humanoid"]["humanBones"]["head"]["node"]]["name"]
    def joint(n):return rig.matrix_world@rig.data.bones[n].head_local
    if joint(eye_name).y>joint(head_name).y: rig.rotation_euler.z+=math.pi
    bpy.context.view_layer.update()
    for side,angle in [("leftUpperArm",58),("rightUpperArm",-58)]:
        name=spec["nodes"][spec["extensions"]["VRMC_vrm"]["humanoid"]["humanBones"][side]["node"]]["name"]
        arm=rig.pose.bones[name]
        axes=(rig.matrix_world@arm.bone.matrix_local).to_quaternion()
        # Select world rotation sign by location after orientation.
        angle=abs(angle)*(1 if joint(name).x>0 else -1)
        arm.rotation_mode="QUATERNION"
        arm.rotation_quaternion=Quaternion(axes.inverted()@Vector((0,1,0)),math.radians(angle))
        code="L" if side.startswith("left") else "R"
        for name in ("J_Aim_"+code+"_TopsUpperArm","J_Aim_"+code+"_Shoulder"):
            joint_arm=rig.pose.bones[name]
            axes=(rig.matrix_world@joint_arm.bone.matrix_local).to_quaternion()
            joint_arm.rotation_mode="QUATERNION"
            joint_arm.rotation_quaternion=Quaternion(axes.inverted()@Vector((0,1,0)),math.radians(angle))
    for m in bpy.data.materials:
        if not m.use_nodes:continue
        desc=next((item for item in spec["materials"] if item["name"]==m.name),None)
        if desc is None:continue
        tex_id=desc["pbrMetallicRoughness"]["baseColorTexture"]["index"]
        image_name=spec["images"][spec["textures"][tex_id]["source"]]["name"]
        image=bpy.data.images.get(image_name)
        if not image:raise ValueError(image_name)
        m.node_tree.nodes.clear()
        shader=m.node_tree.nodes.new("ShaderNodeBsdfPrincipled")
        tex=m.node_tree.nodes.new("ShaderNodeTexImage");tex.image=image
        link=m.node_tree.links.new
        link(tex.outputs["Color"],shader.inputs["Base Color"])
        if desc.get("alphaMode","OPAQUE")!="OPAQUE":link(tex.outputs["Alpha"],shader.inputs["Alpha"])
        link(shader.outputs[0],m.node_tree.nodes.new("ShaderNodeOutputMaterial").inputs["Surface"])
        shader.inputs["Roughness"].default_value=.42 if "Eye" in m.name else .64
        if "Hair" in m.name or "Tops" in m.name:
            socket=shader.inputs["Base Color"]
            if socket.is_linked:
                old=socket.links[0].from_socket
                mix=m.node_tree.nodes.new("ShaderNodeMixRGB")
                mix.blend_type="MULTIPLY";mix.inputs[0].default_value=1
                mix.inputs[2].default_value=(.52,.32,.56,1) if "Hair" in m.name else (.26,.64,.69,1)
                m.node_tree.links.new(old,mix.inputs[1]);m.node_tree.links.new(mix.outputs[0],socket)
    eye=joint(eye_name)
    return objects,rig,Vector((0,eye.y,eye.z-.025))

def aim(obj,target):obj.rotation_euler=(target-obj.location).to_track_quat("-Z","Y").to_euler()

def build(label):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    meshes,rig,face=make_e() if label=="E" else make_f()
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
    for name,deg,scale in [("rostro",0,.35),("tres-cuartos",39,.35),("perfil",90,.35),("frente",0,2.02),("lateral",90,2.02),("espalda",180,2.02),("detalle",15,.23),("tercera",162,2.80)]:
        center=face if scale<1 else Vector((0,0,face.z*.55))
        a=math.radians(deg);cam.location=center+Vector((3*math.sin(a),-3*math.cos(a),0))
        aim(cam,center);cam.data.ortho_scale=scale
        if name=="tres-cuartos":
            bpy.ops.wm.save_as_mainfile(filepath=str((work/(label+".blend")).resolve()))
        scene.render.filepath=str((out/(label+"-"+name+".png")).resolve())
        bpy.ops.render.render(write_still=True)
    # Freeze the displayed pose for a material/lighting test in an isolated UE scene.
    bpy.ops.object.select_all(action="DESELECT")
    for o in meshes:
        ev=o.evaluated_get(deps)
        copy=bpy.data.objects.new("Survey_"+o.name,bpy.data.meshes.new_from_object(ev,depsgraph=deps))
        scene.collection.objects.link(copy);copy.matrix_world=o.matrix_world;copy.select_set(True)
    bpy.ops.export_scene.gltf(filepath=str((work/(label+"-preview.glb")).resolve()),use_selection=True,export_animations=False)

if __name__=="__main__":
    build(sys.argv[-1])
