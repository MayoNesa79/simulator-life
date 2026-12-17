# Simulator Life — GDD v0.13

Estado: planificación inicial consolidada a partir de las fases 1–13. No equivale a la versión del código (0.5 según informe de Codex). Requisitos confirmados salvo los marcados como pendientes o propuestas. Las decisiones del propietario prevalecen sobre propuestas de implementación.

## 1. Concepto
- Simulador de vida narrativo 3D, individual offline para PC, en español, proyecto personal. Referencias: GTA V (cámaras), Aion 2 (fluidez, estética corporal idealizada de personaje adulto y fotografía), Detroit Become Human (decisiones y desenlaces). No copiar recursos de estas obras.
- Inmersión y empatía con la protagonista; tono cotidiano relajado con momentos difíciles. Duración libre; tres finales por decisiones clave; créditos al terminar. Historia detallada, misiones y finales pospuestos por el propietario.
- Kront City es la gran ciudad; Quiet Valley es el origen de la protagonista. Mapas independientes, cargas tradicionales.

## 2. Protagonista
- Mujer adulta de 18 años, nombre pendiente; estudiante de una carrera vinculada a programación/desarrollo de software (denominación provisional).
- Padres pagaron universidad y viaje y agotaron sus recursos; ella trabaja para mantenerse y les dice que no necesita dinero. Presencia familiar escasa, especialmente al comienzo.
- Modelo predeterminado, cuerpo fijo con proporciones idealizadas y realismo estilizado, prioridad visual máxima; rostro no editable. Cabello y maquillaje personalizables. La condición física no modifica su cuerpo.
- Personalidad evoluciona con decisiones. Diálogos por texto, sonidos y expresiones contextuales de la protagonista, sin voz completa. Diario automático en teléfono según acontecimientos.

## 3. Movimiento, cámaras e interacción
- Caminar, trotar (no correr/esprintar), saltar, agacharse, sentarse, acostarse, subir escaleras/obstáculos y bailar. Movimiento fluido y preciso. Colisiones: detenerse.
- Teclado y ratón, reasignación completa; V cambia perspectiva (primera persona con cuerpo visible al mirar abajo y tercera con varias distancias); E interactúa por proximidad. Otros bindings pendientes de verificar con código actual; WASD/ratón como propuesta convencional.
- Modo fotografía independiente: cámara libre, mundo sigue activo, HUD ocultable, zoom, FOV, rotación, altura, inclinación, enfoque/desenfoque, exposición, filtros, poses y expresiones seleccionables. Fotos solo en galería interna.
- Animaciones: respiración, parpadeo, idle natural, estiramiento, bostezos, alegría/tristeza, espejo, teléfono, muebles. Transiciones suaves; emoción mediante cara, postura, animación y sonido. Acciones largas cancelables/acelerables según actividad.
- Físicas: cabello, tela, accesorios, movimiento natural de manos/dedos, animación corporal secundaria (pecho, caderas y glúteos), colisiones cabello/ropa/cuerpo y ajustes por prenda.

## 4. Mundo y vivienda
- Departamento inicial antiguo y deteriorado; posibilidad de mudarse a mejores departamentos. Espacios: dormitorio, baño, lavandería, armario/vestidor, comedor y zona de estudio. No se definió cocina independiente.
- Objetos interactivos: cama, ducha, inodoro, espejo, armario, computadora, escritorio, sofá, refrigerador, lavadora, teléfono, puertas. Acciones y duración según objeto. Puertas E con animación de puerta. Espejo refleja y permite cambiar pelo/maquillaje. Computadoras funcionales.
- Diez mapas: departamento, universidad, supermercado, tienda de ropa, gimnasio, parque, hospital, cine, discoteca, calles del vecindario. Transiciones mediante puntos de salida; conectividad exacta pendiente.
- Pocos NPC ambientales y personajes importantes. Luces nocturnas urbanas, ciclo dinámico de día y noche, suciedad acumulable por tiempo y actividades; limpiar por zonas. Otros lugares requeridos por trabajos aún sin definir.

## 5. Simulación y persistencia
- Nueva partida 07:00; calendario por días de semana. Día inicial de semana y duración real del día pendientes.
- Estadísticas 0–100: hambre, energía, higiene, necesidad de ir al baño, estrés, estado de ánimo, reputación, rendimiento académico, condición física, confianza. Atributos narrativos: corrupción, infamia y valor; confianza compartida con la lista anterior. Resistencia al trotar: barra independiente, recupera caminando o en reposo.
- Necesidades cambian según actividades; hambre crítica reduce energía y ánimo; agotamiento reduce velocidad. Umbrales y valores iniciales pendientes. Sueño hasta recuperar energía; siestas permitidas. Cualquier sueño permite elegir una de cinco ranuras y guardar. Salir sin dormir pierde progreso desde el último guardado. No autosave fuera del sueño.
- Teléfono pausa el juego; modo fotografía no. Estadísticas permanentes en HUD normal, iconos pequeños con barras y números, distribuidos por esquinas. No se ha aprobado ocultar atributos narrativos antes de la instalación.

