"""Render the three research subjects with Blender 4.3 from the repository root."""
from pathlib import Path
import json
import math
import sys
import bpy
import bmesh
from mathutils import Vector, Quaternion

root = Path("Saved/Rocket061/Assets/Avatars/Adults")
out = Path("Screenshots/0.6.1")
out.mkdir(parents=True, exist_ok=True)
views = [
    ("rostro", 0, .35, "face"), ("perfil", 90, .35, "face"),
    ("tres-cuartos", 40, .35, "face"), ("frente", 0, 1.98, "body"),
    ("lateral", 90, 1.98, "body"), ("espalda", 180, 1.98, "body"),
    ("detalle", 18, .22, "face"), ("ropa", 20, 1.45, "clothes"),
    ("tercera", 162, 2.75, "body"),
]

def aim(obj, target):
    obj.rotation_euler = (target - obj.location).to_track_quat("-Z", "Y").to_euler()

def render(label, number):
    folder = root / f"Female_Adult_{number:02}"
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=str(next(folder.rglob("*_facial.fbx")).resolve()))
    scene = bpy.context.scene
    mesh = next(o for o in scene.objects if o.type == "MESH")
    rig = next(o for o in scene.objects if o.type == "ARMATURE")
    rig.animation_data_clear()
    # Lower the upper arms in world space on each rig for a relaxed standing pose.
    for side, angle in [("L", 27), ("R", -27)]:
        arm = rig.pose.bones["Bip01 " + side + " UpperArm"]
        axes = (rig.matrix_world @ arm.bone.matrix_local).to_quaternion()
        arm.rotation_mode = "QUATERNION"
        arm.rotation_quaternion = Quaternion(axes.inverted() @ Vector((0,1,0)), math.radians(angle))
    if label == "B":
        # Sculpt the lower face and waist in rest space while preserving eyelid anchors.
        eye_height = (rig.matrix_world @ rig.data.bones["Bip01 LEye"].head_local).z
        inv = mesh.matrix_world.inverted()
        for vertex in mesh.data.vertices:
            p = mesh.matrix_world @ vertex.co
            jaw = math.exp(-((p.z-eye_height+.12)/.048)**2)
            waist = math.exp(-((p.z-.99)/.095)**2)
            hip = math.exp(-((p.z-.84)/.095)**2)
            p.x *= 1-.105*jaw-.075*waist+.045*hip
            vertex.co = inv @ p
    bpy.context.view_layer.update()
    maps = {}
    for slot in mesh.material_slots:
        mat = slot.material
        part = mat.name.split("_")[-1].lower()
        mat.use_nodes = True
        nodes = mat.node_tree.nodes
        nodes.clear()
        shader = nodes.new("ShaderNodeBsdfPrincipled")
        shader.inputs["Roughness"].default_value = .55
        link = mat.node_tree.links.new
        link(shader.outputs[0], nodes.new("ShaderNodeOutputMaterial").inputs["Surface"])
        for suffix in ("color", "normal"):
            file = next(folder.rglob(f"*_{part}_{suffix}.tga"), None)
            if file is None:
                continue
            tex = nodes.new("ShaderNodeTexImage")
            tex.image = bpy.data.images.load(str(file.resolve()))
            maps[file.name] = list(tex.image.size)
            if suffix == "color":
                link(tex.outputs["Color"], shader.inputs["Base Color"])
                if part == "opacity":
                    link(tex.outputs["Alpha"], shader.inputs["Alpha"])
            else:
                tex.image.colorspace_settings.name = "Non-Color"
                normal = nodes.new("ShaderNodeNormalMap")
                link(tex.outputs["Color"], normal.inputs["Color"])
                link(normal.outputs[0], shader.inputs["Normal"])
    mesh.data.calc_loop_triangles()
    topology = bmesh.new()
    topology.from_mesh(mesh.data)
    report = dict(source=folder.name, bones=len(rig.data.bones), triangles=len(mesh.data.loop_triangles),
                  open_edges=sum(e.is_boundary for e in topology.edges),
                  edges_more_than_two_faces=sum(len(e.link_faces)>2 for e in topology.edges),
                  materials=[m.name for m in mesh.data.materials], textures=maps,
                  facial_bones=[b.name for b in rig.data.bones if any(k in b.name for k in ("Eye","Lip","Jaw","Mouth"))])
    topology.free()
    (out / f"{label}.json").write_text(json.dumps(report, indent=2), encoding="utf8")
    eye = rig.matrix_world @ rig.data.bones["Bip01 LEye"].head_local
    face = Vector((0, eye.y+.02, eye.z-.025))
    scene.world = bpy.data.worlds.new("Estudio")
    scene.world.use_nodes = True
    scene.world.node_tree.nodes["Background"].inputs["Color"].default_value = (.29,.29,.29,1)
    for location, energy, size in [((-2,-3,3.4),230,2.5),((2,-1,2),115,2),((0,2,3),190,2)]:
        bpy.ops.object.light_add(type="AREA", location=location)
        lamp = bpy.context.object
        lamp.data.energy, lamp.data.size = energy, size
        aim(lamp,face)
    bpy.ops.object.camera_add()
    cam = scene.camera = bpy.context.object
    cam.data.type = "ORTHO"
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 5
    scene.render.resolution_x, scene.render.resolution_y = 420, 500
    scene.render.resolution_percentage = 100
    for name, angle, scale, crop in views:
        center = face if crop == "face" else Vector((0,0,1.06 if crop == "clothes" else .89))
        a = math.radians(angle)
        cam.location = center + Vector((3*math.sin(a), -3*math.cos(a), .15 if name=="tercera" else 0))
        aim(cam,center)
        cam.data.ortho_scale = scale
        scene.render.filepath = str((out / f"{label}-{name}.png").resolve())
        if "--author-only" not in sys.argv:
            bpy.ops.render.render(write_still=True)
        if name == "tres-cuartos":
            authors = Path("Saved/Art061")
            authors.mkdir(parents=True, exist_ok=True)
            bpy.ops.wm.save_as_mainfile(filepath=str((authors / f"{label}.blend").resolve()))

if __name__ == "__main__":
    for label, number in zip("ABC",(1,4,8)):
        render(label,number)
