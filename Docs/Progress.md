# Life Simulator 0.3 · 16 de diciembre de 2026

[Ejecutable Windows](../Builds/0.3/Windows/LifeSimulator.exe) · [Capturas](../Screenshots/0.3) · [Recursos](Assets.md)

Se conservan el laboratorio, las entradas y el formato de Perfil.sav. Cada carpeta de Windows usa su propio directorio de guardado. El circuito escribe en Prueba03. La versión 0.2 se mantiene en Builds/0.2 y en la etiqueta life-0.2.

## Protagonista

- Se suavizó la malla del rostro y se ajustaron mejillas, mentón, comisuras y cejas. La piel usa dispersión subsuperficial y el iris tiene material propio. Los ojos cambian ligeramente de dirección.
- Se incorporó la media melena al vestuario. Tres tramos articulados responden al movimiento. El conjunto tiene 58 huesos y 33 secciones. Los diez dedos flexionan sus articulaciones según la acción.
- ABP_Eva utiliza mezcla nativa con 16 secuencias. Se añadieron paso lento, trote, caída, aterrizaje, transición de asiento, apoyo de rodillas y paso de obstáculos. Se revisaron la altura de las manos en arrastre, el anclaje de los pies y el alcance de los brazos.

## Comprobaciones

UE 5.8.4 compiló LifeSimulatorEditor Win64 Development y BuildCookRun terminó correctamente. Windows rechazó una DLL anterior con el código 4551. La compilación posterior cargó sin modificar la política ni instalar certificados. Los registros locales son Saved/build03.log, Saved/pack03.log, Saved/graphics03.log, Saved/Windows03.log y Saved/Circuito03.log.

El circuito -game -LifeTest superó las 30 comprobaciones en el editor y en ambas pasadas empaquetadas. Se verificaron las dimensiones de 28 PNG y se revisaron, entre otras, las vistas del rostro, perfil de la melena, silla, primera persona y arrastre. Las pruebas usan entradas inyectadas y acciones directas. La activación de Vault no mide el contacto de cada mano.

Con Direct3D 11 fuera de pantalla a 1920 por 1080 en RTX 5050 Laptop y límite de 60, los 52 intervalos sin capturas dieron 60,02 FPS de media y un rango de 59,97 a 61,09 por intervalo. Con capturas se obtuvieron 51,39 FPS. Consultar [Circuito03.csv](Circuito03.csv) y [FPS03.csv](FPS03.csv). Es una medida del laboratorio con muestreo de un segundo, sin garantía de mínimos por fotograma.

El editor cargó Entry en 10,99 segundos. Volvieron a aparecer 14 mensajes Condition failed de LogAutomationTest en Saved/Editor03.log, también reproducidos en la plantilla vacía durante 0.2. No aparecieron en las pasadas del juego.

## Pendiente antes de los escenarios

En primer plano quedan cejas y pestañas dentadas, una línea frontal marcada y puntas rígidas en la melena. Faltan expresiones faciales completas, calibración de piel y colisiones por mechón. El reductor de LOD indicó que el 15,28 % de las aristas se comparte entre más de dos triángulos. Falta depurar la topología y revisar a distancia las combinaciones de prendas.

Puede haber deslizamiento lateral y penetraciones en apoyos extremos, ropa y sombrero. Faltan giros con pie plantado, arranques y frenadas específicos, Blend Space y montajes propios. La silla sigue usando aproximación directa. Falta probar manualmente F2, ratón, pausa y persistencia tras un reinicio completo. No se crearon escenarios definitivos.

---

# Life Simulator 0.2 · 16 de diciembre de 2026

La rama de trabajo conserva el módulo y el laboratorio de 0.1. Al comenzar se verificó el código contra 6017399 y se creó la etiqueta life-0.1. No había Blueprints propios en Content. La malla anterior, sus materiales y nueve secuencias permanecen en el árbol de origen. El juego nuevo utiliza Eva. Ejecutables separados en Builds/Windows y Builds/0.2/Windows.

## Revisión y validación

- UE 5.8.4, changelist 58902052. Compilación LifeSimulatorEditor Win64 Development y empaquetado BuildCookRun satisfactorios. El compilador sigue siendo posterior al recomendado por Epic. Se desactivó Zen Store para el empaquetado local después de un reintento de conexión al servicio local.
- Al iniciar el editor 0.1 se produjeron 14 mensajes LogAutomationTest con Condition failed. La misma instalación sobre TP_BlankBP, sin cargar el módulo LifeSimulator, reprodujo los 14 junto a las mismas entradas de UnifiedErrorTest. Se clasifican como mensajes reproducibles del entorno de editor. No se identificó la aserción interna exacta. También reaparecieron al abrir 0.2. Comparar Saved/EditorAbierto.log, Saved/MotorBase.log y Saved/Editor02.log. Ninguna de las dos pruebas finales del ejecutable registró esos errores.
- El primer ciclo de compilación detectó un nombre de variable en conflicto y un enlace incorrecto del evento de Slate. Tras corregirlos se ejecutó -game -LifeTest en el editor y en Windows. La primera prueba empaquetada fue reducida a 888 por 500. La carrera terminaba en el aire al salir de una plataforma. Se aisló la carrera en suelo plano y se forzó 1080p.
- La compilación final pasó 22 de 22 verificaciones en Saved/WindowsTest.log con capturas y 22 de 22 en Saved/Circuito.log sin ellas. Incluyen carga de malla, desplazamientos, salto, resistencia, silla, cambios de vista, posturas, selección de cuatro conjuntos, relectura de la partida de prueba y cancelación del acercamiento. Los controles se ejercitaron mediante acciones inyectadas y llamadas directas. No equivalen a una prueba manual de todos los botones.
- Se inspeccionaron imágenes reales. Screenshots contiene 22 PNG comprobados a 1920 por 1080. Se ajustaron la altura de cámara en arrastre, la luz sobre el rostro, el ángulo de piernas al sentarse y el encaje del sombrero. El material de pelo se guardó con soporte para mallas esqueléticas. En rampa se registró una normal vertical de 0,970 y diferentes desplazamientos para ambos pies. Se comprobó el descenso de escaleras y la marcha en terreno irregular. Esto no mide por sí solo cada contacto de la suela.

