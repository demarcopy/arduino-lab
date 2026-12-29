---
tipo: componente
subtipo: actuador-acustico
polaridad: si
voltaje: "3.3V - 5V (módulos y piezo estándar)"
corriente_nominal: "15mA - 30mA"
aliases:
  - zumbador
  - piezo
tags:
  - componente
  - salida
  - actuador
  - audio
---

# Buzzer (Zumbador)

![[comp-buzzer.svg|600]]

Un **buzzer** es un transductor acústico que emite sonidos o tonos al recibir energía eléctrica. En kits de Arduino existen dos tipos muy parecidos por fuera pero **distintos en cómo se programan**:

## Activo vs. Pasivo

| Característica | Buzzer Activo | Buzzer Pasivo |
| :--- | :--- | :--- |
| Oscilador interno | **Sí** | **No** |
| Cómo se controla | `digitalWrite(pin, HIGH)` / `LOW` | `tone(pin, frecuencia)` / `noTone(pin)` |
| Sonido | Un solo pitido fijo (~2 kHz) | Notas musicales y frecuencias variables |
| Cómo reconocerlo | Base sellada en resina negra; suele traer sticker blanco arriba | Se suele ver la plaquita PCB verde en la base |
| Prueba rápida | Conectado directo a `5V` y `GND` **suena continuo** | Conectado directo a `5V` y `GND` solo hace un **clic** |

## Polaridad y conexión
- **Positivo (`+`)**: pata más **larga** y marca `+` en la carcasa superior → pin digital de Arduino (opcionalmente pasando por una [[resistencia]] de `100 Ω` para bajar volumen y limitar corriente).
- **Negativo (`-`)**: pata más **corta** → `GND`.

> [!note] Protección del pin de Arduino
> Si el buzzer consume cerca de 30 mA (o si usás uno de 12 V), controlalo a través de un **transistor NPN** (ej. 2N2222 / BC547) con resistencia en la base en lugar de conectarlo directo al pin digital.

## Ejemplos de código

### Buzzer activo
```cpp
constexpr uint8_t PIN_BUZZER = 8;

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
}

void loop() {
  digitalWrite(PIN_BUZZER, HIGH); // Suena
  delay(200);
  digitalWrite(PIN_BUZZER, LOW);  // Silencio
  delay(800);
}
```

### Buzzer pasivo (frecuencias con `tone()`)
```cpp
constexpr uint8_t PIN_BUZZER = 8;

void setup() {
  // tone() configura el pin automáticamente como salida
}

void loop() {
  tone(PIN_BUZZER, 440, 250); // Nota La (440 Hz) durante 250 ms
  delay(500);
  tone(PIN_BUZZER, 880, 250); // Nota La agudo (880 Hz) durante 250 ms
  delay(1000);
}
```

> [!warning] Conflicto con PWM en Arduino Uno/Nano
> La función `tone()` usa el **Timer 2** interno, lo que deshabilita `analogWrite()` (PWM) en los pines **`D3` y `D11`** mientras se utiliza. Evitá combinar `tone()` con salidas PWM en esos dos pines.

## Relacionados
- [[resistencia]]
- [[protoboard]]
- [[pulsador]]
- [[00-Inicio]]
