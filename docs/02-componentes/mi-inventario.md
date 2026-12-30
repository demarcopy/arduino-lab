---
tipo: inventario
actualizado: "2026-12-29"
tags:
  - inventario
  - hardware
  - arduino
  - proyectos
---

# Mi Inventario de Hardware (`arduino-lab`)

Mapeo de todos los componentes, módulos y herramientas disponibles para armar experimentos y proyectos. Ver también [[proximas-compras|Próximas compras sugeridas]].

---

## 1. Placa principal, alimentación y cableado

| Componente | Modelo / Detalle | Cantidad | Notas clave |
| :--- | :--- | :---: | :--- |
| [[arduino-uno\|Arduino Uno R3]] | ATmega328P DIP + USB ATmega16U2 | 1 | Drivers nativos de Arduino (no requiere CH340) |
| Cable USB | USB-A a USB-B (azul) | 1 | Programación y alimentación 5 V desde PC (o cargador/powerbank USB) |
| Batería 9 V | Duracell alcalina 6LR61 | 1 | Ideal para alimentar el multímetro `DT9205` (para Arduino rinde más USB/powerbank) |
| [[protoboard\|Protoboard grande]] | MP-830A (830 puntos) | 1 | Rieles `+`/`-` partidos en la fila 30 |
| [[protoboard\|Mini protoboard]] | Azul (170 puntos) | 1 | Sin rieles laterales; ideal para pruebas chicas |
| Cables jumper M–M | Manojo multicolor | ~15–20 | Conexiones entre Arduino y protoboard |
| Cables jumper M–H | Tira plana arcoíris | ~10 | Clave para módulos con pines macho (PIR, IR, buzzer, display) y terminales del potenciómetro |
| Cables jumper H–H | 2 pares (de sondas lluvia/suelo) | 4 | Conectan las sondas a las placas LM393 |

---

## 2. Sensores y entradas

| Componente | Modelo | Interfaz | Pines / Notas |
| :--- | :--- | :--- | :--- |
| [[sensor-pir-hc-sr501\|Sensor de movimiento PIR]] | HC-SR501 | Digital (`HIGH`/`LOW`) | `VCC`, `OUT`, `GND` |
| [[sensor-ir-obstaculos\|Sensor de obstáculos IR]] | MH-B / FC-51 | Digital (activo en `LOW`) | `VCC`, `GND`, `OUT` |
| [[sensor-lluvia-humedad\|Sensor de lluvia]] | Raindrops DSK + módulo LM393 | Analógica (`AO`) + Digital (`DO`) | `VCC`, `GND`, `DO`, `AO` |
| [[sensor-lluvia-humedad\|Sensor de humedad de suelo]] | YL-69 / FC-28 + módulo LM393 | Analógica (`AO`) + Digital (`DO`) | `VCC`, `GND`, `DO`, `AO` |
| [[pulsador\|Pulsadores de panel]] | PBS-110 rojos con tuerca (×3, NA) | Digital (`INPUT_PULLUP`) | 2 terminales planos tipo ojal para soldar (no calzan en protoboard ni en jumpers hembra) |
| Fotoresistencia (LDR) | GL5528 5 mm (pack ×10) | Analógica (divisor de tensión) | 2 terminales (sin polaridad) · Usar en serie con [[resistencia]] fija *(comprado 2026-12-29)* |
| [[potenciometro\|Potenciómetro]] | Eje estriado lineal (×1, confirmar valor con tester) | Analógica (`0–5 V`) | 3 terminales tipo ojal · Conectar con jumpers M–H para no dañar la protoboard *(comprado 2026-12-29)* |

---

## 3. Salidas (Visuales y Sonoras)

| Componente | Modelo | Interfaz | Notas clave |
| :--- | :--- | :--- | :--- |
| [[tira-ws2812b\|Barra de 8 LEDs RGB]] | WS2812B (NeoPixel Stick 8×5050) | 1 pin digital (`DIN`) | Librería `Adafruit_NeoPixel` / `FastLED` · R `330 Ω` en `DIN` · Sin pines header soldados todavía |
| [[display-tm1637\|Display 4 dígitos 7 segmentos]] | Módulo 4 pines (TM1637) con `:` | 2 pines (`CLK`, `DIO`) | Ideal para contadores, cronómetros, porcentajes y relojes |
| [[buzzer\|Módulo Buzzer Activo]] | KY-012 (3 pines: `S`, centro, `-`) | Digital (`HIGH`/`LOW`) | Tiene oscilador interno (pitido fijo) |
| [[led\|LEDs 5 mm transparentes]] | Cápsula *clear* (varios) | Digital / PWM | Usar siempre con [[resistencia]] de `220 Ω` o `330 Ω` |

