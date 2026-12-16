param([string]$Root="$PSScriptRoot/..")
$ErrorActionPreference='Stop'
$path=Join-Path $Root 'Saved/Circuito04.log'
& "$PSScriptRoot/Verify.ps1" $path
$raw=Get-Content $path -Raw
$mem=[regex]::Matches($raw,'RAM (\d+) workingMiB=([\d.]+) peakMiB=([\d.]+)')
$frames=[regex]::Matches($raw,'METRIC (\d+) FPS=([\d.]+)')
if($frames.Count -ne 68 -or $mem.Count -ne 68){throw 'Circuito incompleto'}
$metrics=for($i=0;$i -lt 68;$i++){
 if([int]$mem[$i].Groups[1].Value -ne $i -or [int]$frames[$i].Groups[1].Value -ne $i){throw 'Muestra desordenada'}
 [pscustomobject]@{Intervalo=$i; FPS=[double]$frames[$i].Groups[2].Value; MiB=[double]$mem[$i].Groups[2].Value; PicoMiB=[double]$mem[$i].Groups[3].Value}
}
$metrics|Export-Csv "$Root/Docs/Circuito04.csv" -NoTypeInformation
$metrics|Measure-Object FPS -Minimum -Maximum -Average
$metrics|Select-Object -First 52|Measure-Object FPS -Minimum -Maximum -Average
$metrics|Measure-Object MiB,PicoMiB -Minimum -Maximum -Average
($raw -split '\r?\n'|Where-Object {$_ -match 'FRAMETIME n='})|Tee-Object "$Root/Docs/Tiempos04.txt"
$contacts=[regex]::Matches($raw,'CONTACT (\d+) (\w+) gap=([-\d.]+) normalZ=([\d.]+)')|ForEach-Object {
 [pscustomobject]@{Intervalo=[int]$_.Groups[1].Value; Pie=$_.Groups[2].Value; DistanciaCm=[double]$_.Groups[3].Value; NormalZ=[double]$_.Groups[4].Value}
}
$contacts|Export-Csv "$Root/Docs/Contactos04.csv" -NoTypeInformation
$contacts|Group-Object Intervalo|ForEach-Object {
 $stats=$_.Group|Measure-Object DistanciaCm -Minimum -Maximum
 "Tramo $($_.Name) n=$($_.Count) min=$($stats.Minimum) max=$($stats.Maximum)"
}
$wrists=[regex]::Matches($raw,'LEDGE t=([\d.]+) leftZ=([-\d.]+) rightZ=([-\d.]+) leftX=([-\d.]+) rightX=([-\d.]+)')|ForEach-Object {
 [pscustomobject]@{Tiempo=[double]$_.Groups[1].Value;AlturaIzq=[double]$_.Groups[2].Value;AlturaDer=[double]$_.Groups[3].Value;AvanceIzq=[double]$_.Groups[4].Value;AvanceDer=[double]$_.Groups[5].Value}
}
$wrists|Export-Csv "$Root/Docs/Apoyo04.csv" -NoTypeInformation
$wrists|Sort-Object AlturaIzq|Select-Object -First 1|Format-List
