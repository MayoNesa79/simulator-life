# Life Simulator · prototipo 0.1
Abrir Builds/Windows/LifeSimulator.exe en Windows. Mantener las carpetas Engine y LifeSimulator junto al ejecutable. La partida local no requiere conexión. El personaje visible sirve para probar las mecánicas y su aspecto es provisional.

Para editar, abrir LifeSimulator.uproject en UE 5.8.4 y pulsar Jugar. El mapa Entry está vacío hasta iniciar la partida. Jugar.cmd arranca el módulo del editor directamente en modo juego.

| Acción | Tecla |
| --- | --- |
| Desplazarse y mirar | WASD y ratón |
| Caminar lento o correr | Mantener Alt izquierdo o Shift izquierdo |
| Alternar trote | T |
| Saltar o impulsarse ante un obstáculo | Espacio |
| Agacharse o levantarse | Ctrl izquierdo |
| Tumbarse o levantarse | Z |
| Arrastrarse | WASD al estar tumbada |
| Cambiar cámara | V |
| Usar silla o puerta | E cerca del objeto |
| Pausa y continuar | Esc en el ejecutable |
| Salir | F10 en pausa |

Tab y M están reservadas. En la compilación Development, F8 abre la consola. Los comandos Nombre Lucía y Calidad 2 permiten configurar el perfil. Calidad acepta valores de 0 a 3. El guardado del editor y el del ejecutable están separados.

La prueba automática se activa con -LifeTest -LifeShots y termina tras 18 segundos de simulación. Tools/Verify.ps1 evalúa el registro. Para limitaciones y resultados consultar Docs/Progress.md.
