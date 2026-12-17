# 03 · Componentes

## Lista de materiales

| Material | Cant. | Para qué sirve |
|---|---|---|
| Arduino Uno R3 | 1 | Procesa y controla todo |
| Sensor ultrasónico HC-SR04 | 1 | Mide la distancia sin contacto |
| Pantalla OLED I2C 0.96" (SSD1306) | 1 | Muestra distancia, estado, mín/máx |
| LED verde, amarillo y rojo | 3 (uno por color) | Semáforo de proximidad y alarma |
| Resistencias de 220 Ω | 3 | Limitan la corriente de cada LED |
| Pulsador *(opcional)* | 1 | Reinicia el mínimo y el máximo |
| Protoboard de 170 puntos | 1 | Conectar sin soldar |
| Cables macho-macho y hembra-macho | los necesarios | Unir placa, protoboard y módulos |
| Cable USB | 1 | Alimentar y programar el Arduino |
| Computadora con Arduino IDE | 1 | Programar y ver el monitor serial |

## Qué hace cada pieza

### Arduino Uno R3 — el cerebro
Placa con el microcontrolador **ATmega328P**. Trabaja con lógica de **5 V**: un pin en "alto" entrega 5 V y en "bajo" 0 V. Tiene 14 pines digitales y 6 entradas analógicas. En este proyecto usa:

- D9 y D8 para hablar con el sensor,
- D2, D3 y D4 para encender los LEDs,
- D5 para el pulsador,
- A4 y A5 para el bus I2C de la pantalla.

Se alimenta por el cable USB, que a la vez sirve para cargar el programa.

### HC-SR04 — el "oído"
Contiene un **emisor** y un **receptor** de ultrasonido más un pequeño circuito de control. Ficha (valores del proveedor, **no medidos** en nuestro prototipo):

| Dato | Valor |
|---|---|
| Alimentación | 5 V |
| Consumo nominal | 15 mA |
| Frecuencia | ~40 kHz |
| Alcance | 2 – 400 cm |
| Pines | VCC, TRIG, ECHO, GND |

### Pantalla OLED SSD1306 — la salida de datos
Pantalla de **128 × 64 píxeles**. Cada píxel emite su propia luz (OLED), por eso no necesita luz de fondo. Se conecta por **I2C**, un bus que usa solo dos cables de datos:

- **SDA**: datos
- **SCL**: reloj

Cada dispositivo I2C tiene una **dirección**. La de nuestra pantalla es **`0x3C`** (algunos módulos usan `0x3D`). Si la dirección no coincide con la del programa, la pantalla no responde. Para comprobarla existe el [escáner I2C](06-armado-uso-y-problemas.md#escáner-i2c).

> ⚠️ Comprueba que tu módulo OLED admita alimentación y lógica de **5 V**. Si solo admitiera 3.3 V, no se conecta directo al Arduino: haría falta una interfaz adaptadora.

### LEDs + resistencia de 220 Ω — el semáforo
Un LED es un diodo que **emite luz** cuando la corriente pasa en un solo sentido:

- **Ánodo (+)**: la pata **larga**, hacia el pin del Arduino.
- **Cátodo (–)**: la pata **corta**, hacia GND.

Sin resistencia, el LED recibiría demasiada corriente y se dañaría (a él o al pin). Por eso cada LED lleva **una resistencia de 220 Ω en serie**. Cálculo completo en [07](07-calculos-electricos.md).

### Pulsador *(opcional)*
Se conecta entre **D5 y GND**. Usa la resistencia *pull-up* interna del Arduino (`INPUT_PULLUP`): en reposo el pin lee 1 (alto) y al presionar lee 0 (bajo). No necesita resistencia externa. Al presionarlo se borran el mínimo y el máximo registrados.

### Protoboard
Placa con agujeros conectados por dentro en filas y en rieles laterales. Permite armar el circuito sin soldar. Los rieles se usan para repartir **5 V** y **GND** a todos los módulos (sin unir nunca entre sí el riel de 5 V con el de GND).

## Software y librerías

| Software / librería | Versión | Función |
|---|---|---|
| Arduino IDE | 2.3.11 | Escribir, compilar y cargar el programa |
| Arduino AVR Boards | 1.8.8 | Soporte de la placa Arduino Uno |
| Adafruit SSD1306 | 2.5.18 | Controlador de la pantalla OLED |
| Adafruit GFX Library | 2.0.1 | Dibujar texto y figuras en la pantalla |
| Adafruit BusIO | 1.17.4 | Dependencia de las librerías Adafruit |
| Wire | incluida en el IDE | Comunicación I2C |

Son las versiones con las que se compiló y probó. Otras versiones probablemente funcionen, pero estas están garantizadas.
