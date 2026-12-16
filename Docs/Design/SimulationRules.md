# Reglas de simulación

## Reloj y calendario
Reloj discreto, independiente de FPS y tiempo real. Caminar, correr, explorar, viajar entre escenarios, abrir menús o teléfono no consumen tiempo del calendario. Solo actividades definidas lo avanzan. Semana completa con universidad de lunes a viernes, fin de semana con actividades especiales, alquiler domingo. Hora inicial, horarios y duraciones exactas pendientes. Dormir permite seleccionar horas, hora de despertar o mañana siguiente, y despertar en cama. No envejecimiento ni clima/estaciones dinámicas. Eventos con ventanas de día y hora. Mostrar coste de tiempo y energía antes de actividades que los consuman.

## Necesidades
Hambre, sed, sueño, higiene, energía y baño visibles siempre. Hambre como barra sencilla; alimentos con efectos diferentes, sin nutrientes detallados ni caducidad. Sin enfermedades o lesiones. Energía insuficiente bloquea acciones como trabajar, con recuperación por sueño. Fuerza, resistencia, trabajo, ciclismo y estudios pueden mejorar; cuerpo fijo. Emociones solo en eventos, no estadísticas emocionales generales. No perder partida por barras vacías; consecuencias de historia pueden llevar a final. Efectos concretos de hambre, sed, higiene, sueño y baño, y relación sueño/energía pendientes. Resistencia de movimiento existente debe distinguirse de energía diaria; no inventar consumo continuo de energía diaria por exploración.

## Actividades
El jugador inicia voluntariamente las actividades cotidianas. Presentar animación y permitir saltarla. Propuesta técnica: una transacción de acción validada, con coste/recompensa/tiempo aplicado una sola vez incluso al saltar la animación; cancelar antes del compromiso no cobra y recuperar controles. Comprobar condiciones, disponibilidad, tiempo, energía y saldo. Datos configurables en lugar de constantes dispersas. Actividades que atraviesen medianoche o ventanas de eventos deben procesar calendario sin duplicación.

## Economía
USD; nueva partida $20; alquiler $120 cada domingo, servicios incluidos. Saldo único simplificado aunque exista app bancaria. Préstamos de NPC, no sistema bancario complejo. Incumplimiento de alquiler activa eventos narrativos, no game over inmediato; precios pueden cambiar por eventos. Sin compras reales. Costes y recompensas de comida, gimnasio, entregas, universidad y préstamos pendientes. No tratar cifras de ejemplo como balance final. Propuesta de prueba: primera semana con oportunidades legítimas suficientes para pagar alquiler si se toman decisiones adecuadas, pendiente de confirmar dificultad concreta. Paga y vencimiento deben procesarse una sola vez por semana.

## Reparto y plazos
Aceptar/rechazar pedidos por app; rechazo libre, posibles penalizaciones solo por incumplir pedido aceptado. Recogida visual, mochila, entrega en puerta. Distancia, dificultad, horario y energía deben importar. El reloj del calendario no corre al caminar o viajar: resolver con una decisión explícita del propietario si los plazos usan cronómetro de pedido independiente o costes de actividad discretos. No implementar una cuenta atrás oculta por tiempo real sin autorización.

## Ropa sucia y tareas
El propietario indicó que la ropa no debe ensuciarse, pero también desea ropa sucia y lavar. Interpretación provisional: estado doméstico abstracto/lavado opcional, sin manchas visuales o degradación; requiere confirmación antes de implementación definitiva. Sacar basura como tarea; sin limpieza general ni cocina compleja.

## Guardado
Partidas múltiples independientes. Manual general; decisiones importantes se registran automáticamente. Política de retroceso pendiente: propuesta de checkpoint narrativo por partida que no borra otros slots. No sobreescribir archivos manuales sin definir la regla. Versionar datos y validar migración, reinicio y recuperación.
