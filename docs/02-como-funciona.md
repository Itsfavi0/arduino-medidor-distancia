# 02 · Cómo funciona la medición

## La idea: medir el tiempo de un eco

Es el mismo principio del murciélago o del sonar de un submarino:

1. El sensor lanza un "chirrido" de **ultrasonido** (unos 40 kHz, demasiado agudo para el oído humano).
2. El sonido viaja, **rebota** en el objeto y vuelve al sensor.
3. Cuanto más lejos está el objeto, **más tarda** el eco en volver.

Si medimos ese tiempo y conocemos la velocidad del sonido, sabemos la distancia.

## Cómo se habla el Arduino con el sensor

El HC-SR04 tiene dos terminales de señal:

| Terminal | Quién manda | Qué significa |
|---|---|---|
| **TRIG** (*trigger*, disparador) | Arduino → sensor | "Mide ahora": se le envía un pulso de **10 µs** |
| **ECHO** (eco) | Sensor → Arduino | Se pone en nivel alto **durante el tiempo que tardó el eco** en volver |

Secuencia de una medición:

```
Arduino:  TRIG ──┐▔▔▔▔▔┌────────────────────────────  (pulso de 10 µs)
                 └─────┘
Sensor:   (emite 8 ráfagas de 40 kHz y espera el rebote)
Sensor:   ECHO ───────────┌▔▔▔▔▔▔▔▔▔▔▔▔▔┐───────────
                          └─ ancho = t ──┘             ← el Arduino mide este ancho
```

El **ancho del pulso ECHO** (`t`, en microsegundos) es el tiempo de ida y vuelta. En el programa lo mide la función `pulseIn()`.

## La fórmula

El sonido recorre el camino **de ida y vuelta**, así que la distancia real al objeto es la **mitad** de lo recorrido:

```
2·d = v · t   →   d = (v · t) / 2
```

Con la velocidad del sonido a 20 °C, **v ≈ 343 m/s = 0.0343 cm/µs**:

```
d (cm) = 0.0343 · t (µs) / 2
```

En el código esto es la línea `return duracion * 0.0343 / 2;`.

### Ejemplo resuelto

El pulso ECHO dura **1750 µs**:

```
d = 0.0343 × 1750 / 2 = 30.01 cm
```

### Truco para estimar de cabeza

Cada **58 µs** de pulso equivalen a **1 cm** (porque 2 / 0.0343 ≈ 58.3). Un pulso de 580 µs son unos 10 cm.

### Tiempo de vuelo para las distancias de prueba

| Distancia (cm) | Tiempo de vuelo (µs) | Zona que debería verse |
|---|---|---|
| 5 | 291.55 | Alarma (rojo parpadeante) |
| 10 | 583.09 | Cerca (rojo fijo) |
| 20 | 1166.18 | Media (amarillo) |
| 30 | 1749.27 | Límite media/lejos (ver nota) |
| 50 | 2915.45 | Lejos (verde) |
| 100 | 5830.90 | Lejos (verde) |

> Calculado con `t = 2d / 0.0343`. **No son lecturas experimentales.** A 30 cm la lectura cae justo en el límite entre amarillo y verde, así que pequeñas variaciones pueden cambiar el LED.

## Limitaciones que conviene conocer

- **La velocidad del sonido depende de la temperatura.** El 343 m/s es válido a 20 °C; con más calor el sonido es más rápido y la medición se desvía un poco. (Mejora futura: sensor de temperatura para compensar.)
- **Alcance del HC-SR04: 2 a 400 cm.** Por debajo de 2 cm no es fiable, por eso el programa ignora esas lecturas para el mínimo y el máximo.
- **No todos los objetos devuelven bien el eco.** Superficies blandas (tela, espuma), muy inclinadas o muy pequeñas reflejan poco sonido y pueden dar "SIN ECO" o lecturas erráticas. Para probar, usa una superficie **plana y perpendicular** al sensor.
- **Límite de espera de 30 ms.** Si el eco no llega en 30 000 µs, el programa lo da por perdido. Eso equivale a `30 000 × 0.0343 / 2 = 514.5 cm`, mayor que el alcance del sensor, así que no se pierden lecturas válidas.
- **Resolución teórica:** 1 µs de diferencia en el pulso ≈ 0.017 cm, mucho menor que el error real que introducen el sensor y el entorno.
