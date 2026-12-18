# G y H · Diseño de protagonista 0.6.1c

![Comparación en las mismas condiciones](../Screenshots/0.6.1c/Comparacion.png)

La primera fila muestra G y la segunda H. Las tres primeras columnas corresponden a Blender (tres cuartos, perfil y cuerpo). La cuarta muestra el centro de la captura frontal de Unreal. En la galería se conservan los fotogramas originales.

| Decisión artística | G | H |
| --- | --- | --- |
| Identidad compartida | Adulta de 18 años según el diseño, piel clara, ojos verdeazulados y melena rubia corta. Malla corporal de 165 cm descalza en pose base. | Misma edad de diseño, estatura, paleta, corte y vestuario. |
| Rostro | Ojos de menor tamaño, puente nasal más recto y mentón más ancho. | Ojos agrandados, puente más cóncavo y mentón acortado y estrechado. |
| Silueta | Transición más suave entre cintura y cadera. | Mayor contraste de cintura, busto y cadera con el mismo esqueleto y la misma estatura. |

Los estudios reutilizan la topología de MakeHuman. Se modelaron a partir de la base joven femenina occidental con ajustes faciales y corporales fijos. Frente a E se cambian la silueta, la cara y los rizos por un corte de mandíbula con la frente parcialmente descubierta. La referencia a los MMORPG orienta las proporciones y el acabado. Todos los archivos utilizados proceden del proyecto y del paquete gratuito documentado.

## Evidencias comparables

| Encuadre | Blender G / H | Unreal G / H |
| --- | --- | --- |
+| Rostro frontal | [G](../Screenshots/0.6.1c/G-rostro.png) / [H](../Screenshots/0.6.1c/H-rostro.png) | [G](../Screenshots/0.6.1c/LuzDia/GRostro.png) / [H](../Screenshots/0.6.1c/LuzDia/HRostro.png) |
| Perfil | [G](../Screenshots/0.6.1c/G-perfil.png) / [H](../Screenshots/0.6.1c/H-perfil.png) | [G](../Screenshots/0.6.1c/LuzDia/GPerfil.png) / [H](../Screenshots/0.6.1c/LuzDia/HPerfil.png) |
| Tres cuartos | [G](../Screenshots/0.6.1c/G-tres-cuartos.png) / [H](../Screenshots/0.6.1c/H-tres-cuartos.png) | [G](../Screenshots/0.6.1c/LuzDia/GTresCuartos.png) / [H](../Screenshots/0.6.1c/LuzDia/HTresCuartos.png) |
| Cuerpo de frente | [G](../Screenshots/0.6.1c/G-frente.png) / [H](../Screenshots/0.6.1c/H-frente.png) | [G](../Screenshots/0.6.1c/LuzDia/GFrente.png) / [H](../Screenshots/0.6.1c/LuzDia/HFrente.png) |
| Cuerpo de lado | [G](../Screenshots/0.6.1c/G-lateral.png) / [H](../Screenshots/0.6.1c/H-lateral.png) | [G](../Screenshots/0.6.1c/LuzDia/GLateral.png) / [H](../Screenshots/0.6.1c/LuzDia/HLateral.png) |
| Cuerpo de espaldas | [G](../Screenshots/0.6.1c/G-espalda.png) / [H](../Screenshots/0.6.1c/H-espalda.png) | [G](../Screenshots/0.6.1c/LuzDia/GEspalda.png) / [H](../Screenshots/0.6.1c/LuzDia/HEspalda.png) |
| Distancia de tercera persona | [G](../Screenshots/0.6.1c/G-tercera.png) / [H](../Screenshots/0.6.1c/H-tercera.png) | [G](../Screenshots/0.6.1c/LuzDia/GTercera.png) / [H](../Screenshots/0.6.1c/LuzDia/HTercera.png) |
| Piel, iris y flequillo | [G](../Screenshots/0.6.1c/G-detalle.png) / [H](../Screenshots/0.6.1c/H-detalle.png) | [G](../Screenshots/0.6.1c/LuzDia/GDetalle.png) / [H](../Screenshots/0.6.1c/LuzDia/HDetalle.png) |
| Sonrisa | [G](../Screenshots/0.6.1c/G-sonrisa.png) / [H](../Screenshots/0.6.1c/H-sonrisa.png) | [G](../Screenshots/0.6.1c/LuzDia/GSonrisa.png) / [H](../Screenshots/0.6.1c/LuzDia/HSonrisa.png) |
| Primera persona, mirando abajo | — | [G](../Screenshots/0.6.1c/LuzDia/GPrimera.png) / [H](../Screenshots/0.6.1c/LuzDia/HPrimera.png) |
| Parpadeo | [G](../Screenshots/0.6.1c/G-parpadeo.png) / [H](../Screenshots/0.6.1c/H-parpadeo.png) | — |
| Tristeza | [G](../Screenshots/0.6.1c/G-tristeza.png) / [H](../Screenshots/0.6.1c/H-tristeza.png) | — |
| Gesto en movimiento, 32 fotogramas a 16 FPS | [G](../Screenshots/0.6.1c/G-gesto.mp4) / [H](../Screenshots/0.6.1c/H-gesto.mp4) | [G](../Screenshots/0.6.1c/UE-G-gesto.mp4) / [H](../Screenshots/0.6.1c/UE-H-gesto.mp4) |

## Qué puede reutilizarse

