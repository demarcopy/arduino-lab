---
tipo: componente
subtipo: sensor-digital
polaridad: si
voltaje: "3.3V - 5V"
corriente_nominal: "~20mA"
en_inventario: true
aliases:
  - FC-51
  - MH-B
  - sensor infrarrojo
  - sensor de obstaculos
tags:
  - componente
  - sensor
  - digital
  - infrarrojo
  - inventario
---

# Sensor de Obstáculos Infrarrojo (MH-B / FC-51)

![[comp-sensor-ir.svg|600]]

Módulo óptico que emite luz infrarroja por el LED transparente y mide cuánta luz rebota contra un objeto usando el fotodiodo receptor oscuro. Un comparador **LM393** convierte esa señal en una salida digital limpia.

## Pinout

| Pin módulo | Conexión Arduino | Función |
| :--- | :--- | :--- |
| `VCC` | `5V` | Alimentación |
| `GND` | `GND` | Tierra común |
| `OUT` | Pin digital (ej. `D3`) | **`LOW` cuando detecta obstáculo**, `HIGH` cuando está despejado |

## Ajuste de distancia
- Rango típico: **2 cm a 25–30 cm** (depende del color de la superficie: superficies blancas reflejan mejor que superficies negras mate).
- Girá el **potenciómetro azul (`3362`)** con un destornillador chico hasta que el LED de salida se encienda exactamente a la distancia deseada.

## Código de ejemplo (detector / contador)

```cpp
constexpr uint8_t PIN_IR = 3;

void setup() {
  pinMode(PIN_IR, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Lógica activa en LOW: obstáculo presente = LOW
  if (digitalRead(PIN_IR) == LOW) {
    Serial.println(F("Obstáculo detectado"));
  }
  delay(100);
}
```

> [!warning] Limitaciones a tener en cuenta
> - La luz solar directa contiene mucho infrarrojo y puede generar falsos disparos en exteriores.
> - Objetos de color negro mate absorben el infrarrojo y reducen drásticamente la distancia de detección.

## Relacionados
- [[mi-inventario]]
- [[display-tm1637]]
- [[buzzer]]
- [[00-Inicio]]
