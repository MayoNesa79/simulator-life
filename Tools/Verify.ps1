param([string]$Log = "$PSScriptRoot/../Saved/Windows05.log")
$raw = Get-Content -Raw -LiteralPath $Log -ErrorAction Stop
if ($raw -match 'Fatal error|Assertion failed|: Error:|Ensure condition failed') {throw 'Revisar errores de Unreal'}
$checks = @('mesh=Eva .*clips=21','LAB 0 Walk','LAB 1 .*first=1','LAB 2 .*first=0','LAB [45] Walk .*Z=26[56]','LAB 6 Duck','LAB 7 Crawl','LAB salto confirmado','LAB 10 Run .*energy=[1-9][0-9]\.','LAB 1[23] .*energy=100','LAB 14 Seat','LAB 16 Idle','LAB 17 Idle','WARDROBE slots=35','METRIC 18 .*look=0/0/0','METRIC 19 .*look=1/1/1','METRIC 20 .*look=2/2/2','METRIC 21 .*look=3/3/3','LAB perfil=1','LAB 27 Low .*first=1','LAB 28 Prone .*first=1','LAB cancel=1','RIG class=ABP_Eva_C bones=64 lod=3','STATE Fall','STATE Vault','STATE Land','STATE Perch','STATE Kneel','LAB 43 Slow','LAB 44 Jog','MOTION loaded=21 samples=5 quality=2','LAB 52 SideL','LAB 53 SideR','LAB 54 Back','STATE PivotR','LAB 62 Seat .*first=1','LAB chairClearance=1','LAB 64 Prone','FRAMETIME n=','INTERACTIONS montages=4','ACTION AM_Vault','ACTION AM_Land','ACTION AM_Kneel','ACTION AM_Perch','LEDGE t=','CONTACT 3 LeftFoot','CONTACT 32 .*normalZ=0.970','CONTACT 36 RightFoot','CONTACT 41 LeftFoot','COSMETIC saved=1','ZOOM distance=278 arm=278','PALETTE index=1 bound=1','PALETTE index=2 bound=1')
foreach ($check in $checks) {
 if ($raw -notmatch $check) {throw "Falta confirmar $check"}
}
Write-Output "Registro correcto. $($checks.Count) comprobaciones superadas."
