"""Build four photographic sets in the disposable Studio061b project."""
from pathlib import Path
import unreal as u

root=Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve().parent
assert Path(u.Paths.get_project_file_path()).stem=="Studio061b"
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
def spawn(cls,loc,rot=(0,0,0)):
    return actors.spawn_actor_from_class(cls,u.Vector(*loc),u.Rotator(roll=rot[0],pitch=rot[1],yaw=rot[2]))
for label in "EF":
    task=u.AssetImportTask()
    task.filename=str(root/(label+"-preview.glb"))
    task.destination_path="/Game/"+label
    task.automated=True;task.replace_existing=True;task.save=True
    if not u.EditorAssetLibrary.does_directory_exist("/Game/"+label):
        u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    meshes=[u.load_asset(path) for path in u.EditorAssetLibrary.list_assets("/Game/"+label) if "/StaticMeshes/" in path]
    meshes=[mesh for mesh in meshes if isinstance(mesh,u.StaticMesh)]
    if not meshes:raise ValueError("Sin mallas "+label)
    for near in (True,False):
        path="/Game/"+label+("Cara" if near else "Cuerpo")
        if u.EditorAssetLibrary.does_asset_exist(path):
            levels.load_level(path)
            for actor in actors.get_all_level_actors():
                if isinstance(actor,(u.StaticMeshActor,u.Light,u.CameraActor,u.PlayerStart)):
                    actors.destroy_actor(actor)
        else:
            levels.new_level(path)
        for mesh in meshes:
            a=spawn(u.StaticMeshActor,(0,0,0))
            a.static_mesh_component.set_static_mesh(mesh)
        floor=spawn(u.StaticMeshActor,(0,0,-2))
        floor.static_mesh_component.set_static_mesh(u.load_asset("/Engine/BasicShapes/Cube"))
        floor.set_actor_scale3d(u.Vector(8,8,.04))
        wall=spawn(u.StaticMeshActor,(0,-200,200))
        wall.static_mesh_component.set_static_mesh(u.load_asset("/Engine/BasicShapes/Cube"))
        wall.set_actor_scale3d(u.Vector(9,.05,5))
        for loc,rot,power in [((150,-160,230),(0,-38,145),3.0),((100,90,180),(0,-25,-145),1.6)]:
            light=spawn(u.DirectionalLight,loc,rot)
            light.light_component.set_editor_property("intensity",power)
        cam=spawn(u.CameraActor,(26 if near else 60,110 if near else 400,(162 if label=="E" else 144) if near else 88),(0,0,-103 if near else -98.5))
        cam.camera_component.set_field_of_view(40 if near else 48)
        cam.camera_component.set_editor_property("constrain_aspect_ratio",False)
        cam.set_editor_property("auto_activate_for_player",u.AutoReceiveInput.PLAYER0)
        spawn(u.PlayerStart,(0,300,150))
        levels.save_current_level()
        u.log("ESTUDIO "+path+" "+str(len(meshes)))
