param([string]$Out = "$PSScriptRoot\..\res\ghostpad.ico")

Add-Type -AssemblyName System.Drawing

$sizes = 16, 20, 24, 32, 40, 48, 64
$images = foreach ($s in $sizes) {
    $bmp = New-Object System.Drawing.Bitmap -ArgumentList $s, $s
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $g.SmoothingMode = 'AntiAlias'

    [int]$r = [math]::Max(2, [int]($s * 0.28))
    $bg = New-Object System.Drawing.Drawing2D.GraphicsPath
    $bg.AddArc(0, 0, $r, $r, 180, 90)
    $bg.AddArc($s - $r - 1, 0, $r, $r, 270, 90)
    $bg.AddArc($s - $r - 1, $s - $r - 1, $r, $r, 0, 90)
    $bg.AddArc(0, $s - $r - 1, $r, $r, 90, 90)
    $bg.CloseFigure()

    $g.FillPath((New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(0xFF, 0x18, 0x1E, 0x2A))), $bg)
    $g.DrawPath((New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(0xFF, 0x38, 0xBD, 0xF8), [math]::Max(1.0, $s / 18.0))), $bg)

    # Minimalist 2x2 ghost keypad grid with glowing accent key
    $pad = $s * 0.20
    $gap = [math]::Max(1.0, $s * 0.08)
    $cell = ($s - 2 * $pad - $gap) / 2.0
    $cr = [math]::Max(1.0, $cell * 0.28)

    for ($row = 0; $row -lt 2; $row++) {
        for ($col = 0; $col -lt 2; $col++) {
            $x = $pad + $col * ($cell + $gap)
            $y = $pad + $row * ($cell + $gap)
            $kp = New-Object System.Drawing.Drawing2D.GraphicsPath
            $kp.AddArc($x, $y, $cr, $cr, 180, 90)
            $kp.AddArc($x + $cell - $cr, $y, $cr, $cr, 270, 90)
            $kp.AddArc($x + $cell - $cr, $y + $cell - $cr, $cr, $cr, 0, 90)
            $kp.AddArc($x, $y + $cell - $cr, $cr, $cr, 90, 90)
            $kp.CloseFigure()

            $color = if ($row -eq 0 -and $col -eq 1) {
                [System.Drawing.Color]::FromArgb(0xFF, 0x38, 0xBD, 0xF8)
            } elseif ($row -eq 1 -and $col -eq 1) {
                [System.Drawing.Color]::FromArgb(0xCC, 0xA8, 0x55, 0xF7)
            } else {
                [System.Drawing.Color]::FromArgb(0xD8, 0xE2, 0xE8, 0xF0)
            }
            $g.FillPath((New-Object System.Drawing.SolidBrush $color), $kp)
        }
    }

    $g.Dispose()

    $ms = New-Object System.IO.MemoryStream
    $bmp.Save($ms, [System.Drawing.Imaging.ImageFormat]::Png)
    $bmp.Dispose()
    , @($s, $ms.ToArray())
}

$out = [System.IO.Path]::GetFullPath($Out)
[System.IO.Directory]::CreateDirectory([System.IO.Path]::GetDirectoryName($out)) | Out-Null
$fs = [System.IO.File]::Create($out)
$w = New-Object System.IO.BinaryWriter $fs
$w.Write([uint16]0); $w.Write([uint16]1); $w.Write([uint16]$images.Count)
[int]$offset = 6 + 16 * $images.Count
foreach ($img in $images) {
    $s = $img[0]; $data = $img[1]
    $dim = if ($s -ge 256) { 0 } else { $s }
    $w.Write([byte]$dim); $w.Write([byte]$dim); $w.Write([byte]0); $w.Write([byte]0)
    $w.Write([uint16]1); $w.Write([uint16]32)
    $w.Write([uint32]$data.Length); $w.Write([uint32]$offset)
    $offset += $data.Length
}
foreach ($img in $images) { $w.Write([byte[]]$img[1]) }
$w.Close()
"Wrote $out"
