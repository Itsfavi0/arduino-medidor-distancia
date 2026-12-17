# Medidor de distancia con Arduino Uno, HC-SR04 y OLED

Medidor de distancia sin contacto con **Arduino Uno**, sensor ultrasónico **HC-SR04** y pantalla **OLED SSD1306** (128×64, I2C). Incluye un **semáforo de tres LEDs**, una **alarma de proximidad** y el registro de la **distancia mínima y máxima**.

Proyecto de laboratorio del curso de Circuitos Eléctricos y Electrónicos.

![Esquema de conexiones](docs/esquema_conexiones.png)

> 📘 **¿Eres del grupo y quieres entender el proyecto?** Empieza por la [documentación](docs/README.md): cómo funciona, componentes, conexiones, código explicado, cálculos y pendientes.

## Qué hace

| Zona | Distancia `d` | LED | Texto en la OLED |
|---|---|---|---|
| Lejos | `d > 30 cm` | Verde fijo | LEJOS |
| Media | `15 < d ≤ 30 cm` | Amarillo fijo | MEDIA |
| Cerca | `7 < d ≤ 15 cm` | Rojo fijo | CERCA |
| Alarma | `d ≤ 7 cm` | Rojo parpadeante | ALERTA! (barra superior parpadea) |
| Sin eco | sin lectura válida | Todos apagados | SIN ECO |

- Promedio de 3 lecturas para estabilizar el valor.
- Límite de espera de 30 ms en `pulseIn()` para no bloquear el programa cuando no hay eco.
- El parpadeo de la alarma usa `millis()`, así que la medición y la pantalla se siguen actualizando.
- Mínimo y máximo registrados solo para `d ≥ 2 cm` (límite inferior del alcance del HC-SR04). Un pulsador opcional en D5 los reinicia.
- Los umbrales son constantes al inicio del sketch (`DIST_LEJOS`, `DIST_CERCA`, `DIST_ALARMA`).

## Materiales

- Arduino Uno R3
- Sensor ultrasónico HC-SR04
- Pantalla OLED I2C de 0.96" (SSD1306, dirección `0x3C`)
- 3 LEDs (verde, amarillo y rojo) y 3 resistencias de 220 Ω
- Pulsador (opcional)
- Protoboard y cables

## Conexiones

| Módulo | Terminal | Arduino Uno |
|---|---|---|
| HC-SR04 | VCC / GND | 5 V / GND |
| HC-SR04 | TRIG / ECHO | D9 / D8 |
| OLED I2C | VCC / GND | 5 V / GND |
| OLED I2C | SDA / SCL | A4 / A5 |
| LED verde | ánodo (por 220 Ω) / cátodo | D2 / GND |
| LED amarillo | ánodo (por 220 Ω) / cátodo | D3 / GND |
| LED rojo | ánodo (por 220 Ω) / cátodo | D4 / GND |
| Pulsador (opcional) | terminales | D5 / GND |

- Cada LED va en serie con una resistencia de 220 Ω; el cátodo (pata corta) va a GND.
- El orden de los pines de la OLED cambia según el fabricante: guíate por los nombres impresos en la placa.
- Los cuatro terminales de la OLED deben hacer contacto firme (idealmente soldados), o la pantalla no encenderá.

La corriente por LED es `I = (5 V − 2 V) / 220 Ω ≈ 13.6 mA`, inferior a los 20 mA recomendados por pin del Arduino Uno. Como solo un LED está encendido a la vez, no se suman.

## Cómo usarlo

1. Instala [Arduino IDE](https://www.arduino.cc/en/software) y, desde el Gestor de bibliotecas, estas librerías:
   - Adafruit SSD1306
   - Adafruit GFX Library
   - Adafruit BusIO
2. Arma el circuito según la tabla de conexiones.
3. Abre `medidor_distancia/medidor_distancia.ino`, selecciona **Arduino Uno** y tu puerto, y carga el programa.
4. Abre el monitor serial a 9600 baudios para ver las lecturas.

Versiones con las que se compiló: Arduino IDE 2.3.11, Arduino AVR Boards 1.8.8, Adafruit SSD1306 2.5.18, Adafruit GFX Library 2.0.1 y Adafruit BusIO 1.17.4.

## Diagnóstico

Si algo no funciona, estos programas ayudan a aislar el problema:

- [`diagnostico/escaner_i2c`](diagnostico/escaner_i2c/escaner_i2c.ino): busca dispositivos I2C y muestra su dirección (la OLED debería aparecer como `0x3C`; algunos módulos usan `0x3D`).
- [`diagnostico/prueba_led`](diagnostico/prueba_led/prueba_led.ino): hace parpadear un LED para comprobar su cableado y su pin (cambia `LED_PIN`).

## Diagrama de flujo

![Diagrama de flujo](docs/diagrama_flujo.png)

## Estado

- El sketch compila para Arduino Uno y ocupa 18 522 bytes (57 %) de la memoria de programa y 654 bytes (31 %) de la memoria dinámica.
- El circuito se probó en protoboard con la pantalla OLED, el semáforo de LEDs y la alarma.
- El registro de mínimo y máximo y el pulsador de reinicio compilan, pero aún no se han verificado en el montaje físico.
- Pendiente: medir con una regla o cinta métrica y calcular el error frente a distancias de referencia.

## Ideas para mejorar

- Zumbador (buzzer) cuya frecuencia suba con la proximidad.
- Display de siete segmentos con registros 74HC595 o un módulo TM1637.
- Sensor de temperatura para compensar la velocidad del sonido.

## Licencia

MIT. Consulta el archivo [LICENSE](LICENSE).
