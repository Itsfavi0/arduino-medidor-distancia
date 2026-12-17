# 06 · Armado, uso y solución de problemas

## Antes de empezar

- Materiales completos ([03](03-componentes.md)).
- Arduino IDE instalado: <https://www.arduino.cc/en/software>
- Librerías instaladas desde **Herramientas → Administrar bibliotecas**: *Adafruit SSD1306*, *Adafruit GFX Library*, *Adafruit BusIO*.

## Paso a paso

1. **Reconocer los materiales.** Identifica los terminales de cada módulo; revisa que cables y protoboard estén en buen estado.
2. **Montar sin energía.** USB desconectado. Reserva un riel de la protoboard para **5 V** y otro para **GND**, sin unirlos entre sí.
3. **Sensor.** VCC y GND a la alimentación; TRIG a D9; ECHO a D8.
4. **Pantalla.** VCC y GND; SDA a A4; SCL a A5. Comprueba que los 4 terminales hagan buen contacto y que el módulo sea compatible con 5 V.
5. **LEDs.** Cada uno en serie con su resistencia de 220 Ω: D2 → verde, D3 → amarillo, D4 → rojo. Pata corta a GND.
6. **Pulsador (opcional).** Entre D5 y GND.
7. **Revisar el cableado** contra la [tabla de conexiones](04-circuito-y-conexiones.md#tabla-de-conexiones-la-que-hay-que-seguir-al-armar).
8. **Cargar el programa.** Conecta el USB, abre `medidor_distancia/medidor_distancia.ino`, elige **Herramientas → Placa → Arduino Uno** y el puerto correcto, y pulsa **Subir**.
9. **Verificar.** La OLED debe encender y mostrar la distancia; abre el **Monitor Serie** a **9600 baudios** para ver las lecturas también como texto.

## Cómo usarlo

- Apunta el sensor hacia una superficie **plana y perpendicular**.
- Acerca y aleja el objeto: la distancia cambia y el LED pasa de verde a amarillo a rojo.
- A 7 cm o menos, el rojo parpadea y la barra superior de la pantalla parpadea invertida.
- Si no hay nada al frente (o el objeto no refleja), aparece **SIN ECO** y los LEDs se apagan.
- El pulsador (si lo conectaste) borra el mín/máx.

## Programas de diagnóstico

Si algo falla, **no cargues el programa completo**: prueba cada parte por separado con estos sketches (carpeta `diagnostico/`).

### Escáner I2C
[`diagnostico/escaner_i2c`](../diagnostico/escaner_i2c/escaner_i2c.ino) recorre todas las direcciones I2C e imprime las que respondan. Ábrelo con el monitor serial a 9600 baudios.

- Si imprime `Encontrado en 0x3C`: la pantalla está bien conectada y la dirección coincide con el programa.
- Si imprime `0x3D`: cambia el `0x3C` por `0x3D` en `display.begin(...)` del programa principal.
- Si imprime `No se encontro ningun dispositivo`: problema de cableado o de contacto (SDA/SCL/VCC/GND).

### Prueba de LED
[`diagnostico/prueba_led`](../diagnostico/prueba_led/prueba_led.ino) hace parpadear un LED cada 0.5 s. Cambia `LED_PIN` a 2, 3 o 4 para probar cada rama. Si el LED parpadea, el cableado de esa rama está bien y el problema es de otra parte.

## Solución de problemas

| Síntoma | Causa probable | Qué hacer |
|---|---|---|
| La pantalla no enciende y nada se actualiza | Terminales de la OLED sin soldar o mal contacto; SDA/SCL invertidos; orden de pines distinto | Revisar pines por nombre impreso, asegurar contacto, ejecutar el escáner I2C |
| El Arduino parece "muerto" al encender | El programa se detuvo porque la OLED no respondió (`while (true);`) | Mirar el monitor serial: dirá "Error al iniciar la pantalla OLED" |
| Un LED no enciende | Polaridad invertida, resistencia mal puesta o pin equivocado | Probarlo con `prueba_led`; girar el LED; revisar el pin |
| Siempre dice SIN ECO | TRIG/ECHO cruzados o sueltos; sensor sin 5 V; objeto que no refleja | Revisar D9/D8 y alimentación; probar con una superficie plana y dura |
| Lecturas que saltan | Objeto inclinado o blando; sensor en movimiento; cables flojos | Fijar el sensor, usar superficie plana, asegurar conexiones |
| Lectura incorrecta de forma constante | Variación de temperatura, objeto fuera de rango (<2 cm o >400 cm) | Mantener el objeto entre 2 y 400 cm; comparar con una regla |
| El mínimo/máximo no cambia | Nunca hubo lecturas ≥ 2 cm, o el pulsador está presionado/mal conectado | Revisar D5; recordar que el pulsador los reinicia |
| Error al compilar `Adafruit_SSD1306.h` | Falta instalar la librería | Instalar Adafruit SSD1306, GFX y BusIO |
| Error al subir el programa | Placa o puerto mal elegidos | Herramientas → Placa/Puerto |

## Incidencias reales del montaje

Estos problemas ocurrieron durante el laboratorio (Tabla 7 del informe):

| Incidencia | Causa | Solución |
|---|---|---|
| La pantalla OLED no encendía | Terminales del módulo sin soldar: mal contacto en alimentación y en SDA/SCL | Asegurar contacto firme (soldar la cabecera de pines) y confirmar la dirección `0x3C` con el escáner |
| El LED amarillo no encendía | Error de cableado en la rama del pin D3 | Corregir la conexión y comprobar el pin con el programa de prueba |
| Umbrales demasiado largos para el banco de pruebas | Las zonas de 50, 20 y 10 cm eran difíciles de recorrer en la mesa | Se redujeron a 30, 15 y 7 cm en las constantes del programa |

**Lección del grupo:** verificar cada rama por separado antes de integrar el sistema completo.
