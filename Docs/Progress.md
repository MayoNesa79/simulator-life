# Life Simulator 0.5 · Propuesta visual para revisión

[Proyecto](../LifeSimulator.uproject) · [Comparador 0.4 y 0.5](../Screenshots/Comparar05.html) · [Capturas](../Screenshots/0.5) · [Movimiento](../Screenshots/0.5/Movimiento.mp4) · [Procedencia y alternativas](Assets.md) · [Diseño](Design/ArtDirection.md)

## Qué cambió

Se propone a Ana con 18 años fijos, iris verde avellana, pelo castaño y una silueta más alta y estilizada. La parte superior de la cabeza se sitúa a 173,5 cm y la coleta alcanza los 176 cm en la pose de referencia del GLB. Son coordenadas del modelo, no una medida descalza. El vestuario no modifica proporciones. La identidad definitiva depende de la revisión del propietario.

El cuerpo y la cabeza son una adaptación de la malla femenina realista de Blender Studio con geometría, rasgos y mapas propios. La base estilizada de Blender se descartó por su proporción de cabeza. El resultado es híbrido. Las manos desde las muñecas, los cuatro conjuntos, el calzado, los accesorios, la base de los peinados, el esqueleto y la biblioteca de movimientos conservan componentes de 0.4. No se reemplazó todo MakeHuman. Se usó la forma anterior como referencia de ajuste al guardarropa. No se añadieron escenarios definitivos, narrativa ni sistemas futuros.

## Inspección artística

En frontal cambian mandíbula, labios, puente nasal, cejas e iris. Se redujo la textura de piel respecto a 0.4 para favorecer el acabado estilizado. Se conservan iluminación, óptica y secuencia de prueba con compensación de altura. El comparador abre ampliado en ambos lados, permite recuperar el encuadre y enlaza los originales. En movimiento las fases no coinciden exactamente.

La primera prueba de la base nueva reveló cuero cabelludo visible debajo de la coleta, láminas suspendidas al mirar de perfil y dedos deformados por la transferencia de pesos. Se ajustó la parte posterior del cráneo y se acortaron las láminas. Se recuperaron las manos articuladas anteriores y se amplió la zona de unión después de detectar dos aberturas en primera persona. Las tomas posteriores de las muñecas se revisaron de nuevo.

Persisten mechones de espesor y color desiguales, poca separación del volumen principal de la melena, una línea de pelo dura, pestañas y expresiones limitadas y posibles cruces de prendas. La cara tiene albedo sintético y reflejos pintados en los ojos. No es una cabeza escaneada ni un sistema de actuación facial. En muñecas hay solape de superficies, sin costura soldada. El reductor de LOD señaló un 14,27 % de aristas compartidas por más de dos triángulos en la malla combinada. No se ha revisado toda combinación de prenda, accesorio y nivel de detalle. Persisten las limitaciones de apoyo en trepa y de suela de 0.4. El perfeccionamiento de animaciones se deja para una fase posterior.

## Verificación y límites

La rama codex/life-0.5 parte de life-0.4 en 212e44f. No se modificaron los ejecutables anteriores ni el ZIP personal de capturas. Las pruebas usan Prueba05. Se comprueban los estados mediante acciones inyectadas y llamadas de prueba, sin cubrir manualmente todo el teclado, F2 y la pausa. Perfil conserva los campos anteriores y añade maquillaje con valor 0 si falta. No se migró ni sobrescribió ninguna partida personal.

UE 5.8.4, Windows 11, Ryzen 7 260, Radeon 780M integrada y RTX 5050 Laptop dedicada. 32 GB de RAM, 31,26 GiB utilizables. NVIDIA informa 8151 MiB de VRAM y controlador 617.42. La unidad C tenía aproximadamente 30 GiB libres al inicio frente al presupuesto de 200 GB. El compilador MSVC 14.51 instalado es posterior a la recomendación del motor. El primer empaquetado terminó, pero la política de integridad de Windows rechazó el inicio del binario con evento 3077. No se cambiaron políticas ni certificados.


Tras corregir las muñecas, los materiales y el zoom, se recompiló LifeSimulatorEditor Win64 Development y se volvió a empaquetar. El [ejecutable](../Builds/0.5/Windows/LifeSimulator.exe) arrancó y completó las pruebas. Tools/Verify.ps1 dio 53 de 53 tanto en el editor con -game -LifeTest como en Windows con capturas y en el circuito sin capturas. Registros locales en Saved/graphics05.log, Windows05.log y Circuito05.log. El editor en español cargó Entry en 11,87 s y volvió a registrar 14 errores Condition failed de LogAutomationTest al arrancar, pendientes de diagnóstico. No aparecieron en el circuito empaquetado. El laboratorio se genera al pulsar Jugar.

