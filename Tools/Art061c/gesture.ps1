$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/../..").Path
$dir="$root/Saved/Art061c"
$ue='C:/Program Files/Epic Games/UE_5.8/Engine/Binaries/Win64'
$encoder=Get-Command ffmpeg -ErrorAction SilentlyContinue
$ffmpeg=if($encoder){$encoder.Source}else{(Get-ChildItem "$root/Saved/py/imageio_ffmpeg/binaries/*.exe" | Select-Object -First 1).FullName}
$run="$dir/Gesto-"+[Guid]::NewGuid().ToString('N')
$argsLine='"{0}/Studio/Studio061c.uproject" -run=PythonScript -script="{1}/gesture_ue.py" -NullRHI -unattended -nosound -abslog="{2}/build.log"' -f $dir,$PSScriptRoot,$run
$build=Start-Process "$ue/UnrealEditor-Cmd.exe" -ArgumentList $argsLine -WindowStyle Hidden -Wait -PassThru
if($build.ExitCode){throw "Error de importación. Revisar $run/build.log"}
$commands=@(foreach($i in 0..31){'{0}:Shot' -f (321+2*$i)})
$commands+='400:open /Game/HGesto'
$commands+=@(foreach($i in 0..31){'{0}:Shot' -f (721+2*$i)})
$argsLine='"{0}/Studio/Studio061c.uproject" /Game/GGesto -game -RenderOffscreen -dx11 -ForceRes -ResX=960 -ResY=600 -windowed -nosound -unattended -benchmark -fps=32 -UserDir="{1}" -abslog="{1}/test.log" -csvCaptureFrames=790 -ExitAfterCsvProfiling -csvExecCmds="{2}" -ExecCmds="r.ScreenPercentage 100"' -f $dir,$run,($commands -join ',')
$game=Start-Process "$ue/UnrealEditor.exe" -ArgumentList $argsLine -WindowStyle Hidden -Wait -PassThru
if($game.ExitCode){throw "Error de captura. Revisar $run/test.log"}
$frames=@(Get-ChildItem $run -Recurse -Filter ScreenShot*.png | Sort-Object Name)
if($frames.Count -ne 64){throw "Se capturaron $($frames.Count) fotogramas de 64"}
foreach($i in 0..1){
    $label=@('G','H')[$i]
    & $ffmpeg -loglevel error -y -framerate 16 -start_number ($i*32) -i "$($frames[0].DirectoryName)/ScreenShot%05d.png" -frames:v 32 -pix_fmt yuv420p "$root/Screenshots/0.6.1c/UE-$label-gesto.mp4"
    if($LASTEXITCODE){throw "No se pudo codificar el gesto $label"}
}
