# Estado de Life Simulator

**17 de diciembre de 2026 · Versión jugable 0.5**. Proyecto local para Windows en español. El mapa Entry genera el laboratorio al iniciar la partida.

## Sistemas implementados

- Primera y tercera persona, zoom, locomoción, salto, agachado, arrastre, obstáculos y resistencia.
- Silla, puerta, pausa y vestuario. El perfil local conserva la selección de apariencia. La ranura de pruebas es Prueba05.
- Propuesta de protagonista con cuerpo y rostro adaptados, manos heredadas, 21 clips y tres niveles de detalle. [Comparación visual](Screenshots/Comparar05.html).

## Verificación

El 17 de diciembre se compiló LifeSimulatorEditor Win64 Development y se ejecutó el circuito del editor con Direct3D 11 a 960 × 540. Tools/Verify.ps1 confirmó 53 comprobaciones y se revisó una captura de vestuario. El registro local es Saved/RepoCheck.log. Esta comprobación no cubre manualmente todos los controles ni la migración de partidas personales.

La [medición anterior del ejecutable](Docs/Progress.md) registró 59,996 FPS de media a 1080p en el laboratorio con límite de 60 FPS. El resultado solo describe ese circuito.

## Errores conocidos y pendientes

- Revisar las uniones de muñecas, intersecciones de prendas, pelo, expresiones y apoyo de los pies. El diseño visual sigue pendiente de aprobación.
- Investigar los 14 mensajes de error Condition failed registrados anteriormente en el arranque del editor en español. El circuito de juego es una prueba separada.
- Verificar o sustituir los movimientos procedentes de Xbot antes de distribuir. Mantener los recursos privados. Consultar [licencias](Docs/Assets.md).
- El desarrollo de escenarios definitivos sigue pendiente de autorización. Los sistemas futuros se detallan en la [hoja de ruta](ROADMAP.md).

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Docs/Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Docs/Art061b.md).

## 0.6.1c · Diseño de protagonista

G y H están en evaluación visual. La estatura medida es de 165 cm en ambas mallas base. Se grabó un gesto de dos segundos en Blender y en las mallas esqueléticas de Unreal. La galería incluye encuadres a la altura de los ojos y a distancia de tercera persona. Eva05 sigue siendo la protagonista jugable. LifeSimulatorEditor compiló y el registro aislado Saved/Art061c/Regression.log superó 53 comprobaciones. [Resultados, limitaciones y capturas](Docs/Art061c.md).

## 0.6.1d · Preparación de MetaHuman

La dirección elegida para la protagonista definitiva es MetaHuman. El primer bloqueo confirmado es la instalación de Core Data en UE 5.8.4. Quedan pendientes una prueba funcional del editor, la compatibilidad jugable y los tiempos de fotograma con un MetaHuman en el juego real. Esta etapa documental no ejecutó compilación ni regresiones nuevas. [Diagnóstico](Docs/Progress.md).

## 0.6.1d · Creator instalado

Se resolvió el bloqueo de instalación. Creator permite editar, guardar y reabrir un MetaHuman de prueba. La restricción Height reaparece activa a 165 cm. Eva05 conserva la regresión gráfica de 53 comprobaciones. El ensamblaje jugable de la nueva protagonista continúa pendiente. [Validación](Docs/MetaHuman061d.md).
