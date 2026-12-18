# Validación local de MetaHuman Creator · 0.6.1d

UE 5.8.4 (CL 58902052), Windows y DirectX 12. La instalación del Launcher ya contiene las nueve carpetas opcionales de MetaHumanCharacter, entre ellas TextureSynthesis, BodyTextures, Presets, Clothing y Grooms. El estudio privado está en `Saved/Art061d/Studio`. El proyecto jugable continúa usando Eva05.

## Pruebas realizadas

[Captura frontal del actor](../Screenshots/0.6.1d/Creator.png) · [Captura del pelo y la prenda desde atrás](../Screenshots/0.6.1d/Vestuario.png) · [Mediciones del editor](../Screenshots/0.6.1d/Resultado.json). Las dos imágenes corresponden a ejecuciones de la prueba con los mismos parámetros. El color de pelo es el predeterminado del recurso técnico.

El editor creó un MetaHuman Character, devolvió 30 restricciones corporales y 79 puntos faciales, aceptó un desplazamiento facial y modificó la geometría de edición. Tras guardar y volver a abrir el activo con su editor específico, la restricción Height seguía activa con objetivo de 165,0 cm. Es una lectura del parámetro del solver. La estatura anatómica final deberá medirse en la malla descalza. La colección aceptó las selecciones de atuendo y cabello y el actor de previsualización presentó mallas Body y Face.

La consulta de disponibilidad del ensamblaje devolvió falso. El motor exige rig facial y fuentes de texturas de alta resolución para construir el personaje optimizado. Esta prueba local no solicitó esos recursos a la nube de Epic. El editor gráfico se ejecutó con la RTX 5050 Laptop. Durante la preparación de una malla, el registro calculó una necesidad de 4 608 MiB frente a un límite de compilación disponible inferior a esa cifra. Esa estimación corresponde a compilación de recursos del editor y no mide la memoria de la protagonista en juego.

LifeSimulatorEditor Win64 Development compiló y el circuito gráfico de Eva05 superó las 53 comprobaciones de `Tools/Verify.ps1` en `Saved/Art061d/Regression.log`. Se revisó la captura de primera persona con el cuerpo visible. Estos resultados pertenecen a la protagonista activa.

## Alcance técnico

| Sistema | Resultado o decisión pendiente |
| --- | --- |
| Diseño corporal y facial | El estudio usa restricciones corporales y desplazamiento de puntos faciales. La especificación de la protagonista sigue siendo adulta de 18 años, 165 cm, piel clara, pelo corto rubio, rostro occidental estilizado y silueta idealizada. El activo de diagnóstico sirve para comprobar herramientas. |
| Ropa y cabello | El estudio utiliza las ranuras independientes Outfits y Hair. El inventario de Eva05 referencia materiales y recursos concretos en `Source/LifeSimulator/Wardrobe.cpp`. Hace falta adaptar las prendas a las medidas definitivas y probar clipping al sentarse y agacharse. |
| Animación y físicas | Antes de trasladar locomoción y gestos, validar pelvis, escala, dedos y apoyos con un IK Retargeter. La previsualización de una prenda no demuestra colisiones ni estabilidad de Chaos durante el juego. |
| Cámaras | La primera persona usa una cámara relativa a la raíz en `Source/LifeSimulator/Player.cpp`. Con el modelo ensamblado habrá que comprobar altura de ojos, ocultación de cabeza y pelo, cuerpo visible al mirar abajo y silueta a distancia de tercera persona. |
| Rendimiento | En la RTX 5050 de 8 GB y con 32 GB de RAM, empezar la comparación con UE Optimized. Comparar pelo por hebras y tarjetas y ajustar LODSync para que cabeza, cuerpo y ropa cambien de detalle juntos. Medir el circuito empaquetado a 1920 × 1200, con CPU, GPU, VRAM y percentiles. Los presupuestos son 16,67 ms para 60 FPS y 22,22 ms para 45 FPS. |

Para una silueta que exceda las restricciones paramétricas, el flujo propuesto consiste en esculpir una copia en Blender, conservar pose de referencia, topología y UV de la plantilla, y probar la reconformación en Creator. Los correctivos del rig y la transferencia de pesos a las prendas requieren validación aparte. El ejemplo avanzado de Epic utiliza Maya para parte de la edición del rig; esa parte del flujo con Blender queda por demostrar. [Geometría y rig de un MetaHuman estilizado](https://dev.epicgames.com/documentation/metahuman/metahuman-stylized-character-character-geometry-and-rig-creation) · [Edición del rig corporal](https://dev.epicgames.com/documentation/metahuman/metahuman-stylized-character-body-rig-editing) · [Ensamblaje](https://dev.epicgames.com/documentation/metahuman/assembly?application_version=5.8) · [LODSync](https://dev.epicgames.com/documentation/metahuman/lodsync-component-for-unreal-engine).

## Reproducción

Usar un proyecto vacío llamado Studio061d con PythonScriptPlugin, EditorScriptingUtilities y MetaHumanCharacter activados. Ejecutar UnrealEditor.exe con la ruta del estudio y `-ExecutePythonScript="<ruta absoluta a Tools/Art061d/verify_creator.py>" -dx12 -sm6 -RenderOffscreen -unattended -nosound`. Cada ejecución crea un activo de nombre único en /Game/Validacion del estudio. Revisar la marca CREATOR_VERIFICADO, el JSON y la imagen generados junto a la carpeta Studio. El código de salida del proceso por sí solo no detecta excepciones de Python en esta modalidad.

En la captura frontal se distinguen regiones de color en la piel. El diagnóstico confirma geometría, pelo y vestuario visibles. El material de piel final y el parecido artístico quedan pendientes de validación.