## Rendimiento del laboratorio

Windows Development, Direct3D 11 con renderizado fuera de pantalla, 1920 × 1080, calidad 2 y límite de 60 FPS. Intervalos entre actualizaciones del juego, sin medir la presentación física en pantalla ni aislar la sincronización vertical. El límite impide estimar la capacidad máxima y no se extrapola a escenarios futuros.

| Versión | Segundos | FPS medios | FPS mínimos | P99 en ms | RAM media / pico en MiB |
|---|---:|---:|---:|---:|---:|
| 0.4 | 68 | 59,992 | 55,631 | 17,307 | 519,98 / 535,6 |
| 0.5 | 71 | 59,996 | 55,262 | 17,126 | 512,51 / 525,8 |

En 4252 intervalos, mediana de 16,665 ms, P95 de 16,957 ms y máximo de 18,095 ms. NVIDIA registró 586 MiB de VRAM total en uso durante las 14 muestras con el juego activo, cada cinco segundos aproximadamente. La primera muestra de 4 MiB es previa al circuito. No se atribuye el total al proceso. [Memoria de GPU](GPU05.csv) · [Circuito](Circuito05.csv) · [Tiempos](Tiempos05.txt) · [Apoyo](Apoyo05.csv) · [Contactos](Contactos05.csv).

La pasada independiente que escribió 40 PNG de 1080p bajó a 40,468 FPS de media. Se revisaron vistas reales del personaje y se verificaron los enlaces de los 18 pares. El vídeo de 17,5 s reúne 420 fotogramas del juego a 1280 × 720, 24 FPS, con cortes y sin sonido. Se comprobó la decodificación y se inspeccionaron fotogramas. No sirve para medir fluidez en tiempo real.

La etiqueta local life-0.5 identifica la propuesta revisable. Mantener los recursos privados hasta verificar o sustituir los movimientos derivados de Xbot antes de distribuir. Véase [Assets](Assets.md).

---

# Life Simulator 0.4 · 16 de diciembre de 2026

[Ejecutable Windows](../Builds/0.4/Windows/LifeSimulator.exe) · [Comparador visual](../Screenshots/Comparar.html) · [Vídeo](../Screenshots/0.4/Movimiento.mp4) · [Recursos y alternativas](Assets.md) · [Arquitectura](TDD.md)

## Resultado y alcance

Esta versión sirve para seguir probando la protagonista y preparar la integración. No considero cerrado el acabado visual. MakeHuman permite conservar cuerpo fijo, prendas y guardado con un coste razonable. Su piel, pelo y expresiones todavía se distinguen de un personaje de alta fidelidad en primeros planos. Antes de una sustitución conviene validar una cabeza de mayor detalle con animación facial y guías de pelo en un ensayo controlado con la misma ropa, memoria y resolución. No se han construido escenarios definitivos.

Se partió de life-0.3 (117d16b). Las carpetas anteriores siguen intactas. Las dos perspectivas conservan WASD, ratón y V. La ranura del usuario sigue siendo Perfil, independiente en cada carpeta. El circuito usa Prueba04 y comienza con apariencia repetible después de comprobar si encuentra una partida previa. Se verificó la lectura entre procesos y la lectura de cambios de pelo, tono y accesorio en una misma ejecución. Falta probar una partida real de usuario migrada y recorrer manualmente todas las opciones de F2, ratón y pausa.

## Inspección visual y contactos

