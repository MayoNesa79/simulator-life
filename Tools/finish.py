import unreal as u
root='/Game/Eva05'
asset=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
edit=u.MaterialEditingLibrary
mp=u.MaterialProperty
def surface(name,texture,rough,spec,skin=False):
    m=asset.load_asset(root+'/'+name) if asset.does_asset_exist(root+'/'+name) else tools.create_asset(name,root,u.Material,u.MaterialFactoryNew())
    edit.delete_all_material_expressions(m)
    m.set_editor_property('used_with_skeletal_mesh',True)
    def node(cls,x,y):
        return edit.create_material_expression(m,cls,x,y)
    def number(value,prop,y):
        n=node(u.MaterialExpressionConstant,-230,y)
        n.set_editor_property('r',value)
        edit.connect_material_property(n,'',prop)
    tex=node(u.MaterialExpressionTextureSampleParameter2D,-790,0)
    tex.set_editor_property('parameter_name','Piel')
    tex.set_editor_property('texture',asset.load_asset(root+'/Eva/Textures/'+texture))
    edit.connect_material_property(tex,'RGB',mp.MP_BASE_COLOR)
    number(rough,mp.MP_ROUGHNESS,220)
    number(spec,mp.MP_SPECULAR,360)
    if skin:
        m.set_editor_property('shading_model',u.MaterialShadingModel.MSM_SUBSURFACE)
        color=node(u.MaterialExpressionConstant3Vector,-650,480)
        color.set_editor_property('constant',u.LinearColor(.42,.125,.075,1))
        mult=node(u.MaterialExpressionMultiply,-340,570)
        edit.connect_material_expressions(tex,'RGB',mult,'A')
        edit.connect_material_expressions(color,'',mult,'B')
        edit.connect_material_property(mult,'',mp.MP_SUBSURFACE_COLOR)
        number(.86,mp.MP_OPACITY,670)
    else:
        glint=node(u.MaterialExpressionMultiply,-450,-240)
        glint.set_editor_property('const_b',.095)
        edit.connect_material_expressions(tex,'RGB',glint,'A')
        edit.connect_material_property(glint,'',mp.MP_EMISSIVE_COLOR)
    edit.recompile_material(m)
    asset.save_loaded_asset(m,False)
def detail(name,tint,opacity):
    key='M_'+name
    m=asset.load_asset(root+'/'+key) if asset.does_asset_exist(root+'/'+key) else tools.create_asset(key,root,u.Material,u.MaterialFactoryNew())
    edit.delete_all_material_expressions(m)
    m.set_editor_property('used_with_skeletal_mesh',True)
    m.set_editor_property('two_sided',True)
    m.set_editor_property('blend_mode',u.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property('shading_model',u.MaterialShadingModel.MSM_UNLIT)
    tex=edit.create_material_expression(m,u.MaterialExpressionTextureSample,-800,30)
    tex.set_editor_property('texture',asset.load_asset(root+'/Eva/Textures/'+name+'Map'))
    color=edit.create_material_expression(m,u.MaterialExpressionConstant3Vector,-400,-110)
    color.set_editor_property('constant',u.LinearColor(*tint,1))
    edit.connect_material_property(color,'',mp.MP_EMISSIVE_COLOR)
    alpha=edit.create_material_expression(m,u.MaterialExpressionMultiply,-380,170)
    alpha.set_editor_property('const_b',opacity)
    edit.connect_material_expressions(tex,'A',alpha,'A')
    edit.connect_material_property(alpha,'',mp.MP_OPACITY)
    edit.recompile_material(m)
    asset.save_loaded_asset(m,False)
detail('Brows',(.045,.020,.012),1.18)
detail('Lashes',(.013,.007,.005),1.06)
surface('M_Iris','EyesMap',.21,.56)
surface('M_Piel','Skin0Map',.63,.29,True)
mesh=asset.load_asset(root+'/Eva/SkeletalMeshes/Eva')
sk=mesh.get_editor_property('skeleton')
if not asset.does_asset_exist(root+'/ABP_Eva'):
    factory=u.AnimBlueprintFactory()
    factory.set_editor_property('parent_class',u.load_class(None,'/Script/LifeSimulator.LifeAnim'))
    factory.set_editor_property('target_skeleton',sk)
    bp=tools.create_asset('ABP_Eva',root,u.AnimBlueprint,factory)
    if bp:
        u.BlueprintEditorLibrary.compile_blueprint(bp)
        asset.save_loaded_asset(bp,False)
sub=u.get_editor_subsystem(u.SkeletalMeshEditorSubsystem)
u.log('LOD methods '+str([a for a in dir(sub) if 'lod' in a]))
if hasattr(sub,'regenerate_lod'):
    u.log('LOD result '+str(sub.regenerate_lod(mesh,3,True,False)))
    asset.save_loaded_asset(mesh,False)
if not asset.does_asset_exist(root+'/BS_Paso'):
    factory=u.BlendSpaceFactory1D()
    factory.set_editor_property('target_skeleton',sk)
    gait=tools.create_asset('BS_Paso',root,u.BlendSpace1D,factory)
    sequences=[asset.load_asset(root+'/Eva/SkeletalMeshes/Eva'+k) for k in ('Idle','Slow','Walk','Jog','Run')]
    assert u.LifeAnim.configure_gait(gait,sequences)
    asset.save_loaded_asset(gait,False)
