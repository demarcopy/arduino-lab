---
tipo: inventario
actualizado: "2026-12-28"
tags:
  - inventario
  - hardware
  - arduino
  - proyectos
---

# Mi Inventario de Hardware (`arduino-lab`)

Mapeo de todos los componentes y módulos disponibles para armar experimentos y proyectos.

---

## 1. Placa principal, alimentación y cableado

| Componente | Modelo / Detalle | Cantidad | Notas clave |
| :--- | :--- | :---: | :--- |
| [[arduino-uno\|Arduino Uno R3]] | ATmega328P DIP + USB ATmega16U2 | 1 | Drivers nativos de Arduino (no requiere CH340) |
| Cable USB | USB-A a USB-B (azul) | 1 | Programación y alimentación 5 V desde PC |
| Batería 9 V | Duracell alcalina 6LR61 | 1 | Útil para pruebas portátiles *(requiere clip 9 V a jack DC)* |
| [[protoboard\|Protoboard grande]] | MP-830A (830 puntos) | 1 | Rieles `+`/`-` partidos en la fila 30 |
| [[protoboard\|Mini protoboard]] | Azul (170 puntos) | 1 | Sin rieles laterales; ideal para pruebas chicas |
| Cables jumper M–M | Manojo multicolor | ~15–20 | Conexiones entre Arduino y protoboard |
| Cables jumper M–H | Tira plana arcoíris | ~10 | Clave para módulos con pines macho (PIR, IR, buzzer, display) |
| Cables jumper H–H | 2 pares (de sondas lluvia/suelo) | 4 | Conectan las sondas a las placas LM393 |

---

## 2. Sensores (Entradas)

| Componente | Modelo | Interfaz | Pines |
| :--- | :--- | :--- | :--- |
| [[sensor-pir-hc-sr501\|Sensor de movimiento PIR]] | HC-SR501 | Digital (`HIGH`/`LOW`) | `VCC`, `OUT`, `GND` |
| [[sensor-ir-obstaculos\|Sensor de obstáculos IR]] | MH-B / FC-51 | Digital (activo en `LOW`) | `VCC`, `GND`, `OUT` |
| [[sensor-lluvia-humedad\|Sensor de lluvia]] | Raindrops DSK + módulo LM393 | Analógica (`AO`) + Digital (`DO`) | `VCC`, `GND`, `DO`, `AO` |
| [[sensor-lluvia-humedad\|Sensor de humedad de suelo]] | YL-69 / FC-28 + módulo LM393 | Analógica (`AO`) + Digital (`DO`) | `VCC`, `GND`, `DO`, `AO` |
| [[pulsador\|Pulsadores de panel]] | PBS-110 rojos con tuerca (2 pines NA) | Digital (`INPUT_PULLUP`) | 2 terminales (sin polaridad) |

---

## 3. Salidas (Visuales y Sonoras)

| Componente | Modelo | Interfaz | Notas clave |
| :--- | :--- | :--- | :--- |
| [[tira-ws2812b\|Barra de 8 LEDs RGB]] | WS2812B (NeoPixel Stick 8×5050) | 1 pin digital (`DIN`) | Librería `Adafruit_NeoPixel` / `FastLED` · R `330 Ω` en `DIN` |
| [[display-tm1637\|Display 4 dígitos 7 segmentos]] | Módulo 4 pines (TM1637) con `:` | 2 pines (`CLK`, `DIO`) | Ideal para contadores, cronómetros, porcentajes y relojes |
| [[buzzer\|Módulo Buzzer Activo]] | KY-012 (3 pines: `S`, centro, `-`) | Digital (`HIGH`/`LOW`) | Tiene oscilador interno (pitido fijo) |
| [[led\|LEDs 5 mm transparentes]] | Cápsula *clear* (varios) | Digital / PWM | Usar siempre con [[resistencia]] de `220 Ω` o `330 Ω` |

---

## 4. Componentes pasivos

| Componente | Valores disponibles | Notas |
| :--- | :--- | :--- |
| [[resistencia\|Resistencias 1/4W]] | `10 Ω`, `100 Ω`, `220 Ω`, `330 Ω`, `1 kΩ`, `100 kΩ`, `1 MΩ` | Pendiente confirmar con multímetro/bandas las dos tiras leídas como `21k` y `14k` (probablemente `2k`/`5.1k` y `10k`/`4.7k`). |

---

## 5. Proyectos que podés armar HOY con este inventario

### Nivel 1 — Iniciales (para entrar en calor)
1. **Monitor de maceta inteligente**: [[sensor-lluvia-humedad|Sensor de humedad de suelo]] (`AO`) + [[display-tm1637|Display TM1637]] mostrando el porcentaje de humedad (`0–100`) + [[tira-ws2812b|Barra WS2812B]] como barra de nivel (rojo = seco, verde = óptimo, azul = saturado) + alerta corta con [[buzzer]].
2. **Alarma de presencia con armado/desarmado**: [[sensor-pir-hc-sr501|Sensor PIR]] + [[pulsador]] para activar/desactivar + [[buzzer]] + destello rojo/azul en la [[tira-ws2812b|Barra WS2812B]].
3. **Contador de personas / objetos con reset**: [[sensor-ir-obstaculos|Sensor IR]] detectando pasadas + [[display-tm1637|Display TM1637]] mostrando el conteo + [[pulsador]] para reiniciar a `0000` + pitido de confirmación en el [[buzzer]].

### Nivel 2 — Intermedios (usando `millis()` y máquinas de estado)
4. **Estación de alerta de lluvia y ropa colgada**: [[sensor-lluvia-humedad|Sensor de lluvia]] (`AO` para intensidad + `DO` para disparo) + barra de intensidad con los 8 LEDs WS2812B + alarma sonora con botón de silencio (*mute*).
5. **Juego de reflejos / memoria rápida**: los 3 [[pulsador|pulsadores]] rojos + [[tira-ws2812b|Barra WS2812B]] + [[display-tm1637|Display TM1637]] midiendo tu tiempo de reacción en milisegundos + [[buzzer]] para acierto/error.
6. **Cronómetro / Temporizador Pomodoro físico**: 3 [[pulsador|pulsadores]] (Iniciar/Pausa, Reset, Modo) + [[display-tm1637|Display TM1637]] aprovechando los dos puntos (`MM:SS`) + barra de progreso en la [[tira-ws2812b|Barra WS2812B]] + aviso final con [[buzzer]].

> [!tip] Qué te convendría sumar más adelante (no urgente)
> Si en algún momento comprás extras baratos para expandir este kit: un **potenciómetro B10K**, un **sensor DHT22/BME280** (temperatura/humedad ambiente), un **servomotor SG90** y un **clip de batería 9 V con conector barrel DC** para alimentar el Uno sin la PC.
