# Life Simulator — Documento maestro de diseño
Estado: especificación del propietario, posterior a 0.4. Los requisitos aquí descritos son objetivos, no afirmaciones de implementación. Las propuestas y decisiones pendientes no son autorizaciones para inventar contenido definitivo.

## Identidad y alcance
Simulador de vida narrativa y supervivencia económica, individual y offline para Windows, teclado y ratón, español latinoamericano, distribución gratuita. Referencias: movimiento y libertad de GTA V, estética de personaje de Aion 2, narrativa de decisiones de Detroit: Become Human, actividades y necesidades de Los Sims. No copiar recursos ni diseños identificables. Sin enfoque en combate. Escenarios independientes conectados, exploración libre a pie y bicicleta. Nuevos escenarios solo por petición del propietario.

## Protagonista
Una única mujer adulta de 18 años recién cumplidos, alta, delgada, atlética, estudiante de ingeniería recién llegada del pueblo a una ciudad estadounidense. Vive sola, beca parcial, ya trabaja de repartidora. Nombre elegible, personalidad inicial que evoluciona mediante decisiones. Cuerpo, proporciones y edad fijos; cabello, ropa, maquillaje prediseñado y accesorios personalizables. Sin voz por ahora; expresiones asociadas a eventos, además de parpadeo y animaciones de reposo. Sustituir preferiblemente el modelo MakeHuman 0.4 por una base original de estética estilizada-realista inspirada en Aion 2. Ver ArtDirection.md.

## Bucle de juego
Despertar en la cama tras dormir; decidir libremente qué actividades realizar: comer, higiene, estudiar, trabajar, entrenar, explorar, descansar. Gestionar tiempo discreto, energía y necesidades para mejorar estabilidad económica. Animaciones de actividades saltables: saltar la presentación no elimina costes ni recompensas. Sin paso de tiempo por exploración o viaje entre mapas. Misiones principales, secundarias y opcionales; historia después de mecánicas. Ver SimulationRules.md y StoryDesign.md.

## Controles y cámaras
WASD: movimiento normal; Shift: correr; C: agacharse y caminar lento. Tecla de tumbarse pendiente de asignación; conservar controles compatibles, V para perspectiva (base existente), salto y demás movimientos existentes. Tercera persona por defecto, zoom; primera persona estable con cuerpo visible al mirar hacia abajo. Ambas admiten las mismas acciones, salvo cambios cinematográficos apropiados en interacciones, retornando a la perspectiva previa. Modo fotografía: cámara libre, poses y expresiones. Espejos: reflejo simplificado. Movimiento ágil; sin tropiezos o natación por ahora. Interacciones automáticas; comer y beber mientras se camina. Teléfono detiene el desplazamiento y congela el escenario. Estiramientos de reposo; bailar cerca de radio o mediante radio del teléfono (la selección puede cerrar el teléfono antes de bailar, detalle pendiente). Menú libre: bailar, estirarse, saludar, cruzar brazos, posar, aplaudir, sentarse en suelo, tumbarse, arreglarse cabello, mirar alrededor. Sentarse en objetos y puntos especiales; apoyarse en mostradores y barandillas.

## Vivienda
Departamento independiente antiguo, económico, pequeño, con muebles básicos; distribución exacta pendiente. Utilizar, comprar, vender y reemplazar muebles (no edición libre de posición confirmada). Comer comida preparada comprada; no cocina compleja. Lavar ropa y sacar basura; no sistema general de suciedad. Ropa sucia como estado doméstico simplificado propuesto, sin suciedad visual ni necesidad obligatoria de lavar cada prenda hasta aclaración. Invitados solo durante eventos; sin mascotas ni convivencia permanente. Mudanzas mediante historia. Objetos interactivos reales: cama, mobiliario, armario, higiene, radio, televisión, computadora, almacenamiento. Visitas adicionales según historia.

## Trabajo
Repartidora de empresa ficticia: pedidos mediante teléfono; aceptar o rechazar sin penalización por rechazo; recoger comida físicamente, mochila de reparto, entregar en puerta. Límites de tiempo, propinas, penalizaciones por incumplimiento tras aceptación, bonificaciones; energía, distancia, horario y dificultad de recorrido afectan al trabajo. Bicicleta sin mantenimiento. Modelo de plazos compatible con reloj congelado durante exploración, pendiente de concretar. Profesiones futuras ligadas a vestuario/uniforme y condiciones de acceso; dependienta de ropa como posibilidad futura, no implementar aún.

