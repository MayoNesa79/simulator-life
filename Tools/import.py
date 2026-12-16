import unreal as u
import os
task=u.AssetImportTask()
task.filename=os.path.abspath(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())+'/Eva.glb')
task.destination_path='/Game/Eva05'
task.automated=True
task.replace_existing=True
task.save=True
u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
u.log(str(task.imported_object_paths))
for i in [1,2]:
    t=u.AssetImportTask()
    t.filename=os.path.abspath(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())+'/SkinPalette'+str(i)+'.png')
    t.destination_path='/Game/Eva05'
    t.automated=t.replace_existing=t.save=True
    u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([t])
mat=None if u.EditorAssetLibrary.does_asset_exist('/Game/Eva05/M_Pelo') else u.AssetToolsHelpers.get_asset_tools().create_asset("M_Pelo","/Game/Eva05",u.Material,u.MaterialFactoryNew())
if mat:
    edit=u.MaterialEditingLibrary
    mat.set_editor_property("blend_mode",u.BlendMode.BLEND_MASKED)
    mat.set_editor_property("two_sided",True)
    mat.set_editor_property('used_with_skeletal_mesh',True)
    tex=edit.create_material_expression(mat,u.MaterialExpressionTextureSampleParameter2D,-700,0)
    tex.set_editor_property("parameter_name","Mapa")
    tex.set_editor_property("texture",u.load_asset('/Game/Eva05/Eva/Textures/Hair0Map'))
    tint=edit.create_material_expression(mat,u.MaterialExpressionVectorParameter,-700,250)
    tint.set_editor_property("parameter_name","Tono")
    tint.set_editor_property("default_value",u.LinearColor(1,1,1,1))
    mix=edit.create_material_expression(mat,u.MaterialExpressionMultiply,-300,0)
    edit.connect_material_expressions(tex,"RGB",mix,"A")
    edit.connect_material_expressions(tint,"",mix,"B")
    edit.connect_material_property(mix,"",u.MaterialProperty.MP_BASE_COLOR)
    edit.connect_material_property(tex,"A",u.MaterialProperty.MP_OPACITY_MASK)
    mat.set_editor_property("opacity_mask_clip_value",.27)
    for prop,value in [(u.MaterialProperty.MP_ROUGHNESS,.58),(u.MaterialProperty.MP_SPECULAR,.29)]:
        c=edit.create_material_expression(mat,u.MaterialExpressionConstant,-250,450+int(value*250))
        c.set_editor_property('r',value)
        edit.connect_material_property(c,"",prop)
    edit.recompile_material(mat)
    u.EditorAssetLibrary.save_loaded_asset(mat)
