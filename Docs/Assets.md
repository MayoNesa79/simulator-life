# Recursos
El personaje provisional usa [Michelle](https://github.com/mrdoob/three.js/blob/dev/examples/models/gltf/Michelle.glb) y movimientos de [Xbot](https://github.com/mrdoob/three.js/blob/dev/examples/models/gltf/Xbot.glb) del repositorio Three.js. Esqueleto Mixamo. [Adobe](https://helpx.adobe.com/be_en/creative-cloud/faq/mixamo-faq.html) permite integrar personajes y animaciones Mixamo en videojuegos. La licencia MIT del código de Three.js no certifica por sí misma cada recurso externo. Mantener el repositorio privado y verificar la procedencia específica antes de publicar o distribuir los archivos editables. Soldier se descargó para evaluación y no se usa en el juego.
 
Tools/motion.cjs procesa Saved/Sources/{Michelle,Xbot}.glb con Node y genera Saved/Ana.glb. Tools/import.py usa Interchange del editor y crea los recursos de Content/Ana. Conservar las versiones importadas en LFS. No se necesita Node para jugar. La conversión adapta rotaciones a la base de cada hueso y conserva longitudes. Las poses especiales son aproximaciones derivadas de estos movimientos.
 
Geometría y materiales básicos de Epic incluidos en UE 5.8.4, sujetos a su licencia de motor. Se evaluó [MetaHuman](https://dev.epicgames.com/documentation/metahuman/assembly?application_version=5.8) como alternativa futura de mayor detalle. No se ensambló un personaje MetaHuman.

## 0.2 · protagonista
La geometría, el esqueleto, los pesos y el objetivo caucasian-female-young proceden de [MakeHuman](https://github.com/makehumancommunity/makehuman/blob/master/LICENSE.md). Se usaron sus datos CC0 y el [paquete oficial CC0](https://static.makehumancommunity.org/assets/assetpacks/makehuman_system_assets.html). No se incorpora el código AGPL al ejecutable.

- Cuerpo fijo hm08, piel young_caucasian_female, ojos low-poly marrones, eyebrow008 y eyelashes01.
- Pelo ponytail01, bob01 y braid01. Complemento fedora01. Calzado shoes01 a shoes04.
- Prendas de female_casualsuit01, female_sportsuit01, female_casualsuit02, female_elegantsuit01 y chaqueta adaptada de male_casualsuit05. Los nombres indican el origen de los archivos, no modifican la anatomía.
- Se reutilizan los movimientos de Xbot de 0.1. Se revisó [Animation Starter Pack](https://www.fab.com/listings/98ff449d-79db-4f54-9303-75486c4fb9d9) para el maniquí clásico, sin importarlo. [MetaHuman Creator](https://dev.epicgames.com/documentation/metahuman/getting-started-with-metahuman-creator-in-unreal-engine?application_version=5.8) ofrece mayor detalle facial y requiere servicios en la nube para el rig y las texturas. No se obtuvo una licencia gratuita confirmada para la [alternativa de Fab](https://www.fab.com/listings/3faf969f-6f57-4d7c-b2e0-f30fa05d2cf9). Se eligió MakeHuman por su vestuario adaptable, datos accesibles y licencia. El procesamiento directo sustituye al paso por Blender o MPFB.
- Entorno de desarrollo local en Saved/py con NumPy 2.4.6 y SciPy 1.17.1 de PyPI, licencias BSD y avisos de componentes en dist-info. Ninguno se distribuye con el juego.

Fuentes locales de regeneración en Saved/Sources. El archivo [system.zip](https://files.makehumancommunity.org/asset_packs/makehuman_system_assets/makehuman_system_assets_cc0.zip) tiene SHA256 B542127A8E25547C7C29C19F2D1D2ADB9A664C80396ECD694095DBC8028A0107. El [archivo del repositorio](https://codeload.github.com/makehumancommunity/makehuman/zip/refs/heads/master) tiene SHA256 D1EDA624CC0F5A13F23AC6A938FC3DD58F0819121BA086D6D98DAF89A758F486. El flujo de 0.2 usa character.py, motion.cjs, import.py y hair.py. Los uasset ya importados se conservan en Git LFS.

## 0.3 · refinamiento de Eva
Se reutilizaron los archivos locales CC0 de MakeHuman ya identificados en 0.2. Se incorporaron la segunda textura young_caucasian_female2, cejas eyebrow010, la capa de iris de high-poly con brownlight_eye, y el peinado long01 ajustado a media melena. Se conservaron los tres peinados anteriores, las pestañas y las prendas. Para la expresión se usaron los objetivos de comisuras, anchura y altura del mentón, posición de las cejas y volumen de ambas mejillas. No se compraron recursos.

Los movimientos parten de los mismos clips Xbot. Las nuevas rotaciones, poses clave y transiciones fueron adaptadas dentro del proyecto. No son nuevas sesiones de captura de movimiento. La fuente de construcción es Tools/character.py seguida de Tools/motion.cjs y Tools/check_rig.py. En Unreal, Tools/import.py importa el GLB y Tools/finish.py genera los materiales, el Animation Blueprint y el segundo nivel de detalle. La versión preparada se encuentra en Content/Eva03.

## 0.4 · evaluación y procedencia

Se mantienen en privado los datos CC0 ya obtenidos de MakeHuman, el cuerpo adulto fijo, la segunda piel y el vestuario de 0.3. Se reutilizaron eyebrow010, la textura brown_eye de ojos y eyelashes02, los objetivos de labios y los mapas de las cuatro mallas capilares. Se evaluó eyebrow009 y se descartó por la pérdida de definición en primer plano. Tools/character.py normaliza las filas de índices simples y baricéntricos de las pestañas. El juego usa Content/Eva04. Tools/motion.cjs incorpora cinco secuencias adaptadas del material Xbot existente. Las poses derivadas no son capturas nuevas. La distribución de las fuentes de Xbot sigue pendiente de verificar.

- [MetaHuman Creator](https://dev.epicgames.com/documentation/metahuman/getting-started-with-metahuman-creator-in-unreal-engine?lang=en-US) ofrece una base facial de mayor detalle. El autorig y la síntesis de texturas utilizan servicios en la nube. Hay componentes de Creator en UE 5.8, pero no se encontró una protagonista ensamblada para el cuerpo y las prendas del proyecto. Los [requisitos de memoria](https://dev.epicgames.com/documentation/metahuman/metahuman-hardware-requirements-in-unreal-engine?lang=en-US) aconsejan probar el ensamblado y los LOD optimizados antes de sustituirla. No se midió MetaHuman en esta máquina.
- Se revisaron en Fab las muestras gratuitas [MetaHumans](https://www.fab.com/listings/0281d63e-71f7-4e07-a344-5fa721ac4d35?lang=en) y [Game Animation Sample](https://www.fab.com/listings/880e319a-a59e-4ed2-b268-b32dac7fa016). Su adopción exige obtener los proyectos, validar la versión, adaptar el esqueleto y comprobar las prendas o los contactos de las animaciones. La ficha de [Isadora](https://www.fab.com/listings/5e861d71-dc2e-44de-a176-185ff0c804ba) excluye el pelo. No se confirmó una descarga gratuita de ese personaje. También se revisó la [licencia de Reallusion](https://www.reallusion.com/license/content.html?id=license-contact-form) sin localizar una adquisición gratuita ya autorizada para Ana. No se hizo ninguna compra ni se incorporaron esos recursos.
- [Escalabilidad del pelo en Unreal](https://dev.epicgames.com/documentation/en-us/unreal-engine/groom-scalability-and-performance-with-unreal-engine). Se conservan las láminas texturadas sobre malla esquelética con transparencia recortada y reducción de geometría. No hay guías Groom de origen ni se presupone el coste de renderizarlas.
- [imageio-ffmpeg 0.8.2](https://pypi.org/project/imageio-ffmpeg/) con licencia BSD-2-Clause para el envoltorio y FFmpeg 9.0.2 de Gyan (GPL v3 o posterior según ffmpeg -L) para codificación local, instalado en Saved/py. El ejecutable del codificador no se incluye en el juego.

## 0.5 · evaluación
Se descargó [Human Base Meshes 1.4.1](https://download.blender.org/demo/asset-bundles/human-base-meshes/human-base-meshes-bundle-v1.4.1.zip) de Blender Studio, [catálogo de recursos](https://www.blender.org/download/demo-files/). Archivo SHA256 811F43ACCBB31A88266D932F8F5563B2D13586FCA0BA2693AAD1F5FE582B3515. Herramienta de evaluación local [bpy 4.3.0](https://pypi.org/project/bpy/4.3.0/) y NumPy 1.26.4, instalados aparte. No forman parte del ejecutable.

### Procedencia de la propuesta 0.5

- La malla principal es GEO-body_female_realistic del paquete de Blender Studio. El README incrustado declara CC0 para los recursos del paquete. Se leyó la malla base sin ejecutar scripts ni los controladores de los modificadores. El archivo también incluye un aviso CC BY del Rain Rig, que no se importó. Como crédito de procedencia, Blender Studio y colaboradores de Human Base Meshes, Blender Foundation. La herramienta bpy se usa solo en producción.
- Se adaptaron la geometría del rostro, la estatura, la silueta, los ojos, el delineado y las cejas. Tools/palettes05.cjs genera mapas de color de piel, iris, maquillaje y transparencias por fórmulas propias. Tools/fit05.py genera cintas de cabello y el ajuste a la ropa. Las manos desde la muñeca, la referencia anatómica para ajustar la ropa, los pesos de referencia, los peinados base, sombrero, prendas y zapatos provienen de los datos CC0 ya registrados de MakeHuman. Su [FAQ de distribución](https://static.makehumancommunity.org/makehuman/faq/can_i_sell_models_created_with_makehuman.html) permite modificar y distribuir los modelos exportados en juegos. El código de MakeHuman y los programas de autoría no se empaquetan.
- Los movimientos mantienen la procedencia ya descrita de Xbot. [Adobe](https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html) permite el uso de movimientos Mixamo en videojuegos. El GLB intermediario de Three.js sigue sin una cadena de autorización independiente comprobada para todos sus clips. Antes de una publicación pública se debe obtener y documentar una copia directa autorizada o sustituirlos. Mantener privados los archivos de trabajo. El build es de desarrollo local. No se compraron activos ni se extrajo contenido de videojuegos.

### Alternativas para la nueva identidad

| Candidata | Imagen, ropa y movimiento | Licencia y decisión |
| --- | --- | --- |
| Blender Studio realista | Anatomía de escala humana y topología detallada. Permite estilizar el rostro. Hay que crear materiales, pelo, rig y ajuste al vestuario. | CC0. Integrada y medida en el mismo laboratorio. |
| Blender Studio estilizada | La cabeza y los ojos son mayores en relación al cuerpo. La distancia entre los extremos laterales de la cabeza en la zona de orejas supera 26 cm en la base de 162 cm. Requeriría modificar más la cara, pelo y ropa. | CC0. Comparación geométrica en Blender, sin montaje en UE. |
| [MetaHuman](https://www.metahuman.com/license) y [muestra de Fab](https://www.fab.com/listings/0281d63e-71f7-4e07-a344-5fa721ac4d35) | Mayor potencial en expresiones y piel. Requiere adaptar rig, prendas y pelo, elegir LOD y medir memoria. Creator usa servicios remotos para generar rig y texturas. | Condiciones de Unreal y del recurso. Se descartó un cambio de arquitectura sin contar con una candidata armada y validada. |
| [Modelo estilizado gratuito de Fab](https://www.fab.com/listings/2a826000-3ef5-472a-ae9b-cd5222990e6c) | Personaje de fantasía pintado a mano, con rig. Faltan equivalencias de vestuario contemporáneo y animaciones domésticas. | No adquirido. La [licencia estándar de Fab](https://www.fab.com/eula) permite integrar y modificar activos sujetos a ella, sin redistribución aislada. Hay que verificar la licencia concreta al obtener cada artículo. |
| [VRoid Studio](https://vroid.pixiv.help/hc/en-us/articles/4402614652569-Do-VRoid-Studio-s-sample-models-come-with-conditions-of-use) | Buen control de mechones y ropa, proporciones anime más marcadas. Implicaría convertir VRM, materiales y pesos. | Los términos de los ejemplos varían. No se importó ninguno. |

Se usaron láminas con máscara, pesos e inercia en vez de añadir a esta malla un Groom sin guías ni presupuesto medido. Solo el modelo 0.4 y la propuesta con base de Blender cuentan con comparación visual en el juego. No se atribuyen FPS, calidad o compatibilidad medidas a los demás candidatos.

## 17 de diciembre de 2026 · Conservación
Se mantienen los recursos importados y las evidencias visuales versionadas en Git LFS. Las fuentes de trabajo en Saved, las compilaciones y los ZIP locales de Screenshots quedan fuera de Git. Esta etapa no añade recursos ni modifica licencias.

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Art061b.md).

## 0.6.1c · Diseño de protagonista

G y H utilizan la base y el rig MakeHuman CC0, el objetivo caucasian-female-young, young_caucasian_female2, ojos high-poly con bluegreen_eye, eyebrow012, eyelashes03, bob02, female_casualsuit01 y shoes01. Se adaptaron la forma, la paleta del cabello y las expresiones. El material editable y las exportaciones quedan en Saved/Art061c. [Procedencia y reproducción](Art061c.md).

## 0.6.1d · Preparación de MetaHuman

Inventario de instalación únicamente. La etapa está pendiente de MetaHuman Creator Core Data. Eva05 continúa activa y esta revisión incorpora cero recursos nuevos.

## 0.6.1d · Creator instalado

El estudio aislado utiliza los recursos locales de Epic WI_DefaultGarment y WI_Hair_M_BobStraight. Las fuentes de Epic, el proyecto de prueba y sus activos permanecen en la instalación y Saved/Art061d. La selección de ranuras es una prueba técnica. [Condiciones de MetaHuman](https://www.metahuman.com/license).
