# Arquitectura
Un módulo C++ LifeSimulator con objetivos Game y Editor. Core y World viven en ALabMode. Entry es el mapa de arranque. InitGame construye el laboratorio en tiempo de ejecución. ALifePlayer usa CharacterMovement, colisión de cápsula y consultas físicas del motor. Enhanced Input crea el contexto por jugador. Las dos cámaras comparten una malla y la exterior utiliza SpringArm. EPosture gobierna el volumen y la postura. FLifeProxy obtiene las secuencias en PreUpdate y mezcla transformaciones locales en Evaluate. ALifeHUD dibuja la interfaz. ULifeProfile guarda el nombre y la calidad en Perfil.

Límites previstos para la siguiente iteración
- Character coordina componentes Camera, Animation, Appearance, Wardrobe e Interaction. Separar los datos de atuendos y los contextos de entrada en activos editables.
- Simulation define el reloj. Needs, Skills, Inventory y Economy serán componentes persistentes y emitirán eventos hacia UI. SaveSystem versionará los datos.
- NPC y Dialogue consumen Interaction. Commerce y Activities operan mediante interfaces de Inventory y Economy. World carga escenarios independientes. Evitar referencias desde Core hacia implementaciones de contenido.

Prueba inicial con TAA, iluminación directa y ambiental, reflejos de pantalla, sombras convencionales, sin Lumen. Objetivo de 60 FPS. Medir a 1080p antes de elegir ajustes finales. No activar Nanite para las primitivas del laboratorio.

## 0.2 · implementación
Eva es el identificador interno de malla. El nombre de la partida sigue siendo Ana de forma predeterminada. El recurso se genera aplicando el objetivo adulto femenino sobre hm08 y adaptando cada proxy mediante coordenadas baricéntricas. Las matrices de enlace llevan los huesos de brazos y piernas desde la postura en A hasta la referencia de movimiento. Las prendas son secciones geométricas distintas en una malla esquelética combinada, sin duplicar el cuerpo. Los grupos de piel se ocultan según las zonas cubiertas por las prendas originales. La chaqueta integra una capa interior.

Wardrobe.cpp controla las secciones TopN, LegsN, ShoeN, HairN, Jacket y Hat. El catálogo de DefaultGame.ini y los nombres de secciones permiten extender series de conjuntos o peinados sin cambiar ALifePlayer. Nuevos conjuntos requieren geometría y máscaras de cobertura en la herramienta de importación. El material dinámico M_Pelo recibe mapa y tono. El HUD usa Canvas y el campo de nombre usa Slate.

FLifeProxy ejecuta dos consultas verticales de suelo en PreUpdate. La evaluación trabaja con las muestras filtradas, ajusta altura de cadera, resuelve rodilla y tobillo con AnimationCore y orienta los pies con la normal. No estira la pierna. Durante salto, asiento y arrastre la influencia disminuye. Hay una oscilación amortiguada para la cadena capilar, variaciones de cuello y torso, flexión al aterrizar y cierre breve del párpado. El rig no incluye simulación de mechones ni dedos independientes. La física del cuerpo sigue delegada a CharacterMovement y Chaos.

El acercamiento a la silla usa posición objetivo, tolerancia de 5 cm y dos segundos de tiempo máximo. Se puede interrumpir. El desplazamiento de la malla se interpola al sentarse o levantarse. La puerta sigue funcionando como en 0.1.

## Actualización 0.3
ABP_Eva hereda de ULifeAnim y delega la evaluación en FLifeProxy. El esqueleto de Eva03 tiene 58 huesos, con tres articulaciones por dedo, dos ojos orientables y una cadena capilar amortiguada. La flexión de los dedos depende de la acción. El anclaje temporal de los pies se calcula en coordenadas de mundo y limita la corrección al alcance de la pierna. Durante Vault se aproxima la muñeca al punto de apoyo durante una ventana de la animación. La colisión del personaje sigue determinada por la cápsula.

Las 16 secuencias comparten esqueleto y la locomoción conserva la fase durante las mezclas. El vestuario actualiza la visibilidad de las 33 secciones en los dos niveles de detalle. El índice 3 del cabello corresponde a Largo. Los tres índices anteriores y la estructura de Perfil se conservan.

## 0.4 · locomoción e interacciones

ABP_Eva sigue usando ULifeAnim y FLifeProxy. La máquina de estados está en ALifePlayer::Tick. La prioridad es aire, cambio de postura, asiento, suelo, agachado, aterrizaje y locomoción. Los estados laterales, de retroceso y de giro se activan en primera persona. En tercera persona se mantiene la orientación al desplazamiento. BS_Paso interpola cinco secuencias entre 0 y 560 cm/s con fase compartida. Las acciones AM_Kneel, AM_Perch, AM_Land y AM_Vault se evalúan por su primera pista a tiempo normalizado. El código gestiona entrada y salida. No se usan eventos de montaje, Motion Matching ni un Control Rig. Para regenerar contenido ejecutar character.py, motion.cjs y check_rig.py, después import.py, finish.py y montages.py en Unreal. Son necesarios los datos privados originales indicados en Assets.

Los puntos de apoyo del pie y del antepié se consultan en el hilo de juego. La resolución de dos huesos y las correcciones de pelvis trabajan sobre la pose local. En Vault la dirección de la mirada queda separada del punto de apoyo. La muñeca intenta alcanzar el borde sin alargar el brazo. Una caja adicional comprueba el espacio al tumbarse y al iniciar el arrastre. No cubre todo el barrido rotacional entre fotogramas.

El rostro tiene pesos adicionales en comisuras y cejas. Los dos mechones laterales responden al giro. La cadena posterior amortiguada limita los ángulos y proyecta tres puntos guía para evitar que la melena cruce el plano de la espalda. El plano sigue al torso y la referencia del cuello. El sombrero reduce el rango de giro. Se mantienen tres LOD de la malla combinada.

El circuito se ejecuta con -game -LifeTest durante 68 segundos simulados. -LifeShots guarda una captura por intervalo. -LifeFilm fija el paso a 1/24 de segundo y guarda fotogramas consecutivos de varios tramos. Ejecutar cada variante por separado. Tools/Report.ps1, Tools/Performance.ps1 y Tools/Film.ps1 leen el empaquetado local. La pasada sin capturas es la referencia de rendimiento. Las trazas CONTACT aproximan la distancia vertical al suelo restando 9 cm a la altura del tobillo, incluso durante el balanceo. LEDGE mide la distancia vertical de la muñeca al borde. Ninguna mide las fuerzas ni todos los vértices de contacto.
