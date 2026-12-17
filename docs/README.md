# Documentación del proyecto

Guía para que **todo el grupo** entienda el medidor de distancia: qué hace, cómo funciona, cómo se arma y cómo se explica. No hace falta saber electrónica avanzada; los términos técnicos se explican en el [glosario](09-glosario.md).

> El informe formal (Word) está entregado aparte. Esta carpeta es su versión de trabajo: contiene lo mismo, pero organizado para consultarlo rápido y con el código explicado línea por línea.

## Por dónde empezar

| Si quieres… | Lee |
|---|---|
| Entender el proyecto en 2 minutos | [01 · Visión general](01-vision-general.md) |
| Explicar cómo mide la distancia un sensor de ultrasonido | [02 · Cómo funciona](02-como-funciona.md) |
| Saber qué hace cada pieza | [03 · Componentes](03-componentes.md) |
| Armar el circuito o revisar un cable | [04 · Circuito y conexiones](04-circuito-y-conexiones.md) |
| Entender el programa de Arduino | [05 · El código explicado](05-codigo-explicado.md) |
| Cargar el programa y probarlo | [06 · Armado, uso y problemas](06-armado-uso-y-problemas.md) |
| Defender los cálculos de Circuitos Eléctricos | [07 · Cálculos eléctricos](07-calculos-electricos.md) |
| Saber qué falta para cerrar el trabajo | [08 · Pruebas y pendientes](08-pruebas-y-pendientes.md) |
| Aclarar una palabra | [09 · Glosario](09-glosario.md) |

## El proyecto en una frase

Un **sensor de ultrasonido** (HC-SR04) mide qué tan lejos está un objeto, un **Arduino Uno** hace la cuenta, una **pantalla OLED** muestra los centímetros y **tres LEDs** funcionan como semáforo: verde = lejos, amarillo = media distancia, rojo = cerca, y rojo parpadeando = alarma.

## Figuras

| Figura | Archivo |
|---|---|
| Principio de funcionamiento (bloques y ecos) | [`principio_funcionamiento.png`](principio_funcionamiento.png) |
| Esquema de conexiones | [`esquema_conexiones.png`](esquema_conexiones.png) |
| Diagrama de flujo del programa | [`diagrama_flujo.png`](diagrama_flujo.png) |

## Mapa: informe ↔ documentación

Para ubicar rápido una sección del informe de laboratorio:

| Informe | Aquí |
|---|---|
| 1–3 Resumen, introducción, objetivos | [01](01-vision-general.md) |
| 4.1–4.2 Arduino, HC-SR04, cálculo de distancia | [02](02-como-funciona.md), [03](03-componentes.md) |
| 4.3–4.4 OLED, I2C, alimentación, LED | [03](03-componentes.md), [07](07-calculos-electricos.md) |
| 5 Materiales | [03](03-componentes.md), [06](06-armado-uso-y-problemas.md) |
| 6 Diseño del circuito | [04](04-circuito-y-conexiones.md) |
| 7 Procedimiento experimental | [06](06-armado-uso-y-problemas.md), [08](08-pruebas-y-pendientes.md) |
| 8 Programación | [05](05-codigo-explicado.md) |
| 9 Resultados y tratamiento de datos | [08](08-pruebas-y-pendientes.md) |
| 10 Análisis, incidencias | [06](06-armado-uso-y-problemas.md), [08](08-pruebas-y-pendientes.md) |
| 13 Anexo B (programas de diagnóstico) | [06](06-armado-uso-y-problemas.md) |

## Estructura del repositorio

```
arduino-medidor-distancia/
├── medidor_distancia/
│   └── medidor_distancia.ino     ← programa principal (el que se carga al Arduino)
├── diagnostico/
│   ├── escaner_i2c/              ← busca la dirección de la pantalla OLED
│   └── prueba_led/               ← hace parpadear un LED para probar su cableado
├── docs/                         ← esta documentación y sus figuras
├── README.md                     ← resumen rápido del repositorio
└── LICENSE                       ← licencia MIT
```