- Frente a 0.3 se suavizaron las cejas y pestañas, se cambió el iris y se redujo el brillo facial. Comisuras y cejas cambian con la acción. La expresividad es todavía limitada y el parpadeo es procedural. Quedan transiciones duras en la línea del pelo y posibles oclusiones del ojo con el flequillo corto.
- La primera iteración mostró la melena atravesando la espalda al correr. Se corrigió el sentido del balanceo y se añadió la separación de tres puntos respecto al torso. Se revisaron carrera, giro y parada. Las puntas aún se desplazan en grupos. Falta colisión individual de mechones y probar todas las combinaciones de chaqueta y sombrero. El reductor sigue detectando un 15,28 % de aristas compartidas por más de dos triángulos. Se comprobaron tres LOD cargados, sin validar cada cambio a distancia.
- La primera toma tumbada mostró piernas bajo la silla. Ahora la consulta de espacio bloquea ese intento y se repite la acción en suelo libre. La vista de primera persona se revisó de pie mirando abajo, agachada, tumbada y sentada. La cápsula y la caja auxiliar no garantizan ausencia de cruces al girar o en superficies muy abruptas.
- [140 observaciones de pie](Contactos04.csv) en cuatro tramos. Restando 9 cm a la altura del tobillo, los mínimos aproximados fueron −5,65 cm en subida, −0,10 en rampa, −4,62 en descenso y −2,07 en irregular. Se incluye el balanceo. Los valores negativos indican riesgo de penetración y la altura positiva puede corresponder al paso. Falta resolver el apoyo de punta y talón por separado y el deslizamiento en cambios de dirección.
- [Trepa](Apoyo04.csv). La mínima altura de muñecas sobre el bloque pasó de unos 24 cm en la primera medición de editor a 12,7 y 12,6 cm en Windows a los 0,133 s. En la toma lateral, la puntera queda junto al canto y puede cruzarlo. El contacto es breve y no se certifica la palma fija. Requiere una toma específica y restricciones de mano y pie ligadas a las dimensiones del obstáculo.
- Las 21 secuencias reutilizan la base de movimiento anterior. BS_Paso interpola reposo y cuatro ritmos. Hay cuatro montajes, giros y pasos en primera persona. Las fases de arranque y frenada se interpolan y no tienen mocap propio. La lógica de estados sigue en C++ y se evalúan las pistas de montaje directamente. No se construyó un grafo de estados visual ni un Control Rig.

## Resultados en Windows

Se superaron 49 comprobaciones en cada uno de tres registros finales, el editor con gráficos, Windows con capturas y Windows sin capturas. El [comparador](../Screenshots/Comparar.html) reúne diez pares de imágenes. Se seleccionaron 37 capturas reales de 1920 × 1080. Durante la escritura de PNG los 68 intervalos promediaron 41,20 FPS frente a 51,39 en la pasada de 0.3 con capturas. Consultar [FPS04.csv](FPS04.csv). La caída al capturar requiere perfilar la lectura y escritura de imágenes por separado.

Compilación LifeSimulatorEditor Win64 Development, empaquetado BuildCookRun y circuito -game -LifeTest con GPU. Los registros principales son Saved/build04.log, Saved/graphics04.log, Saved/pack04.log, Saved/Windows04.log, Saved/Circuito04.log y Saved/Film04.log. El primer empaquetado falló por una consulta de Blend Space exclusiva del editor. GetBlendSamples().Num() solucionó el problema. Persisten avisos de versión de MSVC y uso obsoleto en Character.h del motor.

Las tres primeras ejecuciones empaquetadas se solaparon y compartieron Prueba04. La relectura falló en la pasada con capturas. Se descartaron sus mediciones y se repitieron las pruebas de rendimiento y de capturas por separado. El vídeo procede de la pasada con tiempo fijo de 1/24 s. Se verificaron la decodificación y fotogramas de los distintos ejercicios. Contiene 420 fotogramas a 1280 × 720 con cortes, sin audio, durante 17,5 s. No representa el rendimiento en tiempo real.

Direct3D 11, RTX 5050 Laptop, calidad 2, límite de 60, renderizado fuera de pantalla a 1920 × 1080, sin sonido. [Mediciones por segundo](Circuito04.csv) y [tiempos entre ticks](Tiempos04.txt). Se midió tiempo de reloj entre actualizaciones, sin aislar el tiempo de GPU ni el de presentación del monitor.

| Medida sin capturas | 0.3 | 0.4 |
| --- | ---: | ---: |
| Media de los primeros 52 intervalos, FPS | 60,02 | 60,01 |
| Media de intervalos de todo el circuito, FPS | 60,02 | 60,01 |
| Intervalo de un segundo más lento, FPS | 59,97 | 59,91 |
| Media global por tiempo transcurrido, FPS | sin dato | 59,99 |
| Mínimo instantáneo, FPS | sin dato | 55,63 |
| Mediana / P95 / P99 de tiempo, ms | sin dato | 16,667 / 17,047 / 17,307 |
| Peor intervalo entre fotogramas, ms | sin dato | 17,976 |
| RAM física del proceso media / pico, MiB | sin dato | 519,98 / 535,6 |

