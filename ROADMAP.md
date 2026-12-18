# Hoja de ruta de Life Simulator

La [planificación de diseño](Docs/Design/Roadmap.md) es provisional. Los [criterios de aceptación](Docs/Design/AcceptanceCriteria.md) distinguen la integración técnica de la aprobación visual del propietario.

| Etapa | Objetivo | Situación |
| --- | --- | --- |
| 0.1 a 0.4 | Laboratorio, personaje, cámaras, movimiento y vestuario | Versiones recuperables mediante etiquetas Git |
| 0.5 | Integrar la nueva protagonista y presentar comparaciones | Propuesta jugable pendiente de revisión visual |
| 0.6 | Revisar animaciones, cámaras, físicas y ropa | Prevista. Comprobar posturas y apoyos tras adaptar animaciones |
| 0.7 | Generalizar las interacciones | Prevista. Probar alineación, cancelación y recuperación del control |
| 0.8 | Tiempo, calendario, energía y guardado | Prevista. Validar persistencia y costes de acciones |
| 0.9 en adelante | Escenarios y sistemas de vida | Sujetos al orden y autorizaciones del diseño |

Antes de distribuir el juego hay que resolver la procedencia de los movimientos indicados en [Recursos](Docs/Assets.md). La hoja de ruta no autoriza la construcción de escenarios definitivos.

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Docs/Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Docs/Art061b.md).

## 0.6.1c · Diseño de protagonista

El propietario decidirá si aprueba G o H o solicita ajustes a partir de las vistas equivalentes. Tras la selección queda por validar la deformación del modelo elegido en locomoción, el vestuario por piezas, la cámara en movimiento y los tiempos de fotograma del juego empaquetado. [Estudio de selección](Docs/Art061c.md).

## 0.6.1d · Preparación de MetaHuman

Priorizar MetaHuman. Tras instalar Core Data, validar Creator en un estudio aislado, estudiar los límites del cuerpo paramétrico y el ajuste en Blender, probar vestuario, animación, físicas y cámaras, y medir el juego empaquetado. La aprobación visual precede a la sustitución de Eva05.

## 0.6.1d · Creator instalado

Con la edición local verificada, el próximo hito artístico es ajustar el cuerpo y rostro MetaHuman a la dirección aprobada y validar su aspecto antes de conectar el juego. El rig facial, las texturas de ensamblaje, los correctivos, las cámaras y el rendimiento del modelo en movimiento requieren pruebas posteriores.
