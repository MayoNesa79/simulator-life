param([string[]]$Levels=@('GRostro','HRostro','GFrente','HFrente','GTresCuartos','HTresCuartos','GPerfil','HPerfil','GLateral','HLateral','GEspalda','HEspalda','GTercera','HTercera','GDetalle','HDetalle','GSonrisa','HSonrisa','GPrimera','HPrimera'), [int]$Frames=600)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/../..").Path
$dir="$root/Saved/Art061c"
$unreal='C:/Program Files/Epic Games/UE_5.8/Engine/Binaries/Win64/UnrealEditor.exe'
foreach($level in $Levels){
    $map="$dir/Studio/Content/$level.umap"
    if(!(Test-Path $map)){throw "Falta $map"}
    $run="$dir/run-$level-"+[Guid]::NewGuid().ToString('N').Substring(0,6)
    New-Item -ItemType Directory $run|Out-Null
    $argsLine='"{0}/Studio/Studio061c.uproject" /Game/{1} -game -RenderOffscreen -dx11 -ForceRes -ResX=1920 -ResY=1200 -windowed -nosound -unattended -NoSplash -UserDir="{2}" -abslog="{2}/test.log" -csvCaptureFrames={3} -ExitAfterCsvProfiling -csvExecCmds="300:Shot" -ExecCmds="r.ScreenPercentage 87,t.MaxFPS 60,r.VSync 0,sg.ShadowQuality 2"' -f $dir,$level,$run,$Frames
    $p=Start-Process $unreal -ArgumentList $argsLine -WindowStyle Hidden -PassThru -Wait
    if($p.ExitCode){throw "Error UE $($p.ExitCode)"}
    $shot=Get-ChildItem $run -Recurse -Filter '*.png'|Sort-Object Length -Descending|Select-Object -First 1
    if(!$shot){throw "Falta captura en $run"}
    Copy-Item $shot.FullName "$root/Screenshots/0.6.1c/UE-$level.png"
    $csv=Get-ChildItem $run -Recurse -Filter '*.csv'|Select-Object -First 1
    if(!$csv){throw "Falta CSV en $run"}
    $lines=[IO.File]::ReadAllLines($csv.FullName)
    $idx=[Array]::IndexOf($lines[0].Split(','),'FrameTime')
    if($idx -lt 0){throw 'Falta FrameTime'}
    $values=@(for($i=351;$i -lt $Frames-2;$i++){
        $fields=$lines[$i].Split(',')
        [double]::Parse($fields[$idx],[Globalization.CultureInfo]::InvariantCulture)
    })|Sort-Object
    $m=$values|Measure-Object -Average -Maximum
    [pscustomobject]@{map=$level;frames=$values.Count;fps=1000/$m.Average;minFPS=1000/$m.Maximum;p95ms=$values[[Math]::Ceiling(.95*$values.Count)-1];p99ms=$values[[Math]::Ceiling(.99*$values.Count)-1];under45=(@($values|Where-Object {$_ -gt (1000/45)}).Count)}|ConvertTo-Json|Set-Content "$root/Screenshots/0.6.1c/UE-$level.json"
}
