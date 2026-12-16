import unreal as u
asset=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
root='/Game/Eva05'
for key in ['Kneel','Perch','Vault','Land']:
    name='AM_'+key
    if asset.does_asset_exist(root+'/'+name):continue
    source=asset.load_asset(root+'/Eva/SkeletalMeshes/Eva'+key)
    factory=u.AnimMontageFactory()
    factory.set_editor_property('target_skeleton',source.get_editor_property('skeleton'))
    factory.set_editor_property('source_animation',source)
    montage=tools.create_asset(name,root,u.AnimMontage,factory)
    assert montage and montage.get_play_length()>0,key
    asset.save_loaded_asset(montage,False)
