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
