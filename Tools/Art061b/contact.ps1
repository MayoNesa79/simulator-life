$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$root=(Resolve-Path "$PSScriptRoot/../..").Path
$sheet=[Drawing.Bitmap]::new(1500,1390)
$g=[Drawing.Graphics]::FromImage($sheet)
$g.Clear([Drawing.Color]::FromArgb(36,36,39))
$g.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$title=[Drawing.Font]::new('Segoe UI',19)
$font=[Drawing.Font]::new('Segoe UI',12)
$g.DrawString('Simulator Life    /    Estudios de protagonista en Blender', $title,[Drawing.Brushes]::White,20,10)
$labels=@('A   Rocketbox 01','B   Rocketbox 04','C   Rocketbox 08','E   Estudio de rizos','F   Estudio VRM')
for($i=0;$i -lt 5;$i++){
    $c=@('A','B','C','E','F')[$i]
    $folder=if($i -lt 3){'0.6.1'}else{'0.6.1b'}
    $x=$i*300
    $g.DrawString($labels[$i],$font,[Drawing.Brushes]::White,$x+10,62)
    $row=0
    foreach($view in 'tres-cuartos','perfil','frente','tercera'){
        $image=[Drawing.Image]::FromFile("$root/Screenshots/$folder/$c-$view.png")
        try{
            $height=310
            $width=[int]($height*$image.Width/$image.Height)
            $g.DrawImage($image,$x+[int]((300-$width)/2),94+320*$row,$width,$height)
        }finally{$image.Dispose()}
        $row++
    }
}
$g.DrawString('Tres cuartos  /  perfil  /  cuerpo  /  distancia de tercera persona.   D pendiente de MetaHuman Creator Core Data.', $font,[Drawing.Brushes]::White,20,1360)
$sheet.Save("$root/Screenshots/0.6.1b/Comparacion.png",[Drawing.Imaging.ImageFormat]::Png)
$font.Dispose();$title.Dispose();$g.Dispose();$sheet.Dispose()
