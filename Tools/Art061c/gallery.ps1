param([int]$FramesPerMap=340)
$ErrorActionPreference='Stop'
if($FramesPerMap -lt 250){throw 'Se requieren al menos 250 fotogramas por mapa'}
$root=(Resolve-Path "$PSScriptRoot/../..").Path
$dir="$root/Saved/Art061c"
$out="$root/Screenshots/0.6.1c/LuzDia"
$run="$dir/Galeria-"+[Guid]::NewGuid().ToString('N')
$ue='C:/Program Files/Epic Games/UE_5.8/Engine/Binaries/Win64'
if(!(Test-Path "$dir/Studio/Studio061c.uproject")){
    New-Item "$dir/Studio/Config" -ItemType Directory -Force | Out-Null
    $descriptor=@{FileVersion=3;EngineAssociation='5.8';Plugins=@(@{Name='PythonScriptPlugin';Enabled=$true},@{Name='EditorScriptingUtilities';Enabled=$true})}
    $descriptor | ConvertTo-Json -Depth 3 | Set-Content "$dir/Studio/Studio061c.uproject" -Encoding ascii
    @('[SystemSettings]','r.DefaultFeature.AutoExposure=0','r.DefaultFeature.MotionBlur=0','r.DynamicGlobalIlluminationMethod=0','r.Shadow.Virtual.Enable=0','r.AntiAliasingMethod=2') | Set-Content "$dir/Studio/Config/DefaultEngine.ini" -Encoding ascii
}
$env:LIFE_PORTRAIT='1'
$argsLine='"{0}/Studio/Studio061c.uproject" -run=PythonScript -script="{1}/scene_ue.py" -NullRHI -unattended -nosound -abslog="{2}/build.log"' -f $dir,$PSScriptRoot,$run
$build=Start-Process "$ue/UnrealEditor-Cmd.exe" -ArgumentList $argsLine -WindowStyle Hidden -Wait -PassThru
if($build.ExitCode){throw "El estudio no se pudo construir. Revisar $run/build.log"}
$maps=@(foreach($view in 'Rostro','TresCuartos','Perfil','Detalle','Sonrisa','Frente','Lateral','Espalda','Tercera','Primera'){
    foreach($id in 'G','H'){"$id${view}LuzDia"}
})
$commands=@(for($i=0;$i -lt $maps.Count;$i++){
    $frame=$i*$FramesPerMap
    if($i){'{0}:open /Game/{1}' -f $frame,$maps[$i]}
    '{0}:Shot' -f ($frame+100)
})
$argsLine='"{0}/Studio/Studio061c.uproject" /Game/{1} -game -RenderOffscreen -dx11 -ForceRes -ResX=1920 -ResY=1200 -windowed -nosound -unattended -UserDir="{2}" -abslog="{2}/test.log" -csvCaptureFrames={3} -ExitAfterCsvProfiling -csvExecCmds="{4}" -ExecCmds="r.ScreenPercentage 100,t.MaxFPS 60,r.VSync 0,sg.ShadowQuality 2"' -f $dir,$maps[0],$run,($maps.Count*$FramesPerMap),($commands -join ',')
$game=Start-Process "$ue/UnrealEditor.exe" -ArgumentList $argsLine -WindowStyle Hidden -Wait -PassThru
if($game.ExitCode){throw "Unreal terminó con código $($game.ExitCode)"}
$shots=@(Get-ChildItem $run -Recurse -Filter ScreenShot*.png | Sort-Object Name)
$log=Get-Content "$run/test.log" -Raw
$travel=@([regex]::Matches($log,'LogNet: Browse: /Game/([A-Za-z]+)') | ForEach-Object {$_.Groups[1].Value})
if(($maps -join ',') -ne ($travel -join ',') -or $shots.Count -ne $maps.Count){throw 'Las cámaras visitadas y las capturas no corresponden a la secuencia'}
$csv=Get-ChildItem $run -Recurse -Filter 'Profile*.csv' | Select-Object -First 1
$lines=[IO.File]::ReadAllLines($csv.FullName)
$idx=[Array]::IndexOf($lines[0].Split(','),'FrameTime')
if($idx -lt 0){throw 'Falta FrameTime en el perfil de Unreal'}
New-Item -Path $out -ItemType Directory -Force | Out-Null
$result=for($i=0;$i -lt $maps.Count;$i++){
    $name=$maps[$i].Replace('LuzDia','')
    Copy-Item $shots[$i].FullName "$out/$name.png"
    $times=@(for($j=141;$j -lt $FramesPerMap-2;$j++){
        $line=$lines[$i*$FramesPerMap+$j].Split(',')
        [double]::Parse($line[$idx],[Globalization.CultureInfo]::InvariantCulture)
    }) | Sort-Object
    $stats=$times | Measure-Object -Average -Maximum
    [pscustomobject]@{vista=$name;muestras=$times.Count;fps=1000/$stats.Average;minFPS=1000/$stats.Maximum;p95ms=$times[[Math]::Ceiling(.95*$times.Count)-1];bajo45=@($times | Where-Object {$_ -gt (1000/45)}).Count}
}
$result | ConvertTo-Json | Set-Content "$out/Mediciones.json" -Encoding utf8
