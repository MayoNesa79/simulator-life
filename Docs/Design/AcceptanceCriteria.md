# Criterios de aceptación y decisiones pendientes

## Comunes a todas las versiones
Trabajar sobre proyecto actual; verificar motor instalado, revisar docs y Git, preservar cambios locales y builds anteriores. No modificar políticas de seguridad, instalar certificados ni realizar compras. Solo recursos gratuitos con licencia compatible con distribución pública del juego, documentar fuente, versión, atribución y restricciones; no redistribuir archivos fuente de terceros si licencia no lo permite. Evitar dependencias online en ejecución. Controlar tamaño de almacenamiento (200 GB disponibles) y licencias de herramientas. Compilar, ejecutar build empaquetada, probar manualmente o automatizar según corresponda, guardar evidencia visual real, registrar pruebas pasadas/fallidas/no realizadas con motivo. Medir 1080p y configuración real, FPS y tiempos de fotograma, memoria, metodología; identificar limitaciones de cap/VSync. No afirmar rendimiento futuro a partir del mapa de pruebas. Etiquetar versión solo tras validar, conservar informe y ruta local verificable. Editor abierto si es posible sin alterar seguridad.

## 0.5
- Comparación visual consistente 0.4 frente a nueva alternativa: rostro, perfil, cuerpo completo, pelo, prendas, ambas cámaras.
- Nueva base integrada con skeleton/rig funcional, materiales, cabello y al menos un conjunto cotidiano y deportivo, manteniendo cuerpo fijo. No perder prendas previas sin migración/adaptación o limitación expresa; conservar original recuperable.
- Movimiento y posturas existentes probados; no nuevas regresiones graves de cámara, colisiones, guardado, vestuario. Retargeting completo puede requerir 0.6; declarar lo que queda pendiente.
- Objetivo 1080p/60 FPS en mapa técnico con hardware real; no prometer rendimiento de mapas finales.
- Si no hay alternativa claramente superior, licenciada y viable, presentar comparación y bloqueo; no etiquetar sustitución exitosa inexistente. Revisión visual del propietario antes de fijar diseño final.

## Sistemas posteriores
Interacciones: acercamiento, alineación, contacto, cancelación y restauración de cámara/control; saltar animación no duplica efectos. Reloj: no avanza por movimiento, menús, viaje; avance discreto comprobable, cruces de medianoche y domingo. Necesidades: seis indicadores y bloqueo de actividades por energía; sin muerte por barras. Economía: $20 inicial, alquiler $120 domingo una sola vez; saldo único, impago narrativo. Guardado: slots independientes, restauración sin duplicación, política de decisiones confirmada. Teléfono: escena congelada, animación de uso, cerrar restaura estado anterior. Reparto: pedido aceptado/rechazado, recogida, mochila, entrega, pago y plazo verificables. Historia: tres rutas finales autorizadas, flags persistentes, sin cronómetro de elección, consecuencias ocultas.

## Pendientes (no decidir unilateralmente)
- Diseño visual exacto: altura, rostro, color de piel/ojos/cabello, maquillaje y prendas iniciales. Usar propuestas originales revisables.
- CPU, RAM, VRAM y espacio libre real: detectar localmente.
- Hora/día inicial y horarios exactos; costes y valores iniciales de necesidades; reglas de sueño y energía; duración de acciones, precios, salario, matrícula y balance semanal.
- Modelo de plazos de reparto con reloj discreto; posibilidad de consumo de resistencia física sin avance del calendario.
- Ropa sucia: estado abstracto o no, y consecuencias del lavado.
- Guardado manual frente a checkpoint narrativo y posibilidad de cargar decisiones anteriores.
- Interfaz, orientación/minimapa, asignaciones de teclas nuevas, formato de diálogos e identidad de NPC, ciudad y distribución concreta del departamento.
- Forma de bailar desde teléfono congelado; animación de sacar/guardar teléfono, retorno de cámara.
- Detalles de historia, eventos, finales, otros escenarios y profesiones.

Las decisiones pendientes no bloquean 0.5 salvo diseño definitivo o recursos inaccesibles; usar alternativas reversibles o esperar confirmación únicamente si el bloqueo es imprescindible. Las reglas de diseño tienen prioridad sobre ejemplos numéricos de conversaciones previas.
