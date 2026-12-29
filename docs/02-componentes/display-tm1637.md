---
tipo: componente
subtipo: display
polaridad: si
voltaje: "3.3V - 5V"
corriente_nominal: "30mA - 80mA (según brillo y segmentos encendidos)"
en_inventario: true
aliases:
  - TM1637
  - display 7 segmentos
  - display 4 digitos
tags:
  - componente
  - salida
  - display
  - interfaz
  - inventario
---

# Display 7 Segmentos de 4 Dígitos (TM1637)

![[comp-display-tm1637.svg|600]]

Módulo de 4 dígitos LED con dos puntos centrales (`:`) ideal para mostrar **horas/minutos (`MM:SS`)**, contadores, temperaturas o porcentajes usando **solo 2 pines de datos** (gracias al chip driver integrado **TM1637**, en lugar de los 12 pines que exigiría un display crudo).

## Pinout (4 pines laterales)

| Pin módulo | Conexión Arduino | Función |
| :--- | :--- | :--- |
| `VCC` | `5V` | Alimentación |
| `GND` | `GND` | Tierra común |
| `CLK` | Cualquier pin digital (ej. `D4`) | Señal de reloj |
| `DIO` | Cualquier pin digital (ej. `D5`) | Señal de datos |

> [!note] No es I2C estándar
> Aunque tiene pines `CLK` y `DIO`, el protocolo del TM1637 **no es I2C real** (no tiene dirección I2C ni usa `A4`/`A5`). Podés conectarlo a cualquier par de pines digitales.

## Librería recomendada
En el Gestor de Librerías de Arduino IDE / PlatformIO instalá **`TM1637`** (de *Avishay Orpaz*, incluye `#include <TM1637Display.h>`).

## Código de ejemplo

```cpp
#include <TM1637Display.h>

constexpr uint8_t PIN_CLK = 4;
constexpr uint8_t PIN_DIO = 5;

TM1637Display display(PIN_CLK, PIN_DIO);

void setup() {
  display.setBrightness(4); // Brillo de 0 (mínimo) a 7 (máximo)
}

void loop() {
  for (int i = 0; i <= 9999; i++) {
    display.showNumberDec(i, true); // true = rellena con ceros a la izquierda
    delay(250);
  }
}
```

> [!tip] Mostrar los dos puntos (`:`) para un reloj o temporizador
> Usá `display.showNumberDecEx(1230, 0b01000000, true);` para mostrar `12:30` con los dos puntos encendidos.

## Relacionados
- [[mi-inventario]]
- [[sensor-ir-obstaculos]]
- [[sensor-lluvia-humedad]]
- [[pulsador]]
- [[00-Inicio]]