## 6. Vestuario e inventario
- Inventario ilimitado; equipar desde armario y probadores; compra física u online; vista previa 3D; sin conjuntos guardados. Todas las prendas se adaptan al cuerpo fijo; variantes de color predeterminadas. Sin desgaste, solo suciedad por tiempo/actividades; prendas sucias equipables que afectan higiene. Lavadora con selección individual. Cambio con animaciones contextuales.
- Ropa influye en estadísticas, NPC y acceso a lugares. Categorías (24): camisetas, tops, chaquetas, jeans, faldas, ropa deportiva, pijamas, uniformes, zapatos, tacones, sombreros, blusas, sudaderas, pantalones, shorts, vestidos, ropa interior, trajes de baño, calcetines y medias, zapatillas, collares, botas, gafas, pulseras. Sistema extensible a otras prendas.
- Espejo: peinado, color y longitud mediante modelos predeterminados; maquillaje predeterminado: labial, esmalte de uñas y delineador.

## 7. Interfaz y teléfono
- Moderna minimalista, blanco y rosa pastel. Menú principal: departamento con protagonista realizando actividades. Diálogos: cuadro tradicional.
- Teléfono en pantalla completa (vertical centrado con fondo desenfocado), SO ficticio inspirado en Android; fondo personalizable, sin batería; notificación mediante icono y contador.
- Apps: mensajes/chats (respuestas con consecuencias), llamadas, contactos, cámara (fotografías, selfis, poses, filtros), galería, banco (saldo únicamente), red social ficticia (publicar, comentarios, seguidores), diario, empleo, compras online (entrega posterior en casa), estadísticas, ajustes. Seeing You es la decimotercera si cámara y galería se cuentan separadas; no disponible desde el inicio.
- Ajustes: ventana/pantalla completa, límite FPS, volumen música/ambiente/general, sensibilidad ratón, calidad gráfica/sombras/texturas/físicas, DLSS y escalado, FOV, reasignación, escala UI, efectos de cámara. Resolución seleccionable no confirmada explícitamente.

## 8. Seeing You (contenido pospuesto)
- Tras varios días, durante una tarea universitaria ficticia de seguridad informática, cansada del trabajo instala por error una app fuera del entorno aislado. No puede borrarla. Notificaciones: «¿Necesitas dinero? ¿Qué estarías dispuesta a hacer por dinero?» No implementar malware real.
- Organización secreta detrás; propósito desconocido; app oscura minimalista, secreto de protagonista, opciones bloqueadas y desbloqueo progresivo, misiones de complejidad y recompensa creciente. Dinero y otras recompensas pendientes. No rechaza la obligación general pero elige dificultad; motivo y reglas de obligación pendientes. Consecuencias posibles: corrupción, infamia, confianza y valor. Finales por decisiones específicas, no automáticamente por puntuación. Contenido, recompensas, organización y finales no desarrollar aún.

## 9. Economía, trabajo y universidad
- Dólares, $50 iniciales, alquiler semanal y comida como únicos gastos obligatorios. Advertencias del propietario por impago, sin préstamos. Montos, salarios y horarios pendientes.
- Empleo mediante teléfono; varios simultáneos; actividades físicas jugables; pago al finalizar turno; horarios según empleo; faltar implica no cobrar. Habilidades mejoran con estudio y trabajo.
- Empleos: cajera de supermercado, repartidora, empleada de discoteca, modelo publicitaria, recepcionista, empleada de limpieza. Actividades concretas y lugares no definidos para todos.
- Universidad: clases con avance de tiempo, minijuegos y NPC; estudio por computadora, libros y tareas; exámenes con minijuegos; malas notas reducen rendimiento. Cestas predeterminadas de alimentos, consumir directamente del refrigerador.

## 10. NPC
- Amistad, trabajo, rivalidad (no romance confirmado); afinidad por NPC 0–100; conocer por E, eventos, teléfono/red social. Diálogos predeterminados, opciones y requisitos según atributos; recuerdan decisiones importantes. Cambian ubicación por hora. Reacción a ropa e higiene, iniciativa de diálogo solo importantes. Mensajes solo narrativos; no visitas al departamento; salidas en eventos predeterminados.
- Modelos sencillos, animación básica, personajes relevantes diseñados y ambientales generados; IA simple predeterminada, reputación global. Comentarios sociales según personalidad y afinidad. Roles: propietario, jefes, clientes, entrenador, dependientes, profesores, personal médico; padres en introducción.

## 11. Audio, gráficos y entrega
- Música de estilos distintos solo en ciertos escenarios. Pisadas con sonido general. Sonidos: ducha, puertas, notificaciones, supermercado, discoteca, ropa y accesorios. Protagonista con sonidos contextuales; NPC texto sin voz.
- Iluminación natural suave; día/noche. Reflejos prioritariamente en espejos; reflejos dinámicos también seleccionados entre efectos, alcance exacto pendiente. Efectos: profundidad de campo, motion blur, volumetría, oclusión ambiental, sombras suaves y detalladas del personaje, bloom, exposición automática, filtros fotográficos, reflejos dinámicos.
- UE5; presupuesto cero, recursos gratuitos con licencia, propios o generados mediante herramientas disponibles sin coste. Sin mods ni panel/consola de desarrollador para usuario. Objetivo 60 FPS, preferencia por máxima calidad visual ante conflicto; medir y consultar si no se alcanzan ambos. Solo proyecto Unreal como entrega (no ejecutable obligatorio). Equipo de referencia Ryzen 7 260, RTX 5050 8 GB, 32 GB DDR5, SSD 1 TB, 1920x1200.
