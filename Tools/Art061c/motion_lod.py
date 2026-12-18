"""Bake a configurable hair spring and measure display meshes in the private studio."""
import json

import sys
from pathlib import Path

import bpy

label = sys.argv[-1]
root = Path.cwd()
studio = root / "Saved/Art061c"
report = root / "Screenshots/0.6.1c" / (label + ".json")
bpy.ops.wm.open_mainfile(filepath=str(studio / (label + ".blend")))
scene = bpy.context.scene
rig = bpy.data.objects["Rig"]
hair = bpy.data.objects["Pelo"].data.shape_keys
if "--lod-only" not in sys.argv:
    hair.animation_data_clear()
    spring = hair.key_blocks["Balanceo"]
    rig["RigidezPelo"] = 65.0
    rig["AmortiguacionPelo"] = 9.0
    displacement = velocity = 0.0
    previous = None
    for frame in range(1, 33):
        scene.frame_set(frame)
        angle = rig.pose.bones["head"].rotation_quaternion.angle
        angular_speed = (angle - previous) * scene.render.fps if previous is not None else 0
        previous = angle
        dt = 1 / (scene.render.fps * 4)
        for step in range(4):
            force = -rig["RigidezPelo"] * displacement - rig["AmortiguacionPelo"] * velocity
            velocity += (force - 50 * rig["IntensidadPelo"] * angular_speed) * dt
            displacement += velocity * dt
        spring.value = max(-1, min(1, displacement))
        spring.keyframe_insert("value", frame=frame)

    scene.frame_set(1)
    bpy.ops.wm.save_as_mainfile(filepath=str(studio / (label + ".blend")))
    for frame in range(1, 33):
        scene.frame_set(frame)
        scene.render.filepath = str(studio / label / f"{frame:03}.png")
        scene.render.resolution_percentage = 60
        scene.cycles.samples = 5
        bpy.ops.render.render(write_still=True)

scene.frame_set(1)
deps = bpy.context.evaluated_depsgraph_get()
sources = [o for o in scene.objects if o.type == "MESH"]
counts = {}
for level, fraction in [(1, .52), (2, .24)]:
    bpy.ops.object.select_all(action="DESELECT")
    copies = []
    count = 0
    for source in sources:
        data = bpy.data.meshes.new_from_object(source.evaluated_get(deps), depsgraph=deps)
        proxy = bpy.data.objects.new(source.name + "_LOD" + str(level), data)
        scene.collection.objects.link(proxy)
        proxy.matrix_world = source.matrix_world
        modifier = proxy.modifiers.new("Reduccion", "DECIMATE")
        modifier.ratio = fraction if source.name not in ("Iris", "Pestanas", "Cejas") else 1
        proxy.select_set(True)
        bpy.context.view_layer.update()
        evaluated = proxy.evaluated_get(deps)
        mesh = evaluated.to_mesh()
        mesh.calc_loop_triangles()
        count += len(mesh.loop_triangles)
        evaluated.to_mesh_clear()
        copies.append(proxy)
    bpy.ops.export_scene.gltf(filepath=str(studio / f"{label}-LOD{level}.glb"), use_selection=True,
                              export_apply=True, export_animations=False)
    counts[str(level)] = count
    for proxy in copies:
        bpy.data.objects.remove(proxy, do_unlink=True)
metadata = json.loads(report.read_text(encoding="utf8"))
metadata["triangulos_lod_estatico"] = counts
report.write_text(json.dumps(metadata, indent=2), encoding="utf8")
