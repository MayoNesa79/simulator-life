# Segunda iteración de protagonista · 0.6.1b

[Comparación A, B, C, E y F](../Screenshots/0.6.1b/Comparacion.png) · [Vistas individuales, expresiones y mediciones](../Screenshots/0.6.1b/)

La decisión de identidad y el nombre siguen pendientes del propietario. Se busca una protagonista adulta de 18 años, cuerpo fijo, expresividad facial, cabello y maquillaje personalizables, con tercera persona prioritaria. La edad es una especificación artística. Las candidatas E y F son estudios editables en Blender. A, B y C son las referencias Rocketbox de la primera iteración.

## D · MetaHuman

Se activó MetaHumanCharacter en el proyecto aislado Studio061b de UE 5.8.4. El editor registró «MetaHuman Optional Content folder not found. MetaHuman Creator plugin initialized with limited features.» La comprobación IsOptionalMetaHumanContentInstalled busca Content/Optional, TextureSynthesis y BodyTextures en el plugin. Las tres rutas faltan en la instalación local. Esta iteración no produjo un MetaHuman personalizado ni verificó la adaptación del cuerpo y la ropa en Creator. Para evaluar D, el componente que debe habilitarse en las opciones del motor del Epic Games Launcher es **MetaHuman Creator Core Data**. Tras instalarlo, proponer proporciones propias, ensamblar la identidad y probar una prenda sobre ese cuerpo. [Condiciones de Epic](https://www.metahuman.com/license)

## E · Escultura con rizos

Cuerpo completo MakeHuman hm08, con mezcla de dos bases femeninas adultas, escultura por objetivos de labios, comisuras, nariz, mandíbula y ojos. Se modificaron estatura relativa, cintura, cadera y extensión de las manos. La malla conserva los dedos y sus pesos originales adaptados al rig. Los ojos, cejas, pestañas, pelo, conjunto casual y calzado son objetos independientes. Una máscara reversible oculta la piel cubierta. La camiseta y el short pertenecen al mismo objeto de conjunto. Para intercambiarlos independientemente habrá que separar sus superficies y sus máscaras.

Se sustituyó el primer ensayo de pelo por 4200 rizos geométricos propios y una cubierta de cuero cabelludo. Dan una silueta reconocible desde detrás. El detalle revela espirales demasiado uniformes y el brillo contribuye a su aspecto de cordón. El primer plano del motor también muestra brillo fuerte en mejilla y nariz y sombra dura a un lado de la cara. Blender incorpora rugosidad, microrelieve procedural y dispersión subsuperficial. La exportación glTF de estudio requiere reconstruir estos componentes en un material de piel de Unreal.

El rig de autoría tiene 163 huesos. La pose visible suma 995 340 triángulos, de los cuales 907 200 pertenecen a las espirales y 74 128 a la piel visible subdividida. La prioridad de esta densidad fue evaluar silueta y primeros planos. Para la cámara jugable se propone conservar la forma exterior mediante grupos de rizos o tarjetas y reservar el modelo denso para fotografía próxima. No se han construido ni comprobado esas transiciones LOD. La piel y la ropa usan color a 2048², los ojos a 1024² y cejas y pestañas a 512². El pelo usa tres pigmentos propios. El modelo dispone de claves de parpadeo, sonrisa y tristeza. Las pruebas de Blender incluyen seguimiento de párpados y cejas por las piezas faciales y el pelo vinculado a la cabeza. Queda pendiente la simulación de mechones y el movimiento de dedos en animación.

## F · Estudio de estilización VRM

Fuente VRM1_Constraint_Twist_Sample v1.0.1 de pixiv. Se adaptaron el sombreado de piel, ojos, pelo y ropa a materiales iluminados, el tinte ciruela del pelo y el verde de la camiseta en Blender. Se ajustaron ambos brazos y los auxiliares que mantienen las mangas sobre el hombro. Es el extremo anime de la comparación. Tiene una silueta limpia a distancia y expresiones legibles. Las facciones y el cabello se leen como anime incluso bajo luz real. El rostro tiene menos volumen aparente del buscado para un MMORPG de realismo estilizado.

El rig importado tiene 154 huesos y 36 470 triángulos visibles, distribuidos entre cuerpo y prendas (12 814), cara (7056) y pelo (16 600). Las claves de la cara cubren ojos, boca y expresiones. Se renderizaron sonrisa, tristeza y parpadeo reales. El VRM conserva información de humanoide y restricciones. Los materiales de ropa se identifican por separado dentro de la malla Body. Hay que separar las prendas y comprobar qué regiones del cuerpo faltan bajo ellas antes de diseñar el vestuario modular. La pose de Unreal usa una extracción estática. En ella la camiseta se ve blanca y el pelo castaño, por lo que los tintes del grafo Blender necesitan parámetros equivalentes en UE. La fuerte sombra facial pone de manifiesto la necesidad de preparar normales y un material facial específico. Los mapas y sus tamaños exactos figuran en F.json; cuerpo a 2048², cara a 1024², ojos a 1024 × 512. Las físicas y restricciones VRM requieren traducción o un importador validado con UE 5.8.4.

## Vista real y rendimiento en Unreal

Cuatro mapas temporales en Saved/Art061b/Studio. La exportación tomó la pose de Blender y se importó como ocho mallas estáticas de E y tres de F. El estudio contiene dos luces direccionales, suelo, fondo y una cámara. Las capturas UE- son imágenes reales del motor y las demás son renders Blender. La animación facial se probó en Blender. Las escenas de UE validan composición, sombras y transferencia de materiales. La prueba de movimiento del personaje activo es independiente.

UnrealEditor en modo juego, DX11 fuera de pantalla, salida 1920 × 1200, escala solicitada 87 %, sombras de calidad 2, límite 60 FPS, VSync desactivada. Equipo de referencia Ryzen 7 260, RTX 5050 Laptop, 32 GB DDR5. Una pasada por vista de 900 fotogramas, captura en el fotograma 300 y análisis de 547 muestras posteriores. Se excluyó la pausa por escritura del PNG detectada en el primer intento. Mediana y peores casos de una partida larga con movimiento y streaming requieren pruebas en un ejecutable empaquetado.

| Pose estática | FPS medios | FPS mínimos | P95 ms | P99 ms | Fotogramas bajo 45 |
|---|---:|---:|---:|---:|---:|
| E rostro | 60,00 | 56,52 | 16,99 | 17,10 | 0 |
| E cuerpo | 60,00 | 56,34 | 17,03 | 17,21 | 0 |
| F rostro | 60,00 | 56,92 | 17,03 | 17,25 | 0 |
| F cuerpo | 59,99 | 57,29 | 16,97 | 17,12 | 0 |

Como referencia jugable, la auditoría de 0.5 a 1200p y escala 87 % registró 45,36 FPS de media, mínimo 32,32 y P99 30,21 ms en el circuito empaquetado. El umbral de 45 FPS en condiciones normales de juego aún requiere validación con la nueva candidata animada. La compilación LifeSimulatorEditor Win64 Development finalizó correctamente y el circuito gráfico de regresión de Eva05 pasó sus 53 comprobaciones en Saved/Art061b/Regression.log.

## Procedencia y reproducción

- E usa los datos CC0 de MakeHuman y las prendas del paquete de sistema. Los hashes y las descargas de referencia ya están en [Docs/Assets.md](Assets.md). Fuente de MakeHuman en Saved/Sources/makehuman-master y recursos del paquete en Saved/Sources. [Licencia de modelos exportados](https://static.makehumancommunity.org/makehuman/faq/can_i_sell_models_created_with_makehuman.html).
- F deriva de © 2022 pixiv Inc. Revisión 52e006029a3180f004a3fcbcdbfe2cb8ee193d89. [Archivo fuente](https://github.com/pixiv/three-vrm/blob/52e006029a3180f004a3fcbcdbfe2cb8ee193d89/packages/three-vrm/examples/models/VRM1_Constraint_Twist_Sample.vrm). Guardar en Saved/Art061b/source.vrm. SHA256 12c2b97e95e700783a6a550dc0eee2d7880aeedccef9ae67bc4c5a2f0f2631a2. El manifiesto incorporado autoriza avatarPermission everyone, uso comercial corporation, modificación y redistribución. Excluye uso antisocial o de odio, político o religioso. Conservar las condiciones específicas al distribuir datos adaptados. [VRM Public License 1.0](https://vrm.dev/en/licenses/1.0/).
- Con bpy 4.3 y NumPy ejecutar desde la raíz Tools/Art061b/studies.py una vez con argumento E y otra con F. A continuación ejecutar facial.py y contact.ps1. Las escenas editables son Saved/Art061b/E.blend y F.blend. El estudio conserva los mapas bajo Saved/Sources y los datos de pixiv. Para reconstruir las vistas UE usar un proyecto local temporal llamado Studio061b en Saved/Art061b/Studio con PythonScriptPlugin, EditorScriptingUtilities y MetaHumanCharacter habilitados. Ejecutar scene_ue.py con el commandlet PythonScript y después measure.ps1 con -Frames 900. Los modelos no requieren servicios de pago para la prueba.

## Selección y migración propuesta

Recomiendo E para continuar hacia realismo estilizado por el volumen de labios, nariz y mejillas en perfil, el cuerpo completo recuperable y la independencia de pelo y ojos. F permite valorar cuánto anime desea el propietario. El realismo de los materiales y el acabado de los rizos de E quedan pendientes de aprobación. El presupuesto de pelo debe probarse con animación antes de fijarlo.

Tras la selección, crear un SkeletalMesh independiente y verificar escala, pose base, manos y el perfil de retargeting para pelvis, extremidades y dedos. Mantener las cámaras, entrada, resistencia y cápsula del controlador. Adaptar los nombres de huesos de Motion.cpp, las referencias de Player.cpp y los materiales y máscaras de Wardrobe.cpp. En E sincronizar claves de cara, cejas y pestañas, preparar máscaras de maquillaje y LOD de cabello. En F traducir expresiones y auxiliares VRM, restaurar tintes y reconstruir zonas ocultas si se elige su cuerpo. Probar andar, correr, girar, sentarse, ocultar cabeza y cabello al mirar abajo en primera persona y verificar sombra y silueta en tercera. Medir el circuito empaquetado antes de decidir la sustitución.