Se midieron 4.072 intervalos entre fotogramas en 68 segundos en la 0.4. No hay base para atribuir importancia a una centésima de FPS entre versiones. El límite de 60 y el escenario técnico impiden extrapolar el coste de escenas futuras. No se midió VRAM.

## Diagnóstico del editor

El editor 0.4 abrió Entry en 11,16 segundos y registró 14 mensajes (Saved/Editor04.log). Dos arranques de control con NullRHI reprodujeron 14 mensajes Condition failed en español y cero en inglés (Saved/Spanish04.log y Saved/English04.log). La plantilla vacía también los reproducía. Engine/Source/Runtime/Core/Tests/Experimental/UnifiedError/UnifiedErrorTests.cpp contiene comparaciones contra textos literales en inglés, mientras el registro español muestra traducciones. Esto apunta a pruebas sensibles a localización. No se identificó individualmente cada aserción ni se cambió el idioma del juego. Windows rechazó algunas compilaciones intermedias con 4551 y eventos 3033 y 3077. Se verificó la carga de la compilación final sin modificar políticas, instalar certificados ni cambiar el motor.

---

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

## 0.5 · evaluación de bases
Se comprobó life-0.4 en 212e44f y se incorporaron los seis documentos de diseño entregados por el propietario. Se conserva el archivo de capturas 0.4.zip del usuario fuera del índice. Equipo detectado con UE 5.8.4, Windows 11, Ryzen 7 260 con Radeon 780M, 32 GB de RAM y RTX 5050 Laptop con 8151 MiB reportados por nvidia-smi. Al inicio la unidad C tenía unos 30 GiB libres. No se presupone que los 200 GB de presupuesto estén disponibles ahora.

## 17 de diciembre de 2026 · Repositorio privado
Compilación Win64 Development del editor satisfactoria. El circuito gráfico de 960 × 540 superó las 53 comprobaciones de Tools/Verify.ps1 en Saved/RepoCheck.log. Se revisó Lab19 del vestuario. MSVC 14.51 sigue por encima de la versión preferida del motor. Se conserva el historial de 0.1 a 0.5. Véase [estado](../PROJECT_STATUS.md).

## 0.6.1 · Investigación artística
Tres candidatas adultas Rocketbox evaluadas en Blender. La elección del propietario precede a la migración de rig, prendas y cámaras de 0.6.2. [Comparación, licencias y plan de integración](Art061/README.md).

## 0.6.1b · Segunda iteración artística
Estudios E (MakeHuman CC0 y rizos propios) y F (VRM de pixiv), expresiones en Blender y cuatro vistas estáticas en Unreal. D requiere MetaHuman Creator Core Data. La selección del propietario sigue pendiente. [Comparación, licencias, resultados y plan](Art061b.md).

## 0.6.1c · Diseño de protagonista

Se completó la comparación artística G/H en Blender y Unreal. El circuito gráfico aislado del personaje activo superó las 53 comprobaciones tras compilar LifeSimulatorEditor Win64 Development. La aprobación visual y la prueba jugable de las candidatas siguen pendientes. [Evidencias y límites de las pruebas](Art061c.md).

## 0.6.1d · Preparación de MetaHuman

La instalación registrada por Epic Games Launcher es UE 5.8.4, CL 58902052. El descriptor MetaHumanCharacter.uplugin identifica MetaHuman Creator 1.0.0. Están presentes las siete DLL de sus módulos Win64 y los descriptores de sus veinte dependencias directas. Faltan Content/Optional, Optional/TextureSynthesis y Optional/BodyTextures bajo Engine/Plugins/MetaHuman/MetaHumanCharacter. LifeSimulator.uproject no habilita Creator explícitamente. Se pausa la etapa para instalar MetaHuman Creator Core Data desde las opciones de la instalación existente en el Launcher. Después corresponde validar creación, edición y ensamblaje en el estudio aislado. [Guía de Epic](https://dev.epicgames.com/documentation/en-us/metahuman/getting-started-with-metahuman-creator).

## 0.6.1d · Creator instalado

Core Data instalado y verificado. Se creó y reabrió un activo de diagnóstico. Creator expuso 30 restricciones corporales y 79 puntos de edición facial. LifeSimulatorEditor Win64 Development compiló y Tools/Verify.ps1 aprobó el registro nuevo Saved/Art061d/Regression.log con 53 comprobaciones. [Resultados](MetaHuman061d.md).