---

## 4. Componentes pasivos

| Componente | Valores disponibles | Notas |
| :--- | :--- | :--- |
| [[resistencia\|Resistencias 1/4W]] | `10 Ω`, `100 Ω`, `220 Ω`, `330 Ω`, `1 kΩ`, `4.7 kΩ`, `100 kΩ`, `1 MΩ` | Confirmada `4.7 kΩ` con `DT9205` (la tira anotada como `14k` midió `4.6 kΩ` en escala `20k`). La tira anotada como `21k` midió `0.2` en `200k` (~`200–220 Ω`, pendiente re-medir en escala `2k`). |

---

## 5. Herramientas e instrumentos

| Herramienta | Modelo | Cantidad | Notas clave |
| :--- | :--- | :---: | :--- |
| Multímetro digital (Tester) | DT9205 (Fablet & Bertoni) | 1 | Mide V AC/DC, A, Ω, continuidad (pitido), capacitancia y hFE · Usa batería 9 V *(comprado 2026-12-29)* |

---

## 6. Proyectos que podés armar HOY con este inventario

### Nivel 0 — Primeros circuitos (1 componente a la vez)
1. **Blink + Monitor Serie**: `blink-test` para validar carga de código y comunicación con la PC.
2. **Dimmer / Selector de color con perilla**: [[potenciometro]] (`analogRead`) regulando el brillo de un [[led]] por PWM o moviendo/cambiando color en la [[tira-ws2812b|Barra WS2812B]].
3. **Interruptor con memoria (toggle)**: [[pulsador]] (`INPUT_PULLUP`) + [[led]] aplicando *debounce*.
4. **Luz automática crepuscular**: Fotoresistencia **LDR GL5528** en divisor de tensión + [[led]] (o barra WS2812B) que se enciende sola al tapar la luz.

### Nivel 1 — Iniciales (1 sensor + 1 o 2 salidas)
5. **Luz nocturna con movimiento**: [[sensor-pir-hc-sr501|Sensor PIR]] + [[tira-ws2812b|Barra WS2812B]] encendida por tiempo limitado usando `millis()`.
6. **Contador de personas / objetos con reset**: [[sensor-ir-obstaculos|Sensor IR]] detectando pasadas + [[display-tm1637|Display TM1637]] mostrando el conteo + [[pulsador]] para reiniciar a `0000` + pitido de confirmación en el [[buzzer]].
7. **Monitor de maceta inteligente**: [[sensor-lluvia-humedad|Sensor de humedad de suelo]] (`AO`) + [[display-tm1637|Display TM1637]] mostrando el porcentaje (`0–100`) + [[tira-ws2812b|Barra WS2812B]] como barra de nivel + alerta corta con [[buzzer]].

### Nivel 2 — Intermedios (`millis()` y máquinas de estado)
8. **Cronómetro / Temporizador Pomodoro físico**: 3 [[pulsador|pulsadores]] (o [[potenciometro]] para elegir minutos) + [[display-tm1637|Display TM1637]] (`MM:SS`) + barra de progreso en la [[tira-ws2812b|Barra WS2812B]] + aviso final con [[buzzer]].
9. **Juego de reflejos / memoria rápida**: los 3 [[pulsador|pulsadores]] rojos + [[tira-ws2812b|Barra WS2812B]] + [[display-tm1637|Display TM1637]] midiendo tu tiempo de reacción en milisegundos + [[buzzer]] para acierto/error.
10. **Alarma de presencia con armado/desarmado**: [[sensor-pir-hc-sr501|Sensor PIR]] + [[pulsador]] para activar/desactivar + [[buzzer]] + destello rojo/azul en la [[tira-ws2812b|Barra WS2812B]].
11. **Estación de alerta de lluvia y ropa colgada**: [[sensor-lluvia-humedad|Sensor de lluvia]] (`AO` + `DO`) + barra de intensidad con los 8 LEDs WS2812B + alarma sonora con botón de silencio (*mute*).

> [!tip] Próximas expansiones del laboratorio
> Cuando ya hayas exprimido este inventario, revisá la lista priorizada en [[proximas-compras|Próximas compras sugeridas]].
