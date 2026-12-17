# 05 · El código explicado

El programa principal está en [`medidor_distancia/medidor_distancia.ino`](../medidor_distancia/medidor_distancia.ino). Aquí se explica por partes. No hace falta saber programar para seguir la lógica.

## Estructura de un programa Arduino

Todo sketch tiene dos funciones obligatorias:

- **`setup()`**: se ejecuta **una sola vez** al encender. Aquí se configuran los pines y la pantalla.
- **`loop()`**: se ejecuta **una y otra vez, para siempre**. Aquí está toda la lógica.

## Diagrama de flujo

![Diagrama de flujo](diagrama_flujo.png)

Cada vuelta del `loop()`: **medir → registrar mín/máx → clasificar por umbrales → mostrar → esperar 30 ms → repetir.**

## 1. Constantes configurables

```cpp
const int TRIG_PIN = 9;
const int ECHO_PIN = 8;
const int LED_VERDE = 2;
const int LED_AMARILLO = 3;
const int LED_ROJO = 4;
const int BOTON_RESET = 5;

const float DIST_LEJOS  = 30;   // más de esto: verde
const float DIST_CERCA  = 15;   // hasta esto: rojo fijo
const float DIST_ALARMA = 7;    // hasta esto: alarma (rojo parpadeando)
const unsigned long PARPADEO_MS = 150;
```

Los números "mágicos" están nombrados y juntos al principio. **Para cambiar un pin o un umbral, solo se toca aquí**, no la lógica. Los umbrales originales eran 50, 20 y 10 cm; se bajaron a 30, 15 y 7 cm porque en la mesa de trabajo era difícil alejar tanto el objeto.

## 2. Variables de estado

```cpp
unsigned long ultimoParpadeo = 0;
bool estadoParpadeo = false;
float minDist = 9999;   // 9999 = aún sin lecturas
float maxDist = 0;      // 0    = aún sin lecturas
unsigned long ultimoBoton = 0;
```

Son la "memoria" del programa entre una vuelta del `loop()` y la siguiente. `minDist` empieza en un valor enorme y `maxDist` en 0 para que la primera lectura válida los reemplace.

## 3. `medirDistancia()` — una medición

```cpp
float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);   delayMicroseconds(2);    // calma la línea
  digitalWrite(TRIG_PIN, HIGH);  delayMicroseconds(10);   // pulso de 10 µs
  digitalWrite(TRIG_PIN, LOW);
  long duracion = pulseIn(ECHO_PIN, HIGH, 30000);         // ancho del eco (µs), máx. 30 ms
  if (duracion == 0) return -1;                           // no llegó eco
  return duracion * 0.0343 / 2;                           // µs → cm
}
```

Es la teoría de [02](02-como-funciona.md) convertida en código. Dos detalles importantes:

- El **`30000`** de `pulseIn` es un *timeout*: si no hay eco en 30 ms, se rinde y devuelve 0. Sin él, la función esperaría **un segundo entero** y el programa parecería colgado cuando no hay nada enfrente.
- Devuelve **`-1`** como señal de "no hubo eco". Todo el resto del programa usa `dist < 0` para reconocer ese caso.

## 4. `setup()` — arranque

Configura la dirección de cada pin (`OUTPUT` para TRIG y los LEDs, `INPUT` para ECHO, `INPUT_PULLUP` para el pulsador), abre el puerto serial a 9600 baudios e inicia la pantalla en la dirección `0x3C`. Si la pantalla no responde, escribe un error por el monitor serial y **se queda detenido** (`while (true);`). Por eso, si al encender no pasa nada, lo primero es revisar la OLED.

## 5. `loop()` — paso a paso

### 5.1 Promedio de 3 lecturas
```cpp
for (int i = 0; i < 3; i++) {
  float d = medirDistancia();
  if (d > 0) { suma += d; n++; }
  delay(5);
}
float dist = (n > 0) ? suma / n : -1;
```
Un solo disparo puede dar un valor raro. Se miden **3 veces**, se descartan las que no tuvieron eco y se promedia. Si ninguna fue válida, `dist = -1` (SIN ECO).

