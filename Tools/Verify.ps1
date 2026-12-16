param([string]$Log = "$PSScriptRoot/../Saved/WindowsTest.log")
$raw = Get-Content -Raw -LiteralPath $Log -ErrorAction Stop
if ($raw -match 'Fatal error|Assertion failed|: Error:|Ensure condition failed') {throw 'Revisar errores de Unreal'}
$checks = @('mesh=Eva .*clips=9','LAB 0 Walk','LAB 1 .*first=1','LAB 2 .*first=0','LAB [45] Walk .*Z=26[56]','LAB 6 Duck','LAB 7 Crawl','LAB salto confirmado','LAB 10 Run .*energy=[1-9][0-9]\.','LAB 1[23] .*energy=100','LAB 14 Seat','LAB 16 Idle','LAB 17 Idle','WARDROBE slots=32','METRIC 18 .*look=0/0/0','METRIC 19 .*look=1/1/1','METRIC 20 .*look=2/2/2','METRIC 21 .*look=3/3/3','LAB perfil=1','LAB 27 Low .*first=1','LAB 28 Prone .*first=1','LAB cancel=1')
foreach ($check in $checks) {
 if ($raw -notmatch $check) {throw "Falta confirmar $check"}
}
Write-Output "Registro correcto. $($checks.Count) comprobaciones superadas."
