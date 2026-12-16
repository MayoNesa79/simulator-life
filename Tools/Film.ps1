param([string]$Root="$PSScriptRoot/..")
$ErrorActionPreference='Stop'
$binary=Get-ChildItem "$Root/Saved/py/imageio_ffmpeg/binaries/ffmpeg*.exe"|Select-Object -First 1
$folder="$Root/Builds/0.4/Windows/LifeSimulator/Saved/Screenshots/Windows"
$frames=Get-ChildItem "$folder/Film????.png"
if($frames.Count -lt 390){throw "Faltan fotogramas. Solo hay $($frames.Count)"}
$out="$Root/Screenshots/0.4/Movimiento.mp4"
& $binary.FullName -loglevel error -y -framerate 24 -i "$folder/Film%04d.png" -an -c:v libx264 -crf 16 -pix_fmt yuv420p -movflags +faststart $out
if($LASTEXITCODE){throw 'Error de codificación'}
& $binary.FullName -v error -i $out -f null -
if($LASTEXITCODE){throw 'Error de lectura del vídeo'}
Get-Item $out|Select-Object Name,Length
$frames.Count