### 5.2 Mínimo y máximo
```cpp
if (dist >= 2) {
  if (dist < minDist) minDist = dist;
  if (dist > maxDist) maxDist = dist;
}
```
Solo se registran lecturas de **2 cm o más** (por debajo de eso el sensor no es fiable).

### 5.3 Botón de reinicio
Si el pulsador está presionado (`LOW`) y pasaron más de 300 ms desde la última vez (*antirrebote*), `minDist` y `maxDist` vuelven a sus valores iniciales.

### 5.4 Parpadeo **sin bloquear**
```cpp
if (millis() - ultimoParpadeo >= PARPADEO_MS) {
  ultimoParpadeo = millis();
  estadoParpadeo = !estadoParpadeo;
}
```
En vez de usar `delay()` (que congelaría el programa), se consulta el reloj `millis()`: cada 150 ms se invierte `estadoParpadeo`. Así la distancia y la pantalla **se siguen actualizando** mientras el LED parpadea.

### 5.5 Semáforo
```cpp
bool alarma = (dist > 0 && dist <= DIST_ALARMA);

digitalWrite(LED_VERDE,    dist > DIST_LEJOS);
digitalWrite(LED_AMARILLO, dist > DIST_CERCA && dist <= DIST_LEJOS);
digitalWrite(LED_ROJO,     alarma ? estadoParpadeo
                                  : (dist > 0 && dist <= DIST_CERCA));
```
Cada LED se enciende cuando la condición entre paréntesis es verdadera. Como las condiciones no se solapan, **nunca hay dos LED encendidos a la vez** (esto importa para el cálculo de corriente en [07](07-calculos-electricos.md)). Si no hubo eco (`dist = -1`), todas son falsas y todo queda apagado.

### 5.6 Texto de estado
Una cadena de `if / else if` elige el texto de la barra superior: SIN ECO, ALERTA!, CERCA, MEDIA o LEJOS.

### 5.7 Dibujo de la pantalla
De arriba abajo:

1. **Barra superior** con "Distancia" y el estado. En alarma, al parpadear se dibuja invertida (fondo blanco, letras negras).
2. **Número grande** con un decimal (o `---` si no hay eco) y "cm".
3. **Min / Max** (o `--` si aún no hay datos).
4. **Barra de proximidad** de 0 a 40 cm: cuanto más cerca, más llena.

Al final `display.display()` envía todo a la pantalla de una vez.

### 5.8 Monitor serial y pausa
Imprime `Distancia: … cm  Min: …  Max: …` por USB (9600 baudios) y espera 30 ms antes de la siguiente vuelta.

## Tabla resumen de la lógica

| Condición sobre `dist` | LED verde | LED amarillo | LED rojo | Texto |
|---|---|---|---|---|
| `dist < 0` (sin eco) | apagado | apagado | apagado | SIN ECO |
| `dist > 30` | **encendido** | apagado | apagado | LEJOS |
| `15 < dist ≤ 30` | apagado | **encendido** | apagado | MEDIA |
| `7 < dist ≤ 15` | apagado | apagado | **fijo** | CERCA |
| `0 < dist ≤ 7` | apagado | apagado | **parpadea** | ALERTA! |

## Cómo modificarlo (casos frecuentes)

| Quiero… | Cambio |
|---|---|
| Otros umbrales de distancia | `DIST_LEJOS`, `DIST_CERCA`, `DIST_ALARMA` |
| Parpadeo más rápido/lento | `PARPADEO_MS` |
| Mover un LED a otro pin | la constante del pin **y** el cable |
| Otra dirección de OLED (`0x3D`) | el `0x3C` en `display.begin(...)` |
| Más suavizado en la lectura | subir el `3` del `for` (más lento por ciclo) |

## Tiempos y memoria

- Con eco normal, un ciclo es corto (decenas de ms). **Sin eco**, cada lectura espera hasta 30 ms, así que el ciclo se alarga (3 × 30 ms de espera + pausas: más de 100 ms) y el parpadeo del LED se nota menos fluido.
- El programa ocupa **18 522 bytes (57 %)** de la memoria de programa y **654 bytes (31 %)** de la memoria dinámica del Uno: hay margen para agregar funciones.
