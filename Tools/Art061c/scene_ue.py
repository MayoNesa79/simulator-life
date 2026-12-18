"""Build matched photographic sets in the disposable Studio061c project."""
from pathlib import Path
import math
import os
import json
import struct
import unreal as u

root=Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve().parent
assert Path(u.Paths.get_project_file_path()).stem=="Studio061c"
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
portrait=os.environ.get("LIFE_PORTRAIT")=="1"

def cutout_copy(source):
    # Keep the UVs and RGBA images. Masked cards participate in the depth buffer.
    raw=source.read_bytes()
    size=struct.unpack_from("<I",raw,12)[0]
    asset=json.loads(raw[20:20+size])
    for material in asset["materials"]:
        if material["name"] in ("Pelo","Cejas","Pestanas"):
            material.update(alphaMode="MASK",alphaCutoff=.35)
    header=json.dumps(asset,separators=(",",":")).encode()
    header+=b" "*(-len(header)%4)
    chunks=struct.pack("<I4s",len(header),b"JSON")+header+raw[20+size:]
    result=source.with_stem(source.stem+"-masked")
    result.write_bytes(struct.pack("<4sII",b"glTF",2,len(chunks)+12)+chunks)
    return result
def spawn(cls,loc,rot=(0,0,0)):
    return actors.spawn_actor_from_class(cls,u.Vector(*loc),u.Rotator(roll=rot[0],pitch=rot[1],yaw=rot[2]))
for label in ("G","H","GSmile","HSmile"):
    task=u.AssetImportTask()
    source=root/(label[0]+("-smile.glb" if label.endswith("Smile") else "-preview.glb"))
    task.filename=str(cutout_copy(source) if portrait else source)
    task.destination_path="/Game/"+label+("Retrato" if portrait else "")
    task.automated=True;task.replace_existing=True;task.save=True
    if not u.EditorAssetLibrary.does_directory_exist(task.destination_path):
        u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    meshes=[u.load_asset(path) for path in u.EditorAssetLibrary.list_assets(task.destination_path) if "/StaticMeshes/" in path]
    meshes=[mesh for mesh in meshes if isinstance(mesh,u.StaticMesh)]
    if not meshes:raise ValueError("Sin mallas "+label)
    views=[("Sonrisa",12,88,153)] if label.endswith("Smile") else [
        ("Rostro",0,88,153),("Perfil",90,88,153),("TresCuartos",39,88,153),
        ("Frente",0,415,84),("Lateral",90,415,84),("Espalda",180,415,84),
        ("Tercera",161,505,96),("Detalle",12,58,154),("Primera",0,16,151)]
    for name,angle,distance,z in views:
        if os.environ.get("LIFE_STUDIO_VIEW") not in (None,name):
            continue
        path="/Game/"+label[0]+name+("LuzDia" if portrait else "")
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
        for loc,rot,power in [((90,160,230),(0,-35,-115),3.0),((-100,70,180),(0,-20,-40),1.5),((0,-90,160),(0,-40,80),1.0)]:
            light=spawn(u.DirectionalLight,loc,rot)
            light.light_component.set_editor_property("intensity",power)
            if portrait:
                light.light_component.set_editor_property("intensity",power*.65)
                light.light_component.set_editor_property("cast_shadows",power==3.0)
        if portrait:
            sky=spawn(u.SkyLight,(0,0,200))
            sky.light_component.set_editor_property("source_type",u.SkyLightSourceType.SLS_SPECIFIED_CUBEMAP)
            sky.light_component.set_editor_property("cubemap",u.load_asset("/Engine/EngineResources/GrayLightTextureCube"))
            sky.light_component.set_editor_property("intensity",1.25)

        a=math.radians(angle)
        backdrop=spawn(u.StaticMeshActor,(-220*math.sin(a),-220*math.cos(a),220),(0,0,-angle))
        backdrop.static_mesh_component.set_static_mesh(u.load_asset("/Engine/BasicShapes/Cube"))
        backdrop.set_actor_scale3d(u.Vector(14,.04,7))
        cam=spawn(u.CameraActor,(distance*math.sin(a),distance*math.cos(a),z),(0,0,-90-angle))
        if name=="Primera":
            cam.set_actor_rotation(u.Rotator(roll=0,pitch=-88,yaw=90),False)
        cam.camera_component.set_field_of_view(93 if name=="Primera" else 40)
        cam.camera_component.set_editor_property("constrain_aspect_ratio",False)
        cam.set_editor_property("auto_activate_for_player",u.AutoReceiveInput.PLAYER0)
        spawn(u.PlayerStart,(0,300,150))
        levels.save_current_level()
        u.log("ESTUDIO "+path+" "+str(len(meshes)))
