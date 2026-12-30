---
tipo: moc
tags:
  - inicio
  - arduino
  - electronica
  - embebidos
---

# Arduino Lab — Mapa de Contenido (MOC)

Bienvenido a tu base de conocimiento de **electrónica y sistemas embebidos**. Este espacio está organizado para conectar teoría, hojas de datos resumidas de componentes y bitácoras de experimentos reales.

---

## 1. Conceptos teóricos (`01-conceptos/`)
Apuntes de electrónica básica, arquitectura de microcontroladores y C/C++ aplicado a Arduino.

- *Temas sugeridos para ir creando:*
  - [[ley-de-ohm|Ley de Ohm y potencia eléctrica]]
  - [[entradas-salidas-digitales|Entradas y salidas digitales (HIGH/LOW, Pull-up)]]
  - [[pwm-y-analogico|Señales analógicas, ADC y PWM]]
  - [[tiempo-sin-bloqueo-millis|Temporización sin bloqueo con millis()]]
  - [[comunicacion-serial|Comunicación Serial (UART)]]

---

## 2. Componentes (`02-componentes/`)
Fichas técnicas rápidas con pines, voltajes, límites de corriente, fórmulas y usos típicos.

- **[[mi-inventario|Mi inventario de hardware y proyectos posibles]]**
- **[[proximas-compras|Próximas compras sugeridas]]**
- **Placa y prototipado:**
  - [[arduino-uno|Arduino Uno R3]]
  - [[protoboard|Protoboard (Breadboard)]]
- **Componentes básicos:**
  - [[led|LED (Diodo Emisor de Luz)]]
  - [[resistencia|Resistencia]]
  - [[pulsador|Pulsador (Push Button)]]
  - [[potenciometro|Potenciómetro]]
- **Sensores:**
  - [[sensor-pir-hc-sr501|Sensor de movimiento PIR (HC-SR501)]]
  - [[sensor-ir-obstaculos|Sensor de obstáculos IR (MH-B / FC-51)]]
  - [[sensor-lluvia-humedad|Sensores de lluvia y humedad de suelo (LM393)]]
- **Salidas y displays:**
  - [[tira-ws2812b|Barra de 8 LEDs RGB direccionables (WS2812B)]]
  - [[display-tm1637|Display 7 segmentos de 4 dígitos (TM1637)]]
  - [[buzzer|Buzzer (Zumbador)]]

---

## 3. Experimentos (`03-experimentos/`)
Registro práctico de circuitos probados en protoboard, mediciones, código y errores resueltos.

- **Proyectos activos:**
  - [[01-desk-buddy|01 — Desk Buddy (Compañero de Escritorio)]]
- Usá la plantilla [[experimento-template]] cada vez que documentes una práctica nueva.
- Seguí tu avance general desde `bitacora.md` en la raíz del repositorio.

---

## 4. Recursos y Plantillas
- Plantilla de práctica: [[experimento-template]]
- Guía visual interactiva de Desk Buddy: `docs/guias/desk-buddy-guia.html` *(abrir en navegador)*
- Imágenes, fotos de protoboard y esquemáticos: carpeta `assets/`
- Código fuente de Arduino: carpeta `sketches/` en la raíz del repositorio
- Resumen rápido de sintaxis C/Arduino: `cheatsheets/fundamentos-c-arduino.md`
