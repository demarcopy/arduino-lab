---
tipo: componente
subtipo: pasivo-variable
polaridad: no
voltaje: "3.3V - 5V (como divisor de tensión)"
valor_tipico: "10 kΩ lineal (B10K)"
aliases:
  - pot
  - resistencia variable
tags:
  - componente
  - entrada
  - analogico
  - pasivo
---

# Potenciómetro

![[comp-potenciometro.svg|600]]

Un **potenciómetro** es una [[resistencia]] de 3 terminales con un cursor móvil (*wiper*) accionado por un eje giratorio. En Arduino se usa casi siempre como **divisor de tensión variable** para leer una posición analógica (`0 V` a `5 V`).

## Terminales y conexión

| Terminal | Conexión típica | Función |
| :--- | :--- | :--- |
| Extremo 1 (izquierdo) | `GND` | Referencia inferior (`0 V`) |
| **Central (cursor)** | **`A0` .. `A5`** | **Salida de voltaje variable** |
| Extremo 3 (derecho) | `5V` (o `3.3V`) | Referencia superior |

*(Si invertís los dos extremos, el potenciómetro sigue funcionando igual pero gira en sentido contrario).*

## Qué valor y curva elegir para Arduino
- **Valor recomendado: `10 kΩ` (`B10K`)**. Consume muy poca corriente ($I = 5\text{ V} / 10\text{ k}\Omega = 0.5\text{ mA}$) y tiene impedancia ideal para el ADC del Arduino Uno/Nano.
- **Curva lineal (`B`)**: el voltaje varía de forma proporcional al ángulo de giro (la que querés para lecturas en Arduino).
- **Curva logarítmica (`A`)**: pensada para volumen de audio; en Arduino produce una lectura concentrada en un extremo del giro.

## Lectura en Arduino (`analogRead`)

En Arduino Uno/Nano el ADC es de **10 bits** (`0` a `1023`):

$$V_{out} = V_{cc} \cdot \frac{\text{lectura}}{1023}$$

```cpp
constexpr uint8_t PIN_POT = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int lectura = analogRead(PIN_POT);           // 0..1023
  uint8_t pwm = map(lectura, 0, 1023, 0, 255); // Escala útil para PWM (ej. brillo de LED)
  float voltaje = lectura * (5.0 / 1023.0);

  Serial.print(F("ADC: "));
  Serial.print(lectura);
  Serial.print(F(" | V: "));
  Serial.println(voltaje, 2);
  delay(100);
}
```

> [!danger] Cuidado con la pata central
> Nunca conectes la pata **central** a `5V` o `GND` mientras un extremo esté al potencial opuesto: al girar la perilla hasta el tope, la resistencia cae a `0 Ω` y producís un **cortocircuito directo** entre `5V` y `GND`.

> [!tip] Estabilidad en protoboard
> Muchos potenciómetros tienen patas gruesas que se aflojan en la [[protoboard]]. Si las lecturas saltan solas al tocarlo, verificá que esté bien calzado o usá cables jumper macho-hembra.

## Relacionados
- [[resistencia]]
- [[protoboard]]
- [[led]]
- [[00-Inicio]]