## Gimnasio
Pago por visita. Recepción, vestuarios, duchas, casilleros, entrenadores, máquinas expendedoras y espejos. Cinta de correr, press de banca, sentadillas, prensa de piernas y estiramientos. Inicio/parada; ejercicio automático o repeticiones manuales, sin configuración de peso/series por ahora. Beneficios en fuerza, resistencia, recuperación y rendimiento; sin cambios corporales. Sin clases grupales por ahora.

## Parque
Caminar, correr, bicicleta, comer, descansar, escuchar música, fotografías. Puntos específicos para sentarse/tumbarse en césped. NPC caminando o sentados, sin animales. No ampliar escenarios sin autorización.

## Universidad
Escenario pequeño; ingeniería sin especialidad fijada. Beca parcial, clases en horario fijo; puede faltar para trabajar, con consecuencias. Estudio en casa y exámenes. Profesores y administrativos interactivos. Suspender, perder beca o abandonar estudios y eventos narrativos como consecuencias. Calendario exacto y coste de matrícula pendientes.

## NPC
NPC principalmente en lugares determinados, con actividades simples cuando corresponda; conversaciones en texto, identidad y formato de diálogo por definir. Recuerdan decisiones importantes, no memoria general. Amistades, rivalidades, relaciones románticas, laborales y universitarias; cambios mediante eventos narrativos. Mensajes y conversaciones presenciales. Acompañamiento solo durante misiones. Sin convivencia. Los detalles narrativos se definen con el propietario.

## Teléfono
Objeto físico e interfaz, de pie, sentada o tumbada en cama; batería ilimitada. Congela escenario, no avanza reloj ni permite moverse. Apps: mensajes, mapas, cámara/galería, banco (mismo saldo simplificado), reparto, compras, radio/música, red social ficticia, misiones y universidad. Notificaciones: pedidos, alquiler, historia y ofertas. Todo offline y ficticio; sin cuentas reales ni llamadas a servicios externos.

## Inventario y vestuario
Inventario convencional sin límites de peso/tamaño/espacios; transporte normalmente abstracto, con excepciones visuales de interacciones y mochila de reparto. Prendas desbloqueadas por compras y misiones; probadores físicos. Diseños preestablecidos. Categorías: ropa cotidiana, deportiva, pijamas, uniformes, vestidos, faldas, pantalones, shorts, camisetas, blusas, chaquetas, sudaderas, formal, trajes de baño, zapatillas, botas, tacones, sandalias, calcetines y accesorios. Físicas básicas, especialmente faldas y vestidos. Temperatura solo mediante eventos; alimentos sin caducidad.

## Interfaz y sonido
Necesidades siempre visibles; estilo visual de interfaz y orientación/minimapa por definir. Pausa con inventario, estadísticas, configuración, guardado y misiones. Jadeos durante ejercicio; sin diferenciación de pasos por superficie/calzado exigida. Sonidos ambientales, música durante eventos narrativos y radio reproducible. Sin voces por ahora.

## Guardado y progresión
Varias partidas independientes, misma situación inicial, dificultad fija; sin modo creativo ni trucos accesibles al jugador. Guardado manual para estado general, guardado automático obligatorio en decisiones narrativas importantes (ver StoryDesign.md para política propuesta pendiente de confirmar). Migrar perfiles anteriores cuando sea posible; no destruirlos. Herramientas internas de pruebas permitidas, no expuestas en compilación pública.

## Condiciones técnicas
UE y arquitectura existentes; versión real del motor debe verificarse localmente. RTX 5050 Laptop reportada por Codex, CPU/RAM/VRAM aún sin datos confirmados. Objetivo 1080p/60 FPS, máximo de almacenamiento disponible para proyecto 200 GB, recursos exclusivamente gratuitos con licencias de redistribución compatibles, cuentas gratuitas autorizables si son necesarias. Sin compras ni modificaciones de seguridad Windows. Revisar requisitos y licencias de herramientas antes de instalar/usar. Desarrollo mixto: cerrar bases críticas y luego construir sistemas funcionales iterativamente.
