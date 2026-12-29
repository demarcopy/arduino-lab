---
tipo: componente
subtipo: optoelectronica-rgb
polaridad: si
voltaje: "5V DC"
corriente_nominal: "Hasta 60mA por LED (máx. ~480mA los 8 LEDs en blanco al 100%)"
en_inventario: true
aliases:
  - WS2812B
  - NeoPixel
  - barra LED RGB
tags:
  - componente
  - salida
  - led
  - rgb
  - inventario
---

# Barra de 8 LEDs RGB Direccionables (WS2812B / NeoPixel)

![[comp-tira-ws2812b.svg|600]]

Placa rígida con **8 LEDs RGB SMD 5050** con controlador inteligente integrado en cada LED. Permite elegir **color y brillo independiente para cada uno de los 8 píxeles** usando **un único pin digital** del Arduino.

## Pinout (verificá el reverso de la barra)
Tiene pads/pines en ambos extremos: entrá siempre por el lado **`DIN`** (*Data In*), nunca por `DOUT` (*Data Out*, que sirve para encadenar otra barra).

| Pin barra | Conexión Arduino | Función |
| :--- | :--- | :--- |
| `5V` / `VCC` | `5V` | Alimentación |
| `GND` | `GND` | Tierra común |
| `DIN` / `IN` | Pin digital (ej. `D6`) vía [[resistencia]] `330 Ω` | Señal de datos |

> [!tip] Revisá los pines del reverso
> Muchas barras WS2812B de 8 LEDs vienen con pads sin soldar. Si todavía no tiene pines header soldados, vas a necesitar soldar 3 pines macho (o cables) en el extremo `DIN / 5V / GND`.

## Consumo de corriente (importante)
Cada LED WS2812B consume hasta **~60 mA** en blanco al 100 % de brillo (`R=255, G=255, B=255`).
- 8 LEDs al 100 % blanco = **~480 mA** (justo en el límite del puerto USB).
- **Buena práctica:** en el código limitá el brillo global con `strip.setBrightness(40)` o `50` (escala `0..255`). Igual brilla muchísimo a la vista y baja el consumo a **< 100 mA**, seguro para alimentar directo desde el Arduino por USB.

## Librería y código de ejemplo
Instalá **`Adafruit NeoPixel`** (o `FastLED`) desde el Gestor de Librerías.

```cpp
#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_LEDS = 6;
constexpr uint8_t CANT_LEDS = 8;

Adafruit_NeoPixel barra(CANT_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);

void setup() {
  barra.begin();
  barra.setBrightness(40); // Mantiene consumo seguro por USB
  barra.show();            // Apaga todos al inicio
}

void loop() {
  for (uint8_t i = 0; i < CANT_LEDS; i++) {
    barra.clear();
    barra.setPixelColor(i, barra.Color(0, 150, 255)); // Celeste
    barra.show();
    delay(120);
  }
}
```

## Relacionados
- [[mi-inventario]]
- [[led]]
- [[resistencia]]
- [[sensor-lluvia-humedad]]
- [[00-Inicio]]
