# 01 · Visión general

## ¿Qué construimos?

Un **medidor de distancia sin contacto**. Apuntas el sensor hacia un objeto (una pared, una mano, una caja) y el circuito te dice a cuántos centímetros está, sin tocarlo.

Además de mostrar el número, el circuito **avisa de la cercanía con luces**, para que no haga falta mirar la pantalla:

| El objeto está… | Luz | Pantalla dice |
|---|---|---|
| Lejos (más de 30 cm) | 🟢 Verde fijo | LEJOS |
| A media distancia (15–30 cm) | 🟡 Amarillo fijo | MEDIA |
| Cerca (7–15 cm) | 🔴 Rojo fijo | CERCA |
| Muy cerca (7 cm o menos) | 🔴 Rojo **parpadeando** | ALERTA! |
| No se detecta nada | Todo apagado | SIN ECO |

La pantalla también muestra la distancia **mínima** y **máxima** registradas desde que se encendió, y una **barra** que se llena a medida que el objeto se acerca.

## ¿Cómo se ve el sistema por dentro?

Tres bloques que se pasan información:

![Diagrama funcional](principio_funcionamiento.png)

1. **HC-SR04** (el sensor): emite un sonido que no oímos y escucha el eco.
2. **Arduino Uno** (el cerebro): le ordena al sensor que mida, calcula la distancia con el tiempo del eco y decide qué luz encender.
3. **Pantalla OLED + 3 LEDs** (la salida): muestran el resultado.

## ¿Por qué es un proyecto de *Circuitos Eléctricos y Electrónicos*?

Porque aplica lo que se ve en el curso con un ejemplo real:

- **Tensión, corriente y potencia**: todos los módulos se alimentan a 5 V y se calcula cuánta corriente y potencia consume cada rama (ver [07](07-calculos-electricos.md)).
- **Ley de Ohm y leyes de Kirchhoff**: se calcula la resistencia que protege a cada LED.
- **Señales digitales**: el sensor y el Arduino se hablan con pulsos de 0 V / 5 V; la pantalla se comunica por el bus I2C.

## Objetivos del trabajo

**General.** Diseñar, implementar y verificar un circuito que mida distancias con un HC-SR04 controlado por un Arduino Uno, las muestre en una OLED de 0.96" y señalice la proximidad con un semáforo de LEDs y una alarma visual.

**Específicos.**
1. Identificar la función y las características eléctricas de cada componente.
2. Establecer las conexiones de alimentación, señales digitales y comunicación I2C.
3. Calcular la resistencia limitadora de los LEDs y verificar que la corriente no supere el límite de un pin del Arduino.
4. Programar el Arduino para calcular y mostrar la distancia, clasificarla en zonas y registrar el mínimo y el máximo.
5. Comparar las lecturas con distancias de referencia y estimar el error experimental. *(Pendiente, ver [08](08-pruebas-y-pendientes.md).)*

## Qué se hizo y qué falta (resumen honesto)

| Estado | Elemento |
|---|---|
| ✅ Hecho | Circuito armado en protoboard, pantalla, semáforo y alarma funcionando en pruebas de banco |
| ✅ Hecho | Programa compilado (18 522 bytes, 57 % de la memoria de programa) |
| ⚠️ Sin verificar en físico | Registro de mínimo/máximo y pulsador de reinicio (compilan, no se probaron en el montaje) |
| ❌ Pendiente | Mediciones contra regla/cinta métrica y cálculo del error (Tabla 5 del informe) |
| ❌ Pendiente | Fotografías del montaje real para el Anexo A del informe |

Detalle en [08 · Pruebas y pendientes](08-pruebas-y-pendientes.md).
