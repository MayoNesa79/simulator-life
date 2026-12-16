# Life Simulator 0.5 · Windows
Abrir [el ejecutable](Builds/0.5/Windows/LifeSimulator.exe). Mantener las carpetas Engine y LifeSimulator junto al archivo. Para editar, abrir LifeSimulator.uproject en UE 5.8.4 y pulsar Jugar. El mapa Entry aparece vacío hasta iniciar la partida. Jugar.cmd sigue disponible para el modo juego del editor.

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
-LifeTest -LifeShots ejecuta el circuito en unos 71 segundos, en la ranura separada Prueba05. -LifePerf mide variantes sin capturas. Tools/Verify.ps1 comprueba el registro y Tools/Report.ps1 reúne las imágenes de la versión empaquetada. Consultar Docs/Progress.md para las limitaciones.

[Comparar capturas de 0.4 y 0.5](Screenshots/Comparar05.html) · [Ver movimiento](Screenshots/0.5/Movimiento.mp4) · [Consultar resultados](Docs/Progress.md)

Se conservan los campos de Perfil.sav. Las pruebas usan otra ranura. No se copian ni reemplazan automáticamente los perfiles entre carpetas de versiones.

La 0.4 se conserva en Builds/0.4/Windows/LifeSimulator.exe y life-0.4. La 0.3 se conserva en Builds/0.3/Windows/LifeSimulator.exe y en la etiqueta life-0.3. La 0.2 sigue en Builds/0.2/Windows/LifeSimulator.exe y en la etiqueta local life-0.2. La 0.1 permanece en Builds/Windows/LifeSimulator.exe y en la etiqueta local life-0.1 de Git. No hay que restaurar el código para jugar a 0.1.
