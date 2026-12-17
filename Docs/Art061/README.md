# Investigación de protagonista · 0.6.1

## Decisiones del propietario

La siguiente protagonista será una mujer adulta de 18 años con nombre pendiente. Se busca un cuerpo fijo de proporciones idealizadas, manos articuladas y un rostro expresivo de realismo estilizado. El atractivo, la silueta y la lectura del personaje desde tercera persona tienen prioridad artística. Cabello y maquillaje serán personalizables. En primera persona se deberá ver el cuerpo al bajar la mirada. Aion 2 aporta una referencia estética. El proyecto requiere identidad y recursos de procedencia propia o autorizada.

Se admite migrar esqueleto y animaciones. El juego seguirá siendo individual, offline y en español. Presupuesto de adquisición cero. Se admite escalado a una salida de 1920 × 1200. El objetivo ideal es 60 FPS y el mínimo provisional en condiciones normales es 45 FPS. El propietario elige la identidad antes de su integración.

Los seis originales de [diseño v0.13](../Design/v0.13/) documentan planificación de sistemas posteriores. Las propuestas siguientes corresponden a investigación técnica.

## Alternativas

| Ruta | Viabilidad y decisión |
|---|---|
| MetaHuman Creator | Prioridad para un rostro original con controles faciales, materiales de piel y ojos. La instalación local de UE 5.8 contiene MetaHumanCharacter, mallas de herramientas y presets oculares. Falta crear y ensamblar la identidad artística, preparar ropa y comparar pelo por tarjetas frente a Groom. El ensamblado y la generación de datos pueden requerir servicios de autoría. Probar ejecución offline tras cocinar. Epic lo incluye en la licencia de Unreal y documenta gratuidad por debajo de su umbral de ingresos. [Licencia](https://www.metahuman.com/license) |
| Fab | La muestra gratuita de Epic incluye dos humanos con rig y secuencia facial, creados para UE 5.5. Sirve para estudiar materiales y animación. Su incorporación a biblioteca y su compatibilidad concreta con la rama actual requieren comprobación. Consultar los términos de cada ficha. [Muestra](https://www.fab.com/listings/0281d63e-71f7-4e07-a344-5fa721ac4d35) · [Licencia](https://www.fab.com/eula) |
| Blender Studio con escultura propia | Human Base Meshes 1.4.1, CC0 registrado en Docs/Assets.md. Crear una identidad desde una base nueva implica retopología facial, manos, UV, texturas, rig y ropa. Permite controlar anatomía, materiales y topología. El tiempo de autoría es el coste principal. [Paquete](https://download.blender.org/demo/asset-bundles/human-base-meshes/human-base-meshes-bundle-v1.4.1.zip) |
| VRoid | Adecuado para diseñar mechones y proporciones más estilizadas. VRM necesita conversión o importador compatible con la versión de UE. El material de piel, ojos y sombreado debe evaluarse con iluminación del juego. Los recursos incluidos tienen condiciones de uso y las muestras pueden tener términos particulares. [Directrices de pixiv](https://vroid.com/en/studio/guidelines) |
| Microsoft Rocketbox | Tres avatares femeninos adultos distintos, FBX con rig facial, ropa y mapas editables. Permite comparar modelos completos en Blender y probar retargeting. La licencia MIT exige conservar el aviso de copyright y el texto de licencia. [Repositorio](https://github.com/microsoft/Microsoft-Rocketbox/tree/0943055db6ec570bcef9f2c8b41c9e5467c808f9) · [Aviso](Rocketbox-LICENSE.md) |
| Combinación y autoría propia | Crear en Blender ropa y pelo propios sobre la identidad elegida. Cada prenda necesita encajar en hombro, cadera, muñeca y calzado, recibir pesos y pasar por poses extremas. Unificar materiales exige revisar UV, tintado y escala de normales. Mantener la procedencia de cada componente. |

## Cómo reproducir las imágenes

Desde la raíz, ejecutar Tools/FetchCandidates061.ps1. El manifiesto sources.json fija la revisión, ruta, tamaño y hash Git de cada fuente. Descargar los tres FBX faciales y los mapas en Saved/Rocket061. Con Blender 4.3 ejecutar en segundo plano Tools/candidates061.py o usar Python 3.11 con bpy 4.3.0. Ejecutar Tools/Contact061.ps1 en Windows para reunir las vistas de Screenshots/0.6.1. Cada JSON de esa carpeta contiene el inventario medido después de la importación.

La comparación utiliza el mismo estudio gris, tres luces de área y una cámara ortográfica. La toma «tercera» aproxima el tamaño y ángulo posterior del personaje para juzgar la silueta. El juego utiliza una cámara de perspectiva. Los recortes detalle y ropa muestran el mismo modelo con los mapas suministrados, en reposo. La hoja presenta vistas sin retoque ni ilustraciones generadas.

## Compatibilidad y propuesta de migración para 0.6.2

1. Congelar primero la selección del propietario con tres vistas, estatura, peinado y conjunto de referencia. Establecer una copia de prueba con identificadores de hueso y pose base. El nuevo cuerpo necesita una comprobación específica de adulta de 18 años conforme al diseño. El proveedor clasifica los modelos en la categoría Adults sin declarar esa edad exacta.
2. Conservar CharacterMovement, resistencia, alineamiento de silla, entrada Enhanced Input, cápsula y guardado. Player.cpp carga rutas de Eva05 y la clase ULifeAnim. La activación del cuerpo exige parametrizar las referencias a malla, ABP, secuencias, Blend Space y montajes o generar equivalentes de prueba. Migrar los 21 clips mediante IK Rig/Retargeter con pelvis, columna, extremidades y dedos calibrados. Introducir movimientos propios o con procedencia documentada antes de distribuir.
3. Motion.cpp resuelve nombres como Head, LeftHand, LeftFoot, Lids, Pony, Locks y Ends. Definir equivalencias y revisar sistemas de coordenadas. Un esqueleto Bip01 o MetaHuman necesita validar cada ajuste procedural, postura, bloqueo del pie y apoyo de palma. El rig facial permite plantear un mapa de controles para parpadeo, comisuras, cejas y tristeza. El gesto expresivo queda pendiente de posar y examinar.
4. Para primera persona, comprobar la ocultación selectiva de cabeza, cabello y pestañas con un cuerpo visible. Calibrar la altura de Ojos y el brazo de cámara, revisar inclinación hacia abajo y transiciones sentado/tumbado. Tercera persona manda en la composición.
5. Wardrobe.cpp depende de nombres de material y máscaras de piel de Eva. Las candidatas con ropa incorporada a una malla requieren reconstrucción de cuerpo cubierto y separación de prendas. Probar un superior casual, un inferior, calzado y una chaqueta en componentes con pose compartida. Ensayar cuerpo entero para vestido, ropa ajustada o baño antes de autorizar un catálogo amplio. Separar el cuero cabelludo y el maquillaje en materiales y probar solapes por LOD. El cabello dinámico y la física corporal requieren pesos, restricciones y colisiones propios.
6. Medir un build Development con el mismo laboratorio, una sola protagonista, misma iluminación y cámara. Comparar primero calidad 2 al 87 % con TAA, después 100 % y, como experimento, TSR con idéntica resolución de salida. Inspeccionar párpados, silueta de los mechones, ghosting durante giros y estabilidad del maquillaje. Registrar P95, P99, mínimo, porcentaje bajo 45 FPS y caídas superiores a 22,22 ms. Comparar tres pasadas, incluyendo una con ventana visible. Conservar las 53 pruebas existentes y añadir verificaciones del rig migrado.

La auditoría 0.5 midió a 1200p y 87 % una media de 45,358 FPS, mínimo 32,323, P95 29,776 ms y P99 30,207 ms. A escala nativa con perfilador fueron 45,957 FPS, mínimo 11,693, P95 29,603 ms y P99 30,112 ms. Equipo Ryzen 7 260, RTX 5050 Laptop de 8 GB, 32 GB DDR5 y SSD NVMe. El coste real de cada candidata en UE sigue pendiente de una representación jugable comparable.

## Comparación visual y técnica

[Hoja de contacto](../../Screenshots/0.6.1/Comparacion.png) · [27 renders e inventarios](../../Screenshots/0.6.1/)

| Candidata | Triángulos | Huesos | Aristas abiertas | Lectura artística |
|---|---:|---:|---:|---|
| A · Female_Adult_01 | 8732 | 80 | 672 | Coleta, camisa rosa y vaqueros. Buen perfil y recogido legible a distancia. La textura concentra el detalle de la implantación. |
| B · Female_Adult_04 adaptada | 9284 | 80 | 918 | Recogido alto y chaqueta. Ajuste propio de mandíbula, cintura y cadera en la malla. El primer plano muestra una mirada más intensa. El vestuario oculta parte de la silueta. |
| C · Female_Adult_08 | 8276 | 80 | 698 | Melena oscura, camiseta y vaqueros. El rostro queda enmarcado incluso desde lejos. El perfil y el flequillo muestran discontinuidades oscuras en las tarjetas del pelo. |

Cada malla tiene tres materiales y cinco imágenes de 2048 × 2048, con color y normal para cuerpo y cabeza y color con alfa para partes recortadas. Se midieron cero aristas con más de dos caras en las tres. Los bordes abiertos incluyen contornos y piezas separadas. Su recuento exige inspección por región antes de soldar. El FBX facial de cada modelo incluye controles de ojos, párpados, mandíbula, comisuras y cejas. Se verificó la pose de brazos mediante los huesos del modelo. Las expresiones completas, las deformaciones de dedos, el retargeting de locomoción, la física secundaria y la sustitución modular de prendas están pendientes de ensayos. La ropa que se ve en las tres imágenes forma parte de cada modelo vestido.

Recomiendo A entre las tres para una primera prueba de animación. La coleta conserva un perfil más limpio que la melena de C, y la ropa de A permite leer el movimiento de cadera y hombros. B sirve para evaluar proporciones más estilizadas con la misma tecnología. Las tres variantes siguen cercanas al realismo de la biblioteca Rocketbox. Para lograr una identidad original más próxima al MMORPG moderno, el salto artístico pendiente es autoría de rostro, piel y peinado. Si el propietario descarta los tres rostros, la siguiente comparación debería incluir un MetaHuman personalizado y una escultura propia. Ninguno de esos dos métodos tiene captura de candidato en esta entrega.

Las escenas locales Saved/Art061/A.blend, B.blend y C.blend referencian los mapas de Saved/Rocket061. Se pueden reconstruir con el manifiesto y los dos scripts de descarga y render. La rama incluye la evidencia visual y las fuentes de autoría del proceso. La compilación LifeSimulatorEditor Win64 Development y el circuito gráfico -game -LifeTest superaron las 53 comprobaciones del personaje activo. Se revisó una captura del vestuario. Las tres escenas artísticas se evaluaron en Blender, con aprobación e integración en UE pendientes.