## Rendimiento

RTX 5050 Laptop, D3D11, renderizado fuera de pantalla, 1920 por 1080, calidad 2 y límite de 60. Se usaron recuentos de fotogramas y tiempo de reloj en 43 intervalos de aproximadamente un segundo. En Docs/Circuito.csv el promedio es 58,42 FPS, con intervalos de 46,46 a 61,12. Se observó una caída en la parte final. Con capturas periódicas, Docs/FPS.csv registra 48,68 de media. El límite no garantiza 60 FPS continuos.

Docs/Comparativa.csv contiene ocho mediciones con cámara frontal fija, sin límite ni capturas, con un segundo de calentamiento y tres de muestreo por variante. El caso completo dio 191,53 FPS en reposo. El material simple llegó a 234,23 y ocultar la malla a 215,16. Las diferencias pequeñas al quitar pelo, IK o sombras están dentro de la variabilidad de una sola pasada. No son tiempos aislados de GPU ni la velocidad esperada al jugar.

## Limitaciones

El nivel de detalle es el de un personaje de juego con texturas convencionales. Faltan piel con dispersión subsuperficial calibrada, ojos más detallados, animación individual de los dedos y LOD específicos. El pelo usa un resorte sobre un hueso, sin colisión por mechón. El parpadeo es procedimental. Puede haber intersecciones en flequillo, sombrero, faldas y poses extremas. La chaqueta incluye una camisa propia. El catálogo depende de secciones preimportadas.

Se conservan nueve secuencias adaptadas con mezcla nativa y correcciones de postura. Faltan clips específicos para trepar con apoyo de manos, giros plantados, transición completa al suelo y silla, arranque, frenado y caída. No hay Animation Blueprint, Blend Space ni Montage propio. La aproximación directa a la silla puede cancelarse, pero no rodea obstáculos. Aún puede haber deslizamiento de pies, sobre todo en desniveles y marcha lateral en primera persona. El campo F2, el ratón y el guardado a través de un reinicio manual completo siguen sin validación interactiva. No se construyeron los escenarios definitivos.

---
# Histórico 0.1
# Estado del prototipo
Windows 11 Home 10.0.26300, Ryzen 7 260 de 8 núcleos, Radeon 780M y RTX 5050 Laptop, RAM utilizable 31,26 GiB y 48,47 GiB libres antes de comenzar. UE 5.8.4, VS Community 18 con MSVC 14.51, SDK 10.0.26100, Node 20, Git y Git LFS. Unreal recomienda MSVC 14.50. Se compiló con la versión instalada.

## Evidencia
- LifeSimulatorEditor Win64 Development compilado. Importación final de malla, materiales y nueve secuencias con cero errores y una advertencia. La importación inicial avisó de la escala de dedos en el activo físico. El movimiento usa una cápsula independiente.
- Ejecución sin gráficos para validar el arranque. Pruebas posteriores a 960 por 540 con Direct3D 11 fuera de pantalla. Se inyectaron acciones de Enhanced Input. Se verificó el cambio de perspectiva, marcha, subida de 170 cm, Duck, Crawl, Leap, Run, recuperación de energía y Seat. No equivalen a una sesión manual con todas las teclas.
- Registros locales en Saved/build.log, Saved/graphics.log, Saved/package.log y Saved/WindowsTest.log. Capturas del editor en Saved/Screenshots/WindowsEditor. El ejecutable inicial arrancó sin editor.

## Trabajo pendiente
La malla estilizada no satisface el requisito final de realismo. Falta obtener y validar una protagonista realista con ropa modular, cabello y accesorios. No hay simulación capilar, IK de pies, Control Rig conectado, Animation Blueprint ni montajes cancelables. La mezcla de poses es nativa. Arrastre, salto y silla requieren captura de movimiento específica. Hay riesgo de deslizamiento, contacto imperfecto y penetración de extremidades fuera de la cápsula, especialmente tumbada. El impulso ante obstáculos no incluye apoyo de manos. La puerta alterna visibilidad y colisión. No se añadió espejo.
 
Faltan UMG, Data Assets de configuración, contenido Blueprint propio, menú de reasignación y validación manual de pausa, ratón, giro, puerta, escalada y cambios de perfil. No se ha medido el objetivo de 60 FPS a 1080p. Los sistemas de vida futuros solo tienen límites descritos en TDD.

## Última validación
BuildCookRun terminó correctamente. Tools/Verify.ps1 superó las 13 comprobaciones en Saved/graphics.log y Saved/WindowsTest.log. En el ejecutable Win64 la resistencia cayó a 89 y volvió a 100. El proceso finalizó normalmente. El editor cargó Entry en 16,57 segundos. Su arranque produjo 14 mensajes LogAutomationTest con el texto Condition failed sin identificar la condición. Quedan por investigar. No aparecieron en la validación del ejecutable.
