---
tipo: componente
subtipo: microcontrolador
polaridad: si
voltaje: "5V (lógica) · Alimentación: USB 5V o Jack DC 7V-12V"
corriente_nominal: "20mA máx. recomendado por pin (200mA total chip)"
en_inventario: true
aliases:
  - Uno R3
  - ATmega328P
tags:
  - componente
  - placa
  - microcontrolador
  - inventario
---

# Arduino Uno R3

![[comp-arduino-uno.svg|600]]

Placa de desarrollo basada en el microcontrolador **ATmega328P** (arquitectura AVR de 8 bits a 16 MHz). Tu placa incluye el encapsulado **DIP removible** y el chip conversor USB-Serie **ATmega16U2** (reconocido directamente por Windows / Arduino IDE sin drivers CH340 extra).

## Especificaciones clave

| Recurso | Valor |
| :--- | :--- |
| Microcontrolador | ATmega328P (8 bits, 16 MHz) |
| Voltaje lógico | `5 V` |
| Memoria Flash / SRAM / EEPROM | `32 KB` / `2 KB` / `1 KB` |
| Pines digitales | `14` (`D0`–`D13`, de los cuales `6` son PWM `~`: `3, 5, 6, 9, 10, 11`) |
| Entradas analógicas (ADC 10-bit) | `6` (`A0`–`A5`, valores `0..1023`; también sirven como digitales) |
| Comunicaciones por hardware | UART (`D0`/`D1`), I2C (`A4` SDA / `A5` SCL), SPI (`D10`–`D13`) |
| LED integrado (`LED_BUILTIN`) | Pin `D13` |

## Formas de alimentación
1. **Puerto USB-B (`5 V`)**: ideal para programar y alimentar sensores + pocos LEDs (hasta ~450 mA seguros desde el puerto USB de la PC).
2. **Jack DC barrel (`7 V – 12 V`, centro positivo)** o pin `VIN`: pasa por el regulador interno de `5 V`. Acá podés conectar una batería de `9 V` con clip barrel.
3. **Pin `5V`**: salida regulada para alimentar sensores y módulos de 5 V.

> [!warning] Reglas de oro para no quemar la placa
> - Evitá usar `D0` (RX) y `D1` (TX) si estás usando el Monitor Serie o subiendo código por USB.
> - Nunca conectes más de `5 V` a un pin digital o analógico.
> - No alimentes cargas pesadas (motores, muchos LEDs al 100 % de brillo blanco) desde el pin `5V` del Arduino.

## Relacionados
- [[mi-inventario]]
- [[protoboard]]
- [[00-Inicio]]
