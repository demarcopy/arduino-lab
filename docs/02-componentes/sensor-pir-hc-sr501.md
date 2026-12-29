---
tipo: componente
subtipo: sensor-digital
polaridad: si
voltaje: "5V - 20V (lógica de salida 3.3V, compatible con Arduino 5V)"
corriente_nominal: "< 65uA en reposo"
en_inventario: true
aliases:
  - PIR
  - HC-SR501
  - sensor de movimiento
tags:
  - componente
  - sensor
  - digital
  - domotica
  - inventario
---

# Sensor de Movimiento PIR (HC-SR501)

![[comp-sensor-pir.svg|600]]

El **HC-SR501** es un sensor infrarrojo pasivo (*Passive Infrared*) que detecta cambios en la radiación infrarroja (calor corporal) dentro de su campo de visión gracias al domo Fresnel blanco.

## Pinout (mirando desde abajo con los 2 potenciómetros hacia vos)

> [!tip] Verificá siempre la serigrafía debajo del domo
> Si levantás suavemente el domo blanco (va a presión), en la placa PCB está impreso `VCC`, `OUT` y `GND` junto a los 3 pines.

| Pin | Conexión a Arduino | Función |
| :--- | :--- | :--- |
| `VCC` | `5V` | Alimentación |
| `OUT` | Pin digital (ej. `D2`) | `HIGH` (3.3 V) al detectar movimiento, `LOW` (0 V) en reposo |
| `GND` | `GND` | Tierra común |

## Ajustes físicos en la placa
- **Potenciómetro de sensibilidad / distancia** (3 m a ~7 m).
- **Potenciómetro de tiempo de retardo (*Time Delay*)**: cuánto tiempo permanece `OUT` en `HIGH` tras detectar movimiento (desde ~3 s hasta ~5 min). Para pruebas, giralo casi al mínimo (sentido antihorario).
- **Jumper amarillo de disparo**:
  - **`H` (Repetible / *Retriggering*)**: mantiene `HIGH` mientras siga habiendo movimiento (el más usado).
  - **`L` (Disparo único)**: sube a `HIGH`, cumple el tiempo configurado y vuelve a `LOW` aunque siga el movimiento.

## Código de ejemplo

```cpp
constexpr uint8_t PIN_PIR = 2;
constexpr uint8_t PIN_LED = LED_BUILTIN;

void setup() {
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("Calibrando PIR (esperar ~30s)..."));
}

void loop() {
  bool movimiento = digitalRead(PIN_PIR) == HIGH;
  digitalWrite(PIN_LED, movimiento ? HIGH : LOW);

  if (movimiento) {
    Serial.println(F("Movimiento detectado!"));
  }
  delay(200);
}
```

> [!warning] Tiempo de estabilización (*warm-up*)
> Al energizar el HC-SR501 tarda **30 a 60 segundos** en estabilizarse; durante ese lapso puede dar falsos positivos. Es completamente normal.

## Relacionados
- [[mi-inventario]]
- [[buzzer]]
- [[tira-ws2812b]]
- [[00-Inicio]]
