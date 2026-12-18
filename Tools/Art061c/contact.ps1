$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$dir=(Resolve-Path "$PSScriptRoot/../../Screenshots/0.6.1c").Path
$sheet=[Drawing.Bitmap]::new(1312,848)
$g=[Drawing.Graphics]::FromImage($sheet)
$g.Clear([Drawing.Color]::FromArgb(30,32,35))
$g.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$font=[Drawing.Font]::new('Segoe UI',16)
try {
    $rows=@('G','H')
    foreach($i in 0..1){
        $id=$rows[$i]
        $top=12+420*$i
        $caption=if($id -eq 'G'){'G   /   estilización moderada'}else{'H   /   estilización acentuada'}
        $g.DrawString($caption,$font,[Drawing.Brushes]::White,16,$top)
        $left=16
        foreach($name in 'tres-cuartos','perfil','frente','UE'){
            $file=if($name -eq 'UE'){"LuzDia/${id}Rostro.png"}else{"$id-$name.png"}
            $image=[Drawing.Image]::FromFile("$dir/$file")
            try{
                if($name -eq 'UE'){
                    $src=[Drawing.Rectangle]::new([int](($image.Width-$image.Height)/2),0,$image.Height,$image.Height)
                    $dest=[Drawing.Rectangle]::new($left,$top+40,365,365)
                    $g.DrawImage($image,$dest,$src,[Drawing.GraphicsUnit]::Pixel)
                }else{
                    $g.DrawImage($image,$left,$top+40,304,365)
                }
            }finally{$image.Dispose()}
            $left+=307
        }
    }
    $sheet.Save("$dir/Comparacion.png",[Drawing.Imaging.ImageFormat]::Png)
}finally{$font.Dispose();$g.Dispose();$sheet.Dispose()}
