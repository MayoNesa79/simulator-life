$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/..").Path
$manifest = Get-Content "$root/Docs/Art061/sources.json" -Raw | ConvertFrom-Json
foreach ($entry in $manifest.files) {
    $target = Join-Path "$root/Saved/Rocket061" $entry.path
    if (Test-Path -LiteralPath $target) {
        if ((git hash-object --no-filters $target) -eq $entry.sha) { continue }
        throw "Revisar la copia local con contenido distinto en $target"
    }
    New-Item -ItemType Directory -Force (Split-Path $target) | Out-Null
    $uri = "https://raw.githubusercontent.com/microsoft/Microsoft-Rocketbox/$($manifest.commit)/$($entry.path)"
    $temporary = "$target.$([Guid]::NewGuid()).part"
    Invoke-WebRequest $uri -OutFile $temporary
    if ((git hash-object --no-filters $temporary) -ne $entry.sha) { throw "Falló la verificación de $($entry.path)" }
    Move-Item -LiteralPath $temporary -Destination $target
}
