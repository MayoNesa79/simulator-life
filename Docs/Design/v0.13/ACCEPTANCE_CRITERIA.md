# Criterios de aceptación propuestos

Aplicar solo al alcance de cada tarea; distinguir probado automáticamente, comprobado visualmente y pendiente de revisión del propietario. No afirmar que un sistema funciona solo por compilar.

| Sistema | Criterio verificable |
|---|---|
| Protagonista | Comparación visual consistente antes/después (cara, pelo, materiales, silueta); rig y prendas previas funcionan; sin defectos nuevos evidentes de malla, clipping o sombras; recursos autorizados; aprobación estética del propietario |
| Movimiento | Caminar/trotar/saltar/agacharse y acciones aprobadas sin pérdida de control; resistencia consume y recupera; V alterna cámaras, cuerpo visible abajo en primera persona; E interactúa y bindings se conservan tras reiniciar |
| Animaciones y físicas | Transiciones suaves, sin deformación extrema, prendas y cabello estables en poses y movimiento; calidad ajustable; cancelación/avance no duplica efectos |
| Mapas/interacciones | Transiciones conservan dinero, inventario, reloj y estadísticas; llegada válida; puertas E; interacción no se repite indebidamente; objetos respetan requisitos |
| Simulación | Nueva partida 07:00, $50; stats 0–100; efectos de hambre/energía; calendario y día/noche coherentes; pausa teléfono detiene simulación; fotografía no |
| Guardado | Cinco ranuras independientes; sueño/siesta permite elegir slot; recarga coherente; salir sin dormir no escribe progreso; fallos de escritura no destruyen guardado válido; regresión con partidas existentes |
| Vestuario | Inventario ilimitado sin pérdida; preview reversible; equipar solo en lugares aprobados; capas/colisiones correctas; higiene por prenda y lavado seleccionado; variantes persistentes |
| UI | Español; blanco/rosa; esquinas y barras numéricas; teléfono centrado y desenfoque; foco/entrada restaurados al cerrar; escala y ajustes persisten |
| Economía | Sin doble cobro/pago, alquiler semanal y advertencia por impago, comida por cestas, pedidos con entrega única; banco solo saldo; sin préstamos |
| Trabajo/estudios | Pago al finalizar turno una sola vez; ausencia sin pago; varios empleos; exámenes y resultados afectan rendimiento; actividades jugables verificadas |
| NPC | Afinidad por NPC 0–100; memoria de decisiones; horarios y reacciones; sin visitas a casa; reputación global; sin dependencia online |
| Fotografía | Mundo activo, poses/expresiones, filtros y controles aprobados; HUD ocultable; imagen accesible en galería tras reanudar partida según guardado |
| Audio/gráficos | Efectos y audio aprobados; volumen persistente; iluminación natural; espejos; rendimiento medido sin promesas no verificadas |
| Seeing You | Solo tras aprobación: instalación ficticia, desbloqueos por datos y decisiones clave; tres finales terminan en créditos; no implementar contenido narrativo sin aprobación |

General: compilar en versión instalada, ejecutar pruebas existentes y nuevas relevantes, reportar errores previos vs regresiones, pruebas no ejecutadas con razón, archivos modificados, rama/hash y estado de push. Comparar con línea base; no exigir que los 14 errores previos se arreglen en un cambio ajeno sin autorización.
