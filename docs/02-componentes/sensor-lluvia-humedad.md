---
tipo: componente
subtipo: sensor-mixto
polaridad: si
voltaje: "3.3V - 5V"
corriente_nominal: "~15mA - 35mA"
en_inventario: true
aliases:
  - sensor de lluvia
  - sensor de humedad de suelo
  - YL-69
  - YL-83
  - LM393
tags:
  - componente
  - sensor
  - analogico
  - digital
  - ambiente
  - inventario
---

# Sensores de Lluvia y Humedad de Suelo (con placa LM393)

![[comp-sensor-lluvia-humedad.svg|600]]

Tenés dos sensores que funcionan con el **mismo principio resistivo** y usan placas comparadoras **LM393** idénticas:
1. **Sensor de lluvia (`Raindrops module` DSK / YL-83)**: placa negra con pistas de cobre en peine; detecta gotas de agua.
2. **Sensor de humedad de suelo (YL-69 / FC-28)**: sonda en horquilla que se clava en la tierra de una maceta.

A mayor cantidad de agua/humedad, **menor resistencia eléctrica** entre las pistas, y **menor voltaje** en la salida analógica `AO`.

## Conexión en 2 pasos
1. **Sonda → Placa LM393**: conectá los 2 pines de la sonda a los 2 pines del lado izquierdo del módulo LM393 usando los 2 cables Hembra–Hembra (no tienen polaridad).
2. **Placa LM393 → Arduino**:

| Pin módulo LM393 | Conexión Arduino | Función |
| :--- | :--- | :--- |
| `VCC` | `5V` *(o un pin digital para evitar corrosión)* | Alimentación |
| `GND` | `GND` | Tierra común |
| `DO` | Pin digital (opcional) | Salida digital por umbral (ajustable con potenciómetro azul) |
| `AO` | Pin analógico (`A0` o `A1`) | Valor continuo `0..1023` (**seco ≈ 1023**, **mojado ≈ 200–400**) |

## Código de ejemplo (lectura con protección contra corrosión)

```cpp
constexpr uint8_t PIN_ENERGIA_SENSOR = 7; // Alimenta el módulo solo al medir
constexpr uint8_t PIN_SENSOR_AO = A0;

void setup() {
  pinMode(PIN_ENERGIA_SENSOR, OUTPUT);
  digitalWrite(PIN_ENERGIA_SENSOR, LOW);
  Serial.begin(9600);
}

void loop() {
  // 1. Encender sensor solo unos milisegundos para medir
  digitalWrite(PIN_ENERGIA_SENSOR, HIGH);
  delay(20);

  // 2. Leer ADC (1023 = seco, menor valor = más húmedo)
  int crudo = analogRead(PIN_SENSOR_AO);

  // 3. Apagar sensor para evitar electrólisis
  digitalWrite(PIN_ENERGIA_SENSOR, LOW);

  // Convertir a porcentaje aproximado (calibrar según tu tierra/agua)
  int humedadPct = constrain(map(crudo, 1000, 300, 0, 100), 0, 100);

  Serial.print(F("ADC: "));
  Serial.print(crudo);
  Serial.print(F(" | Humedad aprox: "));
  Serial.print(humedadPct);
  Serial.println(F("%"));

  delay(2000);
}
```

> [!danger] Evitá destruir la sonda por electrólisis
> Si dejás el sensor de humedad de suelo alimentado permanentemente en `5V` dentro de tierra húmeda, las pistas metálicas se oxidan y corroen en pocos días. **Alimentá `VCC` desde un pin digital** y encendelo solo durante `20 ms` cada vez que quieras tomar una medición (cada varios segundos o minutos).

## Relacionados
- [[mi-inventario]]
- [[display-tm1637]]
- [[tira-ws2812b]]
- [[buzzer]]
- [[00-Inicio]]
