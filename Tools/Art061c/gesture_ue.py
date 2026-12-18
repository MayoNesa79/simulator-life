"""Play the exported Blender gesture on an isolated Unreal skeletal actor."""
from pathlib import Path

import unreal as u

assert Path(u.Paths.get_project_file_path()).stem == "Studio061c"
studio = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve().parent
levels = u.get_editor_subsystem(u.LevelEditorSubsystem)
actors = u.get_editor_subsystem(u.EditorActorSubsystem)

for label in ("G", "H"):
    folder = "/Game/" + label + "RigVestido"
    task = u.AssetImportTask()
    task.filename = str(studio / (label + "-rig.glb"))
    task.destination_path = folder
    task.automated = True
    task.save = True
    if not u.EditorAssetLibrary.does_directory_exist(folder):
        u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    assets = [u.load_asset(path) for path in u.EditorAssetLibrary.list_assets(folder)]
    meshes = [asset for asset in assets if isinstance(asset, u.SkeletalMesh)]
    clips = [asset for asset in assets if isinstance(asset, u.AnimSequence)]
    if not meshes or not clips:
        raise RuntimeError(f"{label}: {len(meshes)} mallas y {len(clips)} secuencias")
    path = "/Game/" + label + "Gesto"
    if u.EditorAssetLibrary.does_asset_exist(path):
        levels.load_level(path)
    else:
        levels.new_level_from_template(path, "/Game/" + label + "RostroLuzDia")
    for actor in actors.get_all_level_actors():
        if isinstance(actor, u.SkeletalMeshActor):
            actors.destroy_actor(actor)
        elif isinstance(actor, u.StaticMeshActor):
            mesh = actor.static_mesh_component.static_mesh
            if mesh and mesh.get_path_name().startswith("/Game/"):
                actors.destroy_actor(actor)
        elif isinstance(actor, u.CameraActor):
            actor.set_actor_location(u.Vector(0, 138, 143), False, False)
    for mesh in meshes:
        clip = next(clip for clip in clips if clip.get_name().endswith("Rig") and clip.get_editor_property("skeleton") == mesh.get_editor_property("skeleton"))
        actor = actors.spawn_actor_from_class(u.SkeletalMeshActor, u.Vector(0,0,0))
        component = actor.skeletal_mesh_component
        component.set_skeletal_mesh_asset(mesh)
        component.set_animation_mode(u.AnimationMode.ANIMATION_SINGLE_NODE)
        playback = u.SingleAnimationPlayData()
        playback.set_editor_property("anim_to_play", clip)
        component.set_editor_property("animation_data", playback)
        u.log(f"GESTO {mesh.get_name()} {clip.get_name()} {clip.get_play_length():.3f}s")
    levels.save_current_level()
