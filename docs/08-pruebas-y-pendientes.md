# 08 · Pruebas y pendientes

## Estado actual

| Elemento | Estado | Observación |
|---|---|---|
| Circuito en protoboard | ✅ Armado | Pruebas de banco |
| Lectura de distancia en OLED | ✅ Funciona | Observación cualitativa |
| Semáforo de LEDs y alarma | ✅ Funciona | Cambia según los umbrales; el rojo parpadea cerca |
| Compilación del programa | ✅ | 18 522 bytes (57 %) de programa, 654 bytes (31 %) de memoria dinámica |
| Mínimo / máximo y pulsador de reinicio | ⚠️ Compila, **no verificado** en el montaje físico | Probarlo y anotar el resultado |
| Mediciones contra distancia de referencia | ❌ **Pendiente** | Tabla 5 del informe vacía |
| Cálculo de error experimental | ❌ **Pendiente** | Depende de la Tabla 5 |
| Fotografías del montaje (Anexo A) | ❌ **Pendiente** | Espacios reservados en el informe |

> Importante para la entrega: **el informe no debe afirmar exactitud ni repetibilidad** mientras no existan datos medidos. Hoy solo puede decir que el prototipo funciona de forma cualitativa.

## Cómo hacer las mediciones (para completar la Tabla 5)

### Qué necesitamos
Regla larga o cinta métrica, una superficie plana (libro, caja, pared lisa), el circuito armado y una hoja para anotar. Conviene tener el monitor serial abierto para leer el valor con más decimales.

### Procedimiento
1. Fija el sensor para que no se mueva (con cinta o apoyado) y apunta a la superficie plana, **perpendicular** al sensor.
2. Mide con la cinta la **distancia de referencia** desde la cara frontal del sensor hasta el objeto.
3. Anota **3 lecturas** (M1, M2, M3) de la pantalla o del monitor serial.
4. Anota también qué **LED** está encendido y qué **estado** muestra la OLED.
5. Repite para **5, 10, 20, 30, 50 y 100 cm**.
6. Si una lectura sale fuera de rango o "SIN ECO", **regístrala aparte**; no la mezcles en el promedio.
7. Anota condiciones: temperatura aproximada, tipo de superficie.

### Fórmulas del error

```
Promedio          = (M1 + M2 + M3) / 3
Error absoluto    = |Promedio − Referencia|
Error porcentual  = (Error absoluto / Referencia) × 100
```

Ejemplo ilustrativo (no es dato real): referencia 30 cm, promedio 30.2 cm → error absoluto 0.2 cm → error porcentual **0.67 %**.

### Plantilla para anotar

| Referencia (cm) | M1 (cm) | M2 (cm) | M3 (cm) | Prom. (cm) | Error (%) | LED observado | Estado OLED |
|---|---|---|---|---|---|---|---|
| 5 |  |  |  |  |  |  |  |
| 10 |  |  |  |  |  |  |  |
| 20 |  |  |  |  |  |  |  |
| 30 |  |  |  |  |  |  |  |
| 50 |  |  |  |  |  |  |  |
| 100 |  |  |  |  |  |  |  |

### Lo que *deberíamos* ver (comportamiento esperado)

| Referencia (cm) | Zona esperada | LED esperado |
|---|---|---|
| 5 | Alarma | Rojo parpadeante |
| 10 | Cerca | Rojo fijo |
| 20 | Media | Amarillo |
| 30 | Límite media/lejos | Amarillo; verde si la lectura pasa de 30 cm |
| 50 | Lejos | Verde |
| 100 | Lejos | Verde |

Si a 30 cm el LED "salta" entre amarillo y verde, **es normal**: está justo en el umbral.

## Pruebas extra recomendadas

- **Sin objeto delante** → debe mostrar SIN ECO y apagar los LEDs.
- **Acercarse a menos de 2 cm** → comprobar que el mínimo no registra esa lectura.
- **Pulsador** → presionar y confirmar que Min/Max vuelven a `--`.
- **Superficie blanda o inclinada** → ver cómo cambia la lectura (para la discusión del informe).

## Evidencia fotográfica pendiente (Anexo A)

| Figura | Qué debe mostrar |
|---|---|
| A1 | Materiales y montaje inicial |
| A2 | Circuito ensamblado: Arduino, HC-SR04, OLED y LEDs conectados |
| A3 | Prueba de distancia: lectura de la OLED junto a la distancia de referencia |
| A4 | Semáforo: LEDs verde, amarillo y rojo encendidos en sus zonas |

## Reparto sugerido de lo que falta

| Tarea | Entregable |
|---|---|
| Mediciones con cinta métrica | Tabla 5 completa con promedios y errores |
| Verificar mín/máx y pulsador | Nota de "funciona / no funciona" en el informe |
| Fotos A1–A4 | Imágenes insertadas en el Anexo A |
| (Opcional) Medir con multímetro | Valores reales de tensión y corriente de las ramas |
| Revisión final del informe | Quitar textos "pendiente" y ajustar conclusiones con los datos |

## Mejoras futuras propuestas

- **Zumbador (buzzer)** cuya frecuencia suba al acercarse el objeto.
- **Display de siete segmentos** con registros 74HC595 o un módulo TM1637.
- **Sensor de temperatura** para compensar la velocidad del sonido y reducir el error.
