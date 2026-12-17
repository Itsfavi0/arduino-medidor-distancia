# 07 · Cálculos eléctricos

Esta es la parte del proyecto que conecta directamente con el curso. Todos los valores son **teóricos** (de hojas de datos y fórmulas); **no se midieron con multímetro**.

## 1. Alimentación en paralelo

El sensor y la pantalla se alimentan a **5 V** desde el Arduino y comparten GND. Al estar conectados en **paralelo**, cada rama ve la misma tensión:

```
V = V_HC-SR04 = V_OLED = 5 V
```

Por la **ley de corrientes de Kirchhoff (LCK)**, la corriente que entrega la fuente es la suma de la que consume cada rama:

```
I_total = I_HC-SR04 + I_OLED + I_LED
```

Como solo hay un LED encendido a la vez, `I_LED` es la de un solo LED.

> El consumo total **no se puede calcular** sin conocer la corriente de la pantalla y del propio Arduino (no están en nuestros datos). Medirla con multímetro sería un buen complemento.

### Potencia del sensor

Con la corriente nominal del proveedor (15 mA):

```
P = V · I = 5 V × 0.015 A = 0.075 W = 75 mW
```

## 2. Resistencia limitadora del LED

Un LED, una vez que conduce, mantiene una tensión casi constante entre sus terminales (tensión directa, **Vf**). Para LEDs comunes rojo, amarillo y verde es del orden de **2 V** (el valor exacto está en la hoja de datos de cada LED).

Si se conectara directo al pin de 5 V, los 3 V sobrantes los absorbería el propio LED, con una corriente enorme que lo destruiría. La resistencia en serie "se queda" con esa diferencia.

Por la **ley de tensiones de Kirchhoff (LVK)** en la malla pin → resistencia → LED → tierra:

```
V_pin = V_R + V_f      →      V_R = 5 V − 2 V = 3 V
```

Por la **ley de Ohm**:

```
I = (V_pin − V_f) / R = (5 V − 2 V) / 220 Ω = 13.6 mA
```

### ¿Por qué 220 Ω?

Si se pide una corriente objetivo de unos 14–15 mA, `R = 3 V / 0.0136 A ≈ 220 Ω`, un valor comercial estándar. Da un LED con brillo claro sin superar los límites.

### Verificación de límites

| Magnitud | Cálculo | Resultado | Límite | ¿Cumple? |
|---|---|---|---|---|
| Corriente por pin | `(5 − 2) / 220` | **13.6 mA** | 20 mA recomendado por pin del Arduino Uno | ✅ |
| Potencia en la resistencia | `I²·R = (0.0136)² × 220` | **40.9 mW** | 250 mW (resistencia de ¼ W) | ✅ |
| Potencia en el LED | `V_f · I = 2 × 0.0136` | **27.3 mW** | — | — |

Como solo un LED está encendido a la vez, el aporte máximo de esta rama a la corriente total es de unos **13.6 mA**.

### Limitaciones del cálculo

- Se desprecia la caída de tensión interna del pin del Arduino (el pin entrega algo menos de 5 V).
- Se ignora la tolerancia de la resistencia (las de carbón suelen ser ±5 %).
- `V_f ≈ 2 V` es un valor típico, no el exacto de nuestros LEDs.

## 3. Pulsador con pull-up interno

El pulsador va entre D5 y GND, y el pin se configura con `INPUT_PULLUP`: el Arduino conecta internamente una resistencia entre el pin y 5 V.

| Estado del pulsador | Nivel que lee D5 |
|---|---|
| Sin presionar | Alto (1), por la resistencia interna a 5 V |
| Presionado | Bajo (0), el pin queda unido a GND |

Por eso **no se necesita una resistencia externa**.

## 4. Señales digitales presentes

| Señal | Tipo | Niveles | Qué transporta |
|---|---|---|---|
| TRIG | Pulso | 0 V / 5 V | La orden de medir (10 µs) |
| ECHO | Pulso | 0 V / 5 V | El tiempo de vuelo en el ancho del pulso |
| SDA / SCL | Bus I2C | 0 V / 5 V | Datos y reloj hacia la pantalla |
| D2 / D3 / D4 | Salida | 0 V / 5 V | Encender/apagar cada LED |

## Pendiente opcional para reforzar el informe

- Medir con multímetro la tensión en cada LED y la caída en la resistencia, y comparar con `V_f ≈ 2 V` y `V_R ≈ 3 V`.
- Medir la corriente total del circuito (multímetro en serie con la alimentación) para completar `I_total`.