- Cada escena de Blender contiene cuerpo, ojos, cejas, pestañas, cabello, conjunto casual y zapatos independientes. El conjunto combina camiseta y pantalón en una malla. El cuerpo conserva la geometría bajo la ropa mediante una máscara reversible. Un armario con prendas superiores e inferiores intercambiables requerirá separar el conjunto y adaptar las máscaras por prenda.
- El rig tiene 163 huesos y hasta cuatro pesos por vértice. La prueba mueve cabeza, muñeca y un dedo, anima el parpadeo y la sonrisa y calcula la inercia del pelo con un resorte amortiguado. Intensidad, rigidez y amortiguación se ajustan al hornear la animación en Blender. En Unreal se reprodujo la secuencia ósea de dos segundos en siete mallas esqueléticas con un esqueleto común por variante. Se exportó el cuerpo con la máscara de piel aplicada para evitar que atravesara la camiseta. Unreal importó las curvas faciales en pistas separadas. La película de Blender muestra el gesto facial completo y la película de Unreal comprueba el giro óseo. El comportamiento físico en tiempo real, el retargeting de locomoción y las colisiones siguen pendientes.
- La malla visible suma 78 816 triángulos por candidata en el nivel de presentación. El pelo ocupa 2 248. Los dos niveles de detalle reducidos conservan los ojos y las pestañas y simplifican las superficies de mayor densidad. Son exportaciones estáticas. Quedan por comprobar el cambio de nivel en movimiento y la conservación de las expresiones en un SkeletalMesh.
- La piel y el pelo usan mapas de 2048², el iris de 1024² y las cejas y pestañas de 512². El shader de Blender añade relieve fino y dispersión de piel. La galería final de Unreal utiliza materiales glTF, transparencia por máscara para pelo, cejas y pestañas y una luz ambiente sobre el conjunto de luces direccionales. La máscara eliminó las zonas negras visibles en la coronilla durante el primer pase del motor. En los primeros planos finales aún se ven el contorno de las láminas del pelo, las cejas densas y un acabado menos suave en labios y párpados que en Blender. El acabado del pelo y la zona de hombros merecen revisión antes de aceptar el modelo.
- Las cámaras están colocadas en un estudio privado con encuadres, luz direccional y distancia equivalentes para G y H. La vista trasera reproduce la distancia de tercera persona y la vista desde los ojos prueba el encuadre del cuerpo. Conectar las cámaras al controlador, comprobar giros y evitar intersecciones durante locomoción depende de la aprobación.

## Rendimiento de las vistas finales

El estudio se ejecutó con UnrealEditor en modo juego, Direct3D 11, RTX 5050 Laptop, 1920 × 1200, escala del 100 % y límite de 60 FPS. Se visitaron veinte mapas en un proceso. La captura se tomó en el fotograma 100 de cada vista. Se midieron 107 fotogramas posteriores por vista con `gallery.ps1 -FramesPerMap 250`.

| Vista | FPS medios G / H | Mínimo G / H |
| --- | --- | --- |
| Tercera persona | 60,00 / 60,01 | 56,23 / 57,09 |
| Primera persona | 60,00 / 60,00 | 55,60 / 56,92 |
| Tres cuartos | 59,67 / 59,99 | 39,56 / 56,70 |

Una de las 2 140 muestras cayó por debajo de 45 FPS, en el retrato de G a tres cuartos. Las cifras describen cámaras estáticas en el estudio. La reproducción del rig, la locomoción y el presupuesto del juego empaquetado con la protagonista seleccionada requieren su propia medición. [Resultados por encuadre](../Screenshots/0.6.1c/LuzDia/Mediciones.json).

## Autoría y reproducción local

La instalación inspeccionada de UE 5.8.4 carece de la carpeta opcional de MetaHuman Creator. El estudio usa Blender y datos de MakeHuman CC0. Los archivos de pelo bob02, conjunto female_casualsuit01 y zapatos shoes01 declaran CC0 en sus cabeceras. El material young_caucasian_female2 incluye la misma declaración. Las condiciones y el origen del resto de la base están en [el inventario de recursos](Assets.md). El presupuesto adicional fue cero.

1. Desde la raíz del proyecto ejecutar `Tools/Art061c/studies.py G` y repetir con `H` utilizando Python con bpy 4.3 y NumPy. Los datos locales se buscan en `Saved/Sources`. Las escenas editables, los mapas derivados y las exportaciones se escriben en `Saved/Art061c`.
2. Ejecutar `Tools/Art061c/motion_lod.py G` y repetir con `H`. Convertir las secuencias numeradas a MP4 con FFmpeg, entrada a 16 FPS y formato yuv420p. Los JSON junto a las capturas registran la estatura, las texturas y los recuentos evaluados.
3. Ejecutar `Tools/Art061c/gallery.ps1` para construir los mapas, capturar los encuadres y generar el informe de fotogramas. Para volver a importar una geometría modificada, usar otro estudio vacío. `contact.ps1` compone la lámina comparativa a partir de los originales.
4. Ejecutar `Tools/Art061c/export_gesture.py` con G y H y después `Tools/Art061c/gesture.ps1` para importar las mallas y grabar el gesto en el estudio con un paso temporal fijo.
5. Compilar LifeSimulatorEditor Win64 Development. Ejecutar el juego activo con `-game -LifeTest -LifeShots` y un directorio de usuario aislado. Validar el registro nuevo con `Tools/Verify.ps1`. Esta iteración superó sus 53 comprobaciones, incluyendo ambas cámaras y el guardado cosmético de prueba. Se revisó también la imagen del circuito en primera persona.
