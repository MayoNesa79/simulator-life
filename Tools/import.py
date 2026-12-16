import unreal as u
import os
task=u.AssetImportTask()
task.filename=os.path.abspath(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())+'/Ana.glb')
task.destination_path='/Game/Ana'
task.automated=True
task.replace_existing=True
task.save=True
u.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
u.log(str(task.imported_object_paths))
