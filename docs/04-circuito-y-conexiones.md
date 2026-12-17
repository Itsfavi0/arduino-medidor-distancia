# 04 · Circuito y conexiones

## Esquema

![Esquema de conexiones](esquema_conexiones.png)

> Código de colores del esquema: rojo = 5 V, negro = GND, verde = TRIG, naranja = ECHO, azul = SDA, morado = SCL.

## Tabla de conexiones (la que hay que seguir al armar)

| Módulo | Terminal del módulo | Pin del Arduino Uno |
|---|---|---|
| HC-SR04 | VCC | 5 V |
| HC-SR04 | GND | GND |
| HC-SR04 | TRIG | **D9** |
| HC-SR04 | ECHO | **D8** |
| OLED I2C | VCC | 5 V |
| OLED I2C | GND | GND |
| OLED I2C | SDA | **A4** |
| OLED I2C | SCL | **A5** |
| LED verde | ánodo (+) → resistencia 220 Ω | **D2** |
| LED amarillo | ánodo (+) → resistencia 220 Ω | **D3** |
| LED rojo | ánodo (+) → resistencia 220 Ω | **D4** |
| LEDs | cátodo (–), pata corta | GND |
| Pulsador (opcional) | un terminal / el otro | **D5** / GND |

La alimentación del Arduino viene del cable USB.

## Reglas que evitan la mayoría de los problemas

1. **Tierra común.** Todos los GND (Arduino, sensor, pantalla, LEDs, pulsador) deben estar unidos. Sin esto las señales no tienen referencia y nada funciona bien.
2. **5 V y GND nunca se tocan.** Usa tramos distintos de los rieles de la protoboard. Unirlos es un cortocircuito.
3. **Orden de pines de la OLED.** Cambia según el fabricante (a veces `GND-VCC-SCL-SDA`, a veces `VCC-GND-SCL-SDA`). **Guíate por los nombres impresos en la placa**, no por el orden del esquema.
4. **Los 4 terminales de la OLED deben hacer contacto firme.** Si vienen sin soldar, la pantalla no enciende o parpadea. (Fue la incidencia más importante del montaje, ver [06](06-armado-uso-y-problemas.md#incidencias-reales-del-montaje).)
5. **Polaridad de los LED.** Pata larga (ánodo) hacia el pin del Arduino por la resistencia; pata corta (cátodo) a GND. Al revés no encienden.
6. **Una resistencia por LED.** Nunca un LED directo al pin.
7. **Arma sin energía.** Desconecta el USB mientras cableas y revisa todo antes de conectarlo.

## Cambio respecto al diseño inicial

En la propuesta original, **ECHO iba a D10**. En el montaje final se usó **D8** y el programa se ajustó (`ECHO_PIN = 8`). Si alguien ve D10 en documentos antiguos, es esa versión descartada.

## Los pines y su función, de un vistazo

| Pin | Tipo | Dirección | Función |
|---|---|---|---|
| D9 | Digital | Salida | TRIG: manda el pulso de disparo |
| D8 | Digital | Entrada | ECHO: recibe el pulso del eco |
| D2 | Digital | Salida | LED verde |
| D3 | Digital | Salida | LED amarillo |
| D4 | Digital | Salida | LED rojo |
| D5 | Digital | Entrada (pull-up) | Pulsador de reinicio |
| A4 | I2C | Bidireccional | SDA (datos de la OLED) |
| A5 | I2C | Salida | SCL (reloj de la OLED) |

Estos pines se definen como constantes al inicio del programa; si se cambia un cable, hay que cambiar también la constante.
