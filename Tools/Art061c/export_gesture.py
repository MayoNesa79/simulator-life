"""Export the studio gesture with the rig, weights and facial keys for Unreal."""
import json
import struct
import sys
from pathlib import Path

import bpy

label = sys.argv[-1]
studio = Path.cwd() / "Saved/Art061c"
bpy.ops.wm.open_mainfile(filepath=str(studio / (label + ".blend")))
scene = bpy.context.scene
scene.frame_set(1)
bpy.ops.object.select_all(action="DESELECT")
body = bpy.data.objects["Cuerpo"]
bpy.context.view_layer.objects.active = body
body.select_set(True)
body.vertex_groups.active_index = body.vertex_groups["Piel_visible"].index
bpy.ops.object.mode_set(mode="EDIT")
bpy.ops.mesh.select_all(action="DESELECT")
bpy.ops.object.vertex_group_select()
bpy.ops.mesh.select_all(action="INVERT")
bpy.ops.mesh.delete(type="VERT")
bpy.ops.object.mode_set(mode="OBJECT")
body.modifiers.remove(body.modifiers["Ocultar_piel_cubierta"])
for obj in scene.objects:
    if obj.type in ("MESH", "ARMATURE"):
        obj.select_set(True)
path = studio / (label + "-rig.glb")
bpy.ops.export_scene.gltf(filepath=str(path), use_selection=True, export_animations=True,
                          export_animation_mode="SCENE", export_morph=True, export_apply=False,
                          export_frame_range=True, export_force_sampling=True)
raw = path.read_bytes()
size = struct.unpack_from("<I", raw, 12)[0]
asset = json.loads(raw[20:20 + size])
assert asset["skins"] and asset["animations"]
channels = asset["animations"][0]["channels"]
paths = {c["target"]["path"] for c in channels}
if not {"rotation", "weights"}.issubset(paths):
    raise ValueError("Se requiere animación ósea y facial")
print(label, "skins", len(asset["skins"]), "channels", len(channels), "paths", sorted(paths))
for material in asset["materials"]:
    if material["name"] in ("Pelo", "Cejas", "Pestanas"):
        material.update(alphaMode="MASK", alphaCutoff=.35)
header = json.dumps(asset, separators=(",", ":")).encode()
header += b" " * (-len(header) % 4)
chunks = struct.pack("<I4s", len(header), b"JSON") + header + raw[20+size:]
path.write_bytes(struct.pack("<4sII", b"glTF", 2, len(chunks)+12) + chunks)
