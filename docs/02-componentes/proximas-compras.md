---
tipo: compras
actualizado: "2026-12-29"
tags:
  - compras
  - inventario
  - hardware
  - arduino
---

# Próximas Compras Sugeridas (`arduino-lab`)

Lista priorizada de componentes y herramientas para expandir [[mi-inventario|mi inventario]] a medida que avance con el roadmap. La idea es comprar **solo cuando un proyecto o concepto nuevo lo pida**, sin acumular piezas sin usar.

---

## Fase 0 — Para destrabar el Desk Buddy ahora (Fablet & Bertoni)

- [ ] **Botones compatibles con protoboard / jumpers** *(los `PBS-110` del inventario son de panel con ojal para soldar)*
  - **Opción 1 (disponible online):** ×2 o ×3 **[Módulo Sensor Touch Capacitivo TTP223](https://fabletybertoni.com/product/arduino-modulo-sensor-touch-capacitivo-ttp223/)** (~USD 0,66 c/u). Trae 3 pines macho estándar (`VCC`, `I/O`, `GND`), funciona tocando con el dedo y se conecta directo con jumpers M–H sin soldar.
  - **Opción 2 (preguntar en mostrador):** *tact switch* / pulsadores táctiles de 4 patas (`6×6 mm`) para protoboard (no figuran publicados en la web de Fablet & Bertoni).
- [ ] **[Cable Jumper Macho/Hembra 40 pcs 20 cm](https://fabletybertoni.com/product/cable-jumper-macho-hembra-40-pcs-20cm/)**
  - Con los ~10 actuales ya usás 6 entre `TM1637` (4) y `Buzzer` (2); sumar un paquete de 40 te deja conectar botones touch, `Sensor IR` y `Potenciómetro` a la vez.
- [ ] **[Tira de 40 pines macho 2.54 mm](https://fabletybertoni.com/product/arduino-tira-de-40-pines-macho-2-54mm/)** *(si decidís soldar la barra `WS2812B`)*
  - Permite soldar 3 pines en `DIN / 5V / GND` de la barra RGB.
- [ ] *(Opcional, cuando quieras soldar)* **[Soldador tipo lápiz 60 W](https://fabletybertoni.com/product/soldador-tipo-lapiz-60w/)** + alambre de estaño 60/40 con resina.

---

## Fase 1 — Actuadores y protocolos (siguiente salto de aprendizaje)

Desbloquean **movimiento físico**, **pantallas gráficas** y el protocolo **I2C** (que hoy no está en el inventario).

- [ ] **Micro servomotor de `180°` (`SG90` o `MG90S`)**
  - **Qué te enseña:** control mecánico por ángulo (PWM de servo, librería `Servo.h`).
  - **Proyectos que habilita:** barrera automática (con tu [[sensor-ir-obstaculos|sensor IR]]), aguja indicadora analógica, cerradura o compuerta.
  - **Ojo al comprar:** que sea de **`180°`** (posicionamiento por ángulo) y **no de `360°`** (rotación continua tipo rueda).
  - *Referencia Fablet & Bertoni (sin stock al 2026-12-29):* [MG90S 180°](https://fabletybertoni.com/product/servo-motor-mg90s-180-grados/) (~USD 8,00).

- [ ] **Pantalla OLED `0.96"` I2C `128×64` (`SSD1306`)**
  - **Qué te enseña:** protocolo **I2C** (solo 2 pines de datos: `SDA`/`SCL`), librerías gráficas, texto y menús.
  - **Proyectos que habilita:** estación meteorológica, dashboard de sensores, mini juegos, menús navegables con [[potenciometro]] y [[pulsador]].
  - *Referencia Fablet & Bertoni:* [OLED 0.96" 128×64 I2C](https://fabletybertoni.com/product/pantalla-oled-0-96-pulgadas-128-64-modul/) (USD 8,18).

- [ ] **Sensor de temperatura y humedad ambiente (`DHT22` o `BME280`)**
  - **Qué te enseña:** lectura de sensores digitales calibrados (1-Wire propietario en `DHT22`, o bus **I2C** en `BME280`, que además mide presión atmosférica).
  - **Recomendación:** `DHT22` es mucho más preciso que `DHT11`; si conseguís `BME280`, aún mejor para practicar I2C junto con la pantalla OLED.
  - *Referencia Fablet & Bertoni:* [Módulo DHT22](https://fabletybertoni.com/product/arduino-modulo-temperatura-humedad-dht22/) (USD 7,00).

---

## Fase 2 — Extras baratos para más variedad

- [ ] **Buzzer pasivo (o módulo `KY-006`)**
  - **Qué te enseña:** generación de frecuencias y melodías con `tone()` / `noTone()`.
  - **Por qué sumarlo:** el [[buzzer|KY-012]] del inventario es *activo* (solo emite un pitido fijo).
  - *Nota:* en Fablet & Bertoni no tenían pasivo al 2026-12-29 (solo activos DC).

- [ ] **Sensor ultrasónico de distancia (`HC-SR04`)**
  - **Qué te enseña:** medición de tiempo de pulso (`pulseIn`) y cálculo físico de distancia en centímetros (`2 cm` a `400 cm`), a diferencia del [[sensor-ir-obstaculos|sensor IR]] que solo dice sí/no.
  - **Proyectos que habilita:** sensor de estacionamiento con la [[tira-ws2812b|barra WS2812B]] y [[buzzer]], regla digital con el [[display-tm1637|display TM1637]].

- [ ] **Resistencias de `10 kΩ`** *(solo si al medir las tiras sin confirmar con el tester `DT9205` ves que no tenés)*
  - Muy útiles para divisores de tensión con la fotoresistencia **LDR GL5528** y resistencias *pull-up* / *pull-down* externas.

- [ ] **Cables jumper adicionales (surtido M–M y M–H) + perilla para potenciómetro**
  - Cuando armes proyectos con 3 o 4 módulos simultáneos, los ~10 jumpers M–H pueden quedar justos.

---

## Fase 3 — Electrónica de potencia, motores y proyectos autónomos

Para cuando ya domines sensores y lógica en C/C++:

- [ ] **Transistores (`2N2222` o MOSFET lógico `IRLZ44N`) + diodos (`1N4007`) + capacitores electrolíticos (`100 µF` / `1000 µF`)**
  - **Qué te enseña:** controlar cargas que consumen más corriente que la que aguanta un pin del Arduino (`> 20–40 mA`), protección contra picos inductivos (*flyback*) y filtrado de alimentación (útil también para la barra `WS2812B`).
- [ ] **Módulo Relé `5 V` (1 o 2 canales con optoacoplador)** *(para controlar bombas de riego chicas de `5 V`/`12 V` o lámparas con seguridad).*
- [ ] **Driver de motores (`L298N` o `DRV8833`) + motor DC / mini bomba de agua `5 V`** *(ideal para convertir el monitor de maceta en riego automático).*
- [ ] **Kit básico de soldadura** (cautín `30–40 W`, estaño `60/40` con resina, pelacables y placa perforada) cuando quieras pasar un prototipo de [[protoboard]] a algo definitivo.
- [ ] **Alimentación portátil sin PC:** usar un **powerbank / cargador USB `5 V`** con tu cable azul es mucho mejor que la batería de `9 V`. *(Si alguna vez comprás plug DC para el jack del Arduino Uno, asegurate de que sea **`2.1 mm` centro positivo**, no `2.5 mm`).*

---

## Historial de compras realizadas

| Fecha | Tienda | Artículos | Total aprox. | Notas |
| :--- | :--- | :--- | :---: | :--- |
| 2026-12-29 | Fablet & Bertoni | Tester digital `DT9205` (×1), Fotoresistor LDR `5528` 5 mm (×10), Potenciómetro eje estriado lineal (×1) | USD 20,89 | Agregados a [[mi-inventario]]. Confirmar valor exacto del potenciómetro y de las 2 tiras de resistencias pendientes usando el `DT9205`. |
