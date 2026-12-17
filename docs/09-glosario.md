# 09 · Glosario

| Término | Significado sencillo |
|---|---|
| **Arduino** | Placa con un microcontrolador que se programa para leer sensores y controlar luces, pantallas, motores, etc. |
| **Sketch** | Un programa de Arduino (archivo `.ino`). |
| **Microcontrolador** | Un computador diminuto en un chip (aquí, el ATmega328P). |
| **Pin digital** | Terminal del Arduino que solo entiende dos estados: alto (5 V) o bajo (0 V). |
| **Ultrasonido** | Sonido de frecuencia tan alta (aquí ~40 kHz) que el oído humano no lo percibe. |
| **HC-SR04** | Módulo con emisor y receptor de ultrasonido para medir distancias. |
| **TRIG** | Terminal del sensor por donde el Arduino ordena "mide". |
| **ECHO** | Terminal del sensor cuyo pulso dura lo mismo que el eco tardó en volver. |
| **Tiempo de vuelo** | Lo que tarda el sonido en ir al objeto y volver. |
| **Eco / SIN ECO** | Rebote del sonido; "sin eco" es que no volvió señal válida. |
| **µs (microsegundo)** | Una millonésima de segundo. |
| **`pulseIn()`** | Función de Arduino que mide cuánto dura un pulso en un pin. |
| **Timeout** | Tiempo máximo de espera, para no quedarse esperando para siempre. |
| **OLED** | Pantalla donde cada píxel produce su propia luz. |
| **SSD1306** | Chip controlador de la pantalla OLED que usamos (128×64 píxeles). |
| **I2C** | Bus de comunicación de dos cables: **SDA** (datos) y **SCL** (reloj). |
| **Dirección I2C** | "Número de casa" del dispositivo en el bus (nuestra OLED: `0x3C`). |
| **LED** | Diodo que emite luz; tiene polaridad (ánodo +, cátodo –). |
| **Ánodo / cátodo** | Terminal positivo (pata larga) / terminal negativo (pata corta) del LED. |
| **Tensión (V)** | "Empuje" eléctrico entre dos puntos. Se mide en voltios. |
| **Corriente (I)** | Cantidad de carga que circula por segundo. Se mide en amperios (mA = milésima). |
| **Resistencia (R)** | Oposición al paso de corriente. Se mide en ohmios (Ω). |
| **Potencia (P)** | Energía por segundo que se consume: `P = V · I`. En vatios (mW = milésima). |
| **Ley de Ohm** | `V = I · R`. |
| **Kirchhoff (LVK)** | En una malla cerrada, las tensiones suman cero. Ej.: `V_pin = V_R + V_f`. |
| **Kirchhoff (LCK)** | En un nodo, la corriente que entra es igual a la que sale; la total es la suma de las ramas. |
| **V_f (tensión directa)** | Tensión que cae en un LED cuando conduce (~2 V). |
| **En serie / en paralelo** | Serie: uno tras otro, misma corriente. Paralelo: ramas separadas, misma tensión. |
| **GND (tierra)** | Punto de referencia de 0 V al que se conectan todos los módulos. |
| **VCC** | Terminal de alimentación positiva (aquí 5 V). |
| **Protoboard** | Placa con agujeros para armar circuitos sin soldar. |
| **Riel** | Línea de agujeros conectados a lo largo de la protoboard, para repartir 5 V o GND. |
| **Pull-up (`INPUT_PULLUP`)** | Resistencia interna que mantiene un pin en alto hasta que algo lo lleva a GND. |
| **Antirrebote** | Ignorar los falsos contactos que produce un pulsador al presionarse. |
| **`millis()`** | Reloj del Arduino (ms desde que arrancó); permite temporizar sin detener el programa. |
| **`delay()`** | Pausa que **detiene** el programa durante ese tiempo. |
| **Monitor serial** | Ventana del IDE que muestra los mensajes que el Arduino manda por USB. |
| **Baudio (9600)** | Velocidad de la comunicación serial. Debe coincidir en Arduino y monitor. |
| **Umbral** | Valor límite que separa dos zonas (30, 15 y 7 cm). |
| **Error porcentual** | Qué tan lejos está lo medido de lo real, en %: `error absoluto / referencia × 100`. |
