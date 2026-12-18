# Life Simulator 0.5 · Windows
Prototipo local en español desarrollado en C++ con Unreal Engine. La versión 0.5 permite controlar y personalizar a Ana en un laboratorio de movimiento e interacciones. El repositorio privado se llama **simulator-life**. El proyecto conserva el nombre LifeSimulator.

[Estado y errores](PROJECT_STATUS.md) · [Hoja de ruta](ROADMAP.md) · [Cambios](CHANGELOG.md) · [Recursos y licencias](Docs/Assets.md)

## Ejecutar desde GitHub

En Windows se necesitan acceso al repositorio privado, Git con Git LFS, Unreal Engine 5.8.4 y las herramientas de Visual Studio para C++ con el SDK de Windows. En PowerShell, ajusta la ruta del motor si se instaló en otra ubicación.

~~~powershell
git lfs install
git clone https://github.com/MayoNesa79/simulator-life.git
Set-Location simulator-life
git lfs pull
git lfs fsck
$ue = 'C:\Program Files\Epic Games\UE_5.8\Engine'
$project = (Resolve-Path .\LifeSimulator.uproject).Path
& "$ue\Build\BatchFiles\Build.bat" LifeSimulatorEditor Win64 Development "-Project=$project" -WaitMutex
if ($LASTEXITCODE) { throw 'Falló la compilación' }
& "$ue\Binaries\Win64\UnrealEditor.exe" $project -culture=es
~~~

Pulsa **Jugar**. El mapa Entry aparece vacío hasta iniciar la partida. Después de compilar, Jugar.cmd permite iniciar el modo juego con la ruta de motor indicada arriba.

## Ejecutar la copia empaquetada local

Si ya tienes la compilación local, abre Builds/0.5/Windows/LifeSimulator.exe con las carpetas Engine y LifeSimulator junto al archivo. Las compilaciones, las partidas y las fuentes de terceros en Saved quedan fuera de Git. Los recursos importados se recuperan con Git LFS.

## Personalización
Pulsa Tab de pie. Usa las flechas verticales para elegir una categoría y las horizontales para cambiar la selección. Usa el ratón para girar la cámara y la rueda para acercar o alejar la vista en tercera persona y en el vestuario. La última fila permite elegir maquillaje natural, coral o ciruela. F2 abre el campo de nombre y Enter confirma. Tab o Esc cierran el vestuario. La chaqueta incluye una camisa y oculta temporalmente la prenda superior. El perfil se guarda localmente en Perfil.sav. El editor y cada carpeta del juego tienen partidas independientes.

## Controles
| Acción | Entrada |
| --- | --- |
| Desplazarse y mirar | WASD y ratón |
| Caminar lento o correr | Mantener Alt izquierdo o Shift izquierdo |
| Alternar trote | T |
| Saltar o impulsarse ante un obstáculo | Espacio |
| Agacharse o levantarse | C o Ctrl izquierdo |
| Tumbarse o levantarse | Z |
| Arrastrarse | WASD al estar tumbada |
| Cambiar cámara | V |
| Usar silla o puerta | E cerca del objeto |
| Cancelar aproximación a silla | E, movimiento o salto |
| Pausa y continuar | Esc en el ejecutable |
| Salir | F10 en pausa |

M se reserva para el teléfono. F8 abre la consola de desarrollo. Se conservan Nombre Lucía y Calidad 2, con calidad de 0 a 3.

## Validación
Desde la raíz del proyecto con las variables de PowerShell anteriores, ejecuta el circuito con imagen y comprueba el registro al terminar.

~~~powershell
$log = Join-Path $PWD 'Saved\RepoCheck.log'
$test = Start-Process "$ue\Binaries\Win64\UnrealEditor.exe" -ArgumentList ('"'+$project+'" -game -LifeTest -LifeShots -RenderOffscreen -dx11 -unattended -nosound -ResX=960 -ResY=540 -ForceRes -abslog="'+$log+'"') -Wait -PassThru
if ($test.ExitCode) { throw 'Falló la ejecución' }
& .\Tools\Verify.ps1 $log
~~~

Revisa también las imágenes recientes en Saved/Screenshots/WindowsEditor.

-LifeTest -LifeShots ejecuta el circuito en unos 71 segundos, en la ranura separada Prueba05. -LifePerf mide variantes sin capturas. Tools/Verify.ps1 comprueba el registro y Tools/Report.ps1 reúne las imágenes de la versión empaquetada. Consultar Docs/Progress.md para las limitaciones.

[Comparar capturas de 0.4 y 0.5](Screenshots/Comparar05.html) · [Ver movimiento](Screenshots/0.5/Movimiento.mp4) · [Consultar resultados](Docs/Progress.md)

Se conservan los campos de Perfil.sav. Las pruebas usan otra ranura. No se copian ni reemplazan automáticamente los perfiles entre carpetas de versiones.

La 0.4 se conserva en Builds/0.4/Windows/LifeSimulator.exe y life-0.4. La 0.3 se conserva en Builds/0.3/Windows/LifeSimulator.exe y en la etiqueta life-0.3. La 0.2 sigue en Builds/0.2/Windows/LifeSimulator.exe y en la etiqueta local life-0.2. La 0.1 permanece en Builds/Windows/LifeSimulator.exe y en la etiqueta local life-0.1 de Git. No hay que restaurar el código para jugar a 0.1.

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Docs/Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Docs/Art061b.md).

## 0.6.1c · Diseño de protagonista

Las propuestas G y H se pueden comparar en Blender y en Unreal. Las escenas de autoría se reconstruyen por separado del juego. [Galería y reproducción local](Docs/Art061c.md).

## 0.6.1d · Creator instalado

MetaHuman Creator se valida en un proyecto aislado con Core Data. [Prueba reproducible](Docs/MetaHuman061d.md).
