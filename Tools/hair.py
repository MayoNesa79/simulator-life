import unreal as u
m=u.load_asset('/Game/Eva/M_Pelo')
m.set_editor_property("used_with_skeletal_mesh",True)
u.MaterialEditingLibrary.recompile_material(m)
u.EditorAssetLibrary.save_loaded_asset(m,False)
