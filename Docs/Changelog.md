# Historial
## 0.1 · 16 de diciembre de 2026
- Proyecto C++ de UE 5.8 con Git LFS y laboratorio generado en ejecución.
- Importación local y adaptación de movimientos, cámaras, posturas, silla, puerta, resistencia, perfil y pausa.
- Corregidos ruta de importación, orientación de malla, refresco de huesos, altura de cámara, pies al sentarse y arrastrarse, colores del escenario y prioridad de iluminación.
- Compilación Development para Windows y prueba de acciones con capturas.

## 0.2 · 16 de diciembre de 2026
- Punto de restauración life-0.1 sobre 6017399. Se mantiene el ejecutable original en Builds/Windows.
- Sustitución de la malla estilizada en el juego por una figura adulta de MakeHuman. Prendas, calzado, pelo, tono, sombrero, chaqueta y edición de nombre.
- Adaptación de las nueve secuencias, IK de piernas, movimiento secundario de pelo, parpadeo y suavizado de postura.
- Correcciones tras inspección de imágenes de arrastre, cámara, iluminación facial, altura del asiento, sombrero y encuadre. Se guardó el indicador de compatibilidad del material de pelo con mallas esqueléticas.
- Pruebas de guardado, personalización, cámara, cancelación, pendientes y medición por modos. La primera prueba de Windows redujo automáticamente la resolución. Se añadió ForceRes.

## 0.3 · 16 de diciembre de 2026
- Se conserva 0.2 en life-0.2 y Builds/0.2. Las pruebas de 0.3 utilizan Prueba03 y el juego mantiene Perfil.
- Se refinó la geometría de mejillas, mentón y orejas. Se añadieron materiales para piel e iris, ojos articulados, dedos, media melena y movimiento secundario en tres tramos.
- Se incorporaron ABP_Eva, un segundo nivel de detalle y siete secuencias para paso lento, trote, caída, aterrizaje, asiento, rodillas y obstáculos. Se ajustaron las manos al arrastrarse, la fijación de pies y la mezcla entre movimientos.
- Se amplió el circuito a 52 segundos y 30 comprobaciones. Se añadió la validación del esqueleto en Tools/check_rig.py. El mapa sigue siendo el laboratorio.

## 0.4 · 16 de diciembre de 2026
- Punto de partida life-0.3 sobre 117d16b. Se preservan los ejecutables anteriores, Perfil y los controles. El circuito independiente usa Prueba04.
- Se amplió Eva a 64 huesos con materiales translúcidos para cejas y pestañas, nuevos pesos de expresión, mechones laterales y tres niveles de detalle. Se corrigieron la escasa visibilidad de cejas, la curva de las puntas y la penetración de la melena en carrera observadas en las primeras pruebas.
- BS_Paso mezcla cinco secuencias. Se añadieron pasos laterales, retroceso y giros, cuatro montajes y consultas del antepié. Se limitó la entrada en posición tumbada junto a la silla y se revisaron el apoyo de manos y la altura del salto ante obstáculos.
- Se amplió el circuito a 68 intervalos con acciones de primera persona, giros, encuadres adicionales, lecturas de memoria, distancia al suelo y tiempo entre fotogramas. Se añadió el visor Comparar.html.
- Se investigó el error 4551 sin cambiar Windows. El primer empaquetado usaba una función de Blend Space exclusiva del editor. Se reemplazó por GetBlendSamples().Num() para Win64.

## 0.5 · dirección artística
- Rama codex/life-0.5 desde life-0.4. Se incorporó Docs/Design desde el ZIP de diseño respetando la documentación histórica.
- La edad de diseño pasa de 20 a 18 años. Solo se trabaja en el personaje, sus controles e integración en el laboratorio.
- Nueva malla de Blender Studio adaptada al esqueleto previo con manos de 0.4. Se sustituyeron las superficies de rostro y cuerpo, ojos, cejas y pestañas. Se adaptaron la ropa y cuatro peinados. Se añadieron cintas laterales y posteriores, tres paletas y lectura del maquillaje desde el perfil.
- Se añadió C manteniendo Ctrl izquierdo. La rueda ajusta el brazo de cámara y permite inspeccionar el rostro en el vestuario. La cámara de primera persona se elevó según la nueva estatura. Se ajustó la altura de manos y pies en arrastre.
- Tras la primera inspección se corrigieron zonas de cuero cabelludo visibles con coleta, mechones posteriores flotantes, dedos estirados y aberturas de muñeca. Se añadió la verificación de las dos texturas de maquillaje en la instancia del material y de la distancia real del brazo de cámara.
- Validación de Windows y editor con 53 comprobaciones, 40 capturas, comparador, vídeo y medición de 71 segundos. Resultados en Progress.md.

## 17 de diciembre de 2026 · Mantenimiento
Se revisaron las exclusiones de Git y se añadieron instrucciones para clonar, validar y mantener el repositorio privado. Sin cambios de jugabilidad.

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Art061b.md).

## 0.6.1c · Diseño de protagonista

Se generaron G y H con un único diseño de color, altura y vestuario. Se añadieron las vistas comparables, los gestos de Blender y las mediciones del estudio. [Informe 0.6.1c](Art061c.md).

## 0.6.1d · Preparación de MetaHuman

Se verificaron la versión del motor, los módulos de Creator y el contenido opcional ausente. La validación funcional queda pendiente de instalación desde Epic Games Launcher.

## 0.6.1d · Creator instalado

Se comprobó la edición de un activo MetaHuman y se conservó la protagonista activa. [Evidencia](MetaHuman061d.md).
