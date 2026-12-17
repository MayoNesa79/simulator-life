$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$folder = Join-Path $PSScriptRoot '../Screenshots/0.6.1'
$views = 'rostro','perfil','tres-cuartos','frente','lateral','espalda','detalle','ropa','tercera'
$sheet = [Drawing.Bitmap]::new(1620, 764)
$graphics = [Drawing.Graphics]::FromImage($sheet)
$graphics.Clear([Drawing.Color]::FromArgb(33,35,37))
$font = [Drawing.Font]::new('Segoe UI',12)
$graphics.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
$graphics.DrawString('Simulator Life   /   Estudios de personaje   /   Blender 4.3', $font, [Drawing.Brushes]::White, 10, 6)
$row = 0
foreach ($candidate in 'A','B','C') {
    $col = 0
    foreach ($view in $views) {
        $image = [Drawing.Image]::FromFile((Join-Path $folder "$candidate-$view.png"))
        try {
            $x = $col * 180
            $y = 38 + $row * 241
            $graphics.DrawImage($image, $x, $y, 178, 212)
            $graphics.DrawString("$candidate  $view", $font, [Drawing.Brushes]::White, $x+4, $y+213)
        } finally { $image.Dispose() }
        $col++
    }
    $row++
}
$sheet.Save((Join-Path $folder 'Comparacion.png'), [Drawing.Imaging.ImageFormat]::Png)
$font.Dispose()
$graphics.Dispose()
$sheet.Dispose()
