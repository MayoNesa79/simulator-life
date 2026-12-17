# Life Simulator

## Alcance
Continuar en este proyecto de UE 5.8, Windows, idioma español y juego local. Conservar los controles y las partidas. Revisar Docs antes de modificar el código y actualizar Progress, Changelog y Assets tras cada etapa. No crear escenarios definitivos hasta recibir instrucciones. Mantener los recursos de terceros en privado. Usar Git LFS para uasset y umap. Compilar LifeSimulatorEditor Win64 Development y ejecutar -game -LifeTest antes de entregar cambios. Validar visualmente también, ya que NullRHI no comprueba la imagen.

## Flujo permanente para cada tarea

1. Revisar git status, rama, remoto, cambios locales y documentos de diseño relevantes antes de editar. Respetar el trabajo ajeno y las versiones recuperables. No reescribir el historial ni usar push forzado.
2. Revisar el diff y ejecutar las pruebas disponibles. Seguir los comandos del README, ejecutar Tools/Verify.ps1 sobre el registro nuevo y revisar capturas recientes. Comprobar regresiones en los sistemas afectados, incluyendo controles y guardado con una ranura aislada. Registrar pruebas omitidas y fallos.
3. Actualizar README.md, PROJECT_STATUS.md, ROADMAP.md y CHANGELOG.md según corresponda, además de los informes de Docs. Distinguir resultados comprobados, propuestas y decisiones pendientes.
4. Preparar solo archivos de la tarea. Revisar git diff --cached --check, git diff --cached y Git LFS. Examinar también los archivos ya rastreados, especialmente Config/DefaultEngine.ini por posibles tokens generados por Unreal. Excluir credenciales, dependencias instaladas, cachés, compilaciones, partidas y material fuente privado.
5. Hacer un commit descriptivo en español cuando haya cambios. Con permisos, subir la rama de trabajo al origin privado de MayoNesa79/simulator-life y comprobar su hash remoto. Si hay divergencias o falta acceso, conservar el commit local e informar sin sobrescribir ramas ni etiquetas.
6. Informar del resultado, archivos modificados, pruebas, errores pendientes, hash, rama y estado real de la subida. No afirmar que se publicó algo sin verificarlo.
