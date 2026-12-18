"""Run with -ExecutePythonScript in the disposable Studio061d project."""
from pathlib import Path
import json
import time
import unreal as u

assert Path(u.Paths.get_project_file_path()).stem == "Studio061d"
studio = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())).resolve()
tools = u.AssetToolsHelpers.get_asset_tools()
sub = u.get_editor_subsystem(u.MetaHumanCharacterEditorSubsystem)
editors = u.get_editor_subsystem(u.AssetEditorSubsystem)
_, name = tools.create_unique_asset_name("/Game/Validacion/PruebaCreator", "")
character = tools.create_asset(name, "/Game/Validacion", u.MetaHumanCharacter,
                               u.MetaHumanCharacterFactoryNew())
assert character and sub.try_add_object_to_edit(character)
constraints = list(sub.get_body_constraints(character))
height = next(c for c in constraints if str(c.name).lower() == "height")
height.is_active = True
height.target_measurement = 165.0
sub.set_body_constraints(character, constraints)
sub.commit_body_state(character)
points = sub.get_face_landmarks(character)
assert len(points) > 0
sub.translate_face_landmarks(character, [0], [u.Vector(0, 0, .1)])
sub.commit_face_state(character)
delta = (sub.get_face_landmarks(character)[0] - points[0]).length()
assert delta > 0
wardrobe = character.internal_collection
for slot, path in [
    ("Outfits", "/MetaHumanCharacter/Optional/Clothing/WI_DefaultGarment"),
    ("Hair", "/MetaHumanCharacter/Optional/Grooms/Bindings/Hair/WI_Hair_M_BobStraight"),
]:
    item = u.load_asset(path)
    assert item, path
    key = wardrobe.try_add_item_from_wardrobe_item(slot, item)
    assert wardrobe.default_instance.try_add_slot_selection(
        u.MetaHumanPipelineSlotSelection(slot_name=slot, selected_item=key))
sub.assemble_for_preview(character)
assert u.EditorAssetLibrary.save_loaded_asset(character, False)
sub.remove_object_to_edit(character)
assert editors.open_editor_for_assets([character])
assert sub.is_object_added_for_editing(character)
readback = next(c for c in sub.get_body_constraints(character) if str(c.name).lower()=="height")
u.log(f"ALTURA tras reabrir: {readback.target_measurement} activa={readback.is_active}")
assert readback.is_active and abs(readback.target_measurement - 165) < .01
actor = sub.spawn_meta_human_actor(character)
assert actor
meshes = [c.get_name() for c in actor.get_components_by_class(u.SkeletalMeshComponent)
          if c.get_skeletal_mesh_asset()]
assert meshes
result = dict(asset=character.get_path_name(), restricciones=len(constraints),
              altura_solicitada_cm=165, altura_releida_cm=readback.target_measurement,
              altura_activa=readback.is_active, puntos_faciales=len(points),
              desplazamiento_facial_cm=delta, mallas_previsualizadas=meshes,
              preparado_para_ensamblar=sub.can_build_meta_human(character, False))
(studio.parent / "resultado.json").write_text(json.dumps(result, indent=2), encoding="utf8")
actors = u.get_editor_subsystem(u.EditorActorSubsystem)
origin = actor.get_actor_location()
focus = origin + u.Vector(0, 0, 143)
eye = focus + u.Vector(12, 120, 3)
capture = actors.spawn_actor_from_class(u.SceneCapture2D, eye, u.MathLibrary.find_look_at_rotation(eye, focus))
light = actors.spawn_actor_from_class(u.DirectionalLight, eye, u.Rotator(pitch=-28,yaw=-105))
light.light_component.set_editor_property("intensity", 3.5)
component = capture.capture_component2d
target = u.RenderingLibrary.create_render_target2d(actor, 720, 720, u.TextureRenderTargetFormat.RTF_RGBA8)
component.texture_target = target
component.capture_source = u.SceneCaptureSource.SCS_FINAL_COLOR_LDR
component.fov_angle = 38
u.EditorPythonScripting.set_keep_python_script_alive(True)
start = time.monotonic()

def capture_ready(_delta):
    if time.monotonic() - start < 25:
        return
    u.unregister_slate_post_tick_callback(handle)
    try:
        u.AutomationLibrary.finish_loading_before_screenshot()
        component.capture_scene()
        u.RenderingLibrary.export_render_target(actor, target, str(studio.parent), "Preview.png")
        u.log("CREATOR_VERIFICADO " + str(result))
    finally:
        u.EditorPythonScripting.set_keep_python_script_alive(False)
        u.SystemLibrary.quit_editor()

handle = u.register_slate_post_tick_callback(capture_ready)
