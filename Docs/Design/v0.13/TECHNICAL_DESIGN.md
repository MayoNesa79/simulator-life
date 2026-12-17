# Diseño técnico — propuesta para validar con auditoría

No sustituye la arquitectura actual. Antes de cambios, inspeccionar clases, Blueprints, mapas, dependencias, versión exacta de UE y recursos. No migrar de motor sin autorización. El informe del propietario indica v0.5, UE 5.8, 53/53 pruebas funcionales y 14 errores previos de automatización; no comprobados independientemente.

| Sistema | Enfoque candidato | Restricciones |
|---|---|---|
| Personaje | Conservar Character y esqueleto existentes si viables; evaluar Skeletal Mesh, materiales, texturas, morph targets y rig | Cuerpo fijo, modelo adulto, preservar ropa/animaciones |
| Entrada/cámaras | Enhanced Input, cámara primera persona con cuerpo, tercera persona con Spring Arm y distancias | Reasignación persistente; V/E; evitar clipping y conflictos con UI |
| Animación | Animation Blueprint, blends, montages, notifies, IK/Control Rig si compatible | Transiciones suaves, acciones cancelables según política |
| Físicas | Chaos Cloth, Groom o huesos secundarios, AnimDynamics/Physics Assets según modelo | Colisiones y ajustes por prenda, perfiles de calidad; evitar inestabilidad |
| Interacción | Interfaz/componente reutilizable, detección por proximidad y acciones contextuales | E, bloquear duplicados y restaurar control tras acción |
| Simulación | Estado persistente modular con reloj, necesidades, resistencia, economía y eventos | Límites 0–100, reglas de pausa, cambios por actividad, parámetros editables |
| Persistencia | SaveGame versionado, cinco slots, identidad estable, validación y recuperación de fallos | Solo sueño/siesta; sin autosave fuera de sueño; no perder partidas existentes |
| Mapas | Niveles independientes y puntos de salida/entrada identificados | Estado compartido y restauración coherente, pantallas de carga |
| Vestuario | Catálogo basado en datos, ID estable, capas/slots, compatibilidad, variantes y suciedad por instancia | Cuerpo fijo, sin tallas ni desgaste, preview no modifica inventario |
| HUD/teléfono | UMG, estilos compartidos, eventos de estado, gestor de foco/pausa | Español, blanco/rosa, Seeing You oscuro, teléfono modal centrado |
| Economía | Transacciones validadas, precios enteros en centavos, catálogo y pedidos | Saldo inicial $50, sin duplicar pagos ni entregas |
| Empleo/universidad | Definiciones de turnos y tareas reutilizables, historial de finalización | Pago una vez por turno, asistencia/nota y recompensas coherentes |
| NPC | Datos persistentes por ID, horarios y spawn local, diálogo por datos | IA sencilla offline, sin servicios externos |
| Fotografía | Cámara independiente, captura y catálogo local asociado a partida | Mundo activo, imágenes no exportadas por UI, HUD opcional |
| Seeing You | Interfaz y estructura basada en datos solo cuando se apruebe | No crear misiones/finales ni malware real; decisiones clave independientes de estadísticas |

## Rendimiento
Equipo de referencia indicado en GDD; objetivo 16,67 ms por fotograma a 1920×1200. Medir CPU/GPU, RAM/VRAM, animación, físicas y escenas representativas. No confundir medición PIE con standalone. Priorizar calidad visual de protagonista; proponer ajustes antes de degradarla. No imponer Lumen, Nanite, Groom o DLSS si incompatibles: verificar versión/plugins/licencia y alternativas. No se exige empaquetado para entregas. Sin panel de depuración accesible al jugador; se permiten pruebas internas no invasivas.

## Flujo Git
Leer AGENTS.md, confirmar rama y commit, revisar estado local, respetar cambios ajenos, preservar versiones y LFS, no force push, no publicar recursos sin licencia. Compilar/probar cuando sea posible, documentar resultado real y limitaciones, commit y push con acceso autorizado. Mantener GDD separado de estado real. No actualizar main ni modificar políticas de ramas por iniciativa propia.
