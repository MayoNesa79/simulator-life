param([string]$Root="$PSScriptRoot/..")
$ErrorActionPreference="Stop"
$source=Join-Path $Root 'Builds/0.5/Windows/LifeSimulator/Saved/Screenshots/Windows'
$dest=Join-Path $Root 'Screenshots/0.5'
New-Item -ItemType Directory -Force $dest | Out-Null
$images=@{
 0='Caminata';1='PrimeraPersona';3='Escaleras';5='Espalda';6='Agachada';7='Arrastre';8='Salto';10='Carrera';15='Sentada'
 18='Diario';19='Deporte';20='Casa';21='Trabajo';22='Rostro';23='Perfil';24='Chaqueta';25='Sombrero'
 27='PrimeraAgachada';28='PrimeraTumbada';32='Rampa';36='Descenso';41='Irregular';43='PasoLento';44='Trote';46='Trepa';48='PeloLargo';49='Retrato';50='Cabello';52='Lateral';54='Retroceso';57='MelenaCarrera';58='MelenaGiro';60='Frenada';62='PrimeraSentada';64='Tumbada';66='TresCuartos';67='PerfilCercano';68='Coral';69='CuerpoPosterior';70='Zoom'
}
foreach($i in $images.Keys){
 $file=Join-Path $source "Lab$i.png"
 $header=[System.IO.File]::ReadAllBytes($file)
 $width=$header[18]*256+$header[19]
 $height=$header[22]*256+$header[23]
 if($width -ne 1920 -or $height -ne 1080){throw "Lab$i tiene $width x $height"}
 Copy-Item -LiteralPath $file -Destination (Join-Path $dest ("{0:D2}-{1}.png" -f $i,$images[$i]))
}
Write-Output "$($images.Count) capturas a 1920 x 1080"
& "$PSScriptRoot/Verify.ps1" "$Root/Saved/Windows05.log"
$log=Get-Content -Raw "$Root/Saved/Windows05.log"
$metrics=[regex]::Matches($log,'METRIC (\d+) FPS=([\d.]+)') | ForEach-Object {
 [pscustomobject]@{Intervalo=[int]$_.Groups[1].Value;FPS=[double]::Parse($_.Groups[2].Value,[cultureinfo]::InvariantCulture)}
}
$metrics |Export-Csv "$Root/Docs/FPS05.csv" -NoTypeInformation
$metrics|Measure-Object FPS -Minimum -Maximum -Average

