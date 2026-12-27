# Cheatsheet: Fundamentos de C/C++ para Arduino

Referencia rápida orientada a placas **AVR de 8 bits** (Arduino Uno, Nano, Mega). Cuando uses placas de 32 bits (ESP32, RP2040, Arduino Uno R4), los tamaños de algunos tipos como `int` cambian; por eso en embebidos se recomienda acostumbrarse a los tipos de ancho fijo (`uint8_t`, `int16_t`, `uint32_t`).

---

## 1. Tipos de datos

| Tipo Arduino / C | Tipo ancho fijo | Tamaño (Uno/Nano) | Rango aproximado | Uso típico |
| :--- | :--- | :---: | :--- | :--- |
| `bool` | — | 1 byte | `true` / `false` | Banderas de estado |
| `byte` / `unsigned char` | `uint8_t` | 1 byte | `0` a `255` | Pines, valores PWM, bytes crudos |
| `char` | `int8_t` | 1 byte | `-128` a `127` | Caracteres ASCII |
| `int` | `int16_t` | 2 bytes | `-32,768` a `32,767` | Lecturas ADC, contadores chicos |
| `unsigned int` | `uint16_t` | 2 bytes | `0` a `65,535` | Contadores positivos, intervalos cortos |
| `long` | `int32_t` | 4 bytes | `-2.14e9` a `2.14e9` | Cálculos grandes con signo |
| `unsigned long` | `uint32_t` | 4 bytes | `0` a `4,294,967,295` | **Siempre para `millis()` y `micros()`** |
| `float` / `double`* | — | 4 bytes | ±3.4e38 (~6–7 dígitos) | Cálculos con decimales (más lentos en AVR) |

> *En Arduino Uno/Nano (AVR), `double` tiene la misma precisión que `float` (4 bytes).

### Constantes recomendadas
Preferí `const` o `constexpr` en lugar de `#define` para pines y parámetros: respetan tipos de datos y dan mejores errores de compilación.

```cpp
constexpr uint8_t PIN_BOTON = 2;
constexpr uint16_t TIEMPO_REBOTE_MS = 50;
```

---

## 2. Estructura de un sketch: `setup()` vs `loop()`

En C/C++ estándar el programa empieza en `main()`. El framework de Arduino define `main()` internamente más o menos así:

```cpp
int main() {
  init();      // Configura timers, ADC y hardware interno
  setup();     // Tu código de inicialización (1 sola vez)
  for (;;) {
    loop();    // Tu código principal (bucle infinito)
  }
}
```

- **`setup()`**: se ejecuta una vez al encender o presionar Reset. Acá configurás pines (`pinMode`), comunicación (`Serial.begin`), pantallas y sensores.
- **`loop()`**: se ejecuta continuamente. Pensalo como el ciclo de actualización de tu sistema: **leer entradas → procesar lógica → actualizar salidas**.

---

## 3. Entradas y salidas digitales

Los pines digitales manejan dos estados: `HIGH` (5 V en Uno/Nano, 3.3 V en placas de 3.3 V) y `LOW` (0 V / `GND`).

### `pinMode(pin, modo)`
```cpp
pinMode(13, OUTPUT);       // Pin como salida (LED, relé, buzzer)
pinMode(2, INPUT);         // Pin como entrada (requiere resistencia pull-up/down externa)
pinMode(3, INPUT_PULLUP);  // Entrada con resistencia pull-up interna (~20k-50k Ω)
```

> **Tip con `INPUT_PULLUP`:** conectás el pulsador entre el pin y `GND` sin resistencia externa. La lógica queda invertida: suelto = `HIGH`, presionado = `LOW`.

### `digitalWrite(pin, valor)` y `digitalRead(pin)`
```cpp
digitalWrite(13, HIGH);             // Enciende salida
digitalWrite(13, LOW);              // Apaga salida

int estado = digitalRead(3);        // Devuelve HIGH (1) o LOW (0)
if (estado == LOW) {
  // El botón con INPUT_PULLUP fue presionado
}
```

---

## 4. Entradas analógicas y salidas PWM

### `analogRead(pin)` — Conversor Analógico-Digital (ADC)
Lee un voltaje continuo en los pines `A0`..`A5` (en Uno) y lo convierte a un número entero.
- Resolución en Arduino Uno/Nano: **10 bits → valores de `0` a `1023`** (0 V = `0`, 5 V = `1023`).
- No hace falta llamar a `pinMode()` para usar `analogRead()`.

```cpp
int lectura = analogRead(A0);                 // 0..1023
float voltaje = lectura * (5.0 / 1023.0);     // Conversión aproximada a voltios
```

### `analogWrite(pin, ciclo)` — PWM (Modulación por Ancho de Pulso)
**No genera un voltaje analógico real** (los AVR no tienen DAC), sino una señal cuadrada rápida que varía el porcentaje de tiempo en `HIGH` (*duty cycle*). Sirve para variar el brillo de un LED o la velocidad de un motor (vía driver).
- Solo funciona en pines marcados con **`~`** (en Uno: `3, 5, 6, 9, 10, 11`).
- Resolución: **8 bits → valores de `0` (0 %) a `255` (100 %)**.

```cpp
analogWrite(9, 128);  // ~50 % de ciclo de trabajo en el pin ~9
```

---

## 5. Tiempo y depuración por Monitor Serie

```cpp
// Monitor Serie
Serial.begin(9600);           // En setup()
Serial.print(F("Valor: "));   // Sin salto de línea
Serial.println(lectura);      // Con salto de línea

// Temporización sin bloqueo (patrón Blink Without Delay)
unsigned long ultimoTiempo = 0;
constexpr unsigned long INTERVALO = 500;

void loop() {
  unsigned long ahora = millis();
  if (ahora - ultimoTiempo >= INTERVALO) {
    ultimoTiempo = ahora;
    // Ejecutar tarea periódica sin frenar el resto del programa
  }
}
```

---

## 6. Nociones básicas de memoria en microcontroladores

A diferencia de una PC con gigabytes de RAM, un **Arduino Uno (ATmega328P)** tiene recursos muy acotados repartidos en tres memorias distintas:

| Memoria | Capacidad (Uno) | Volátil | Qué guarda |
| :--- | :---: | :---: | :--- |
| **Flash** | 32 KB (~0.5 KB bootloader) | No | Tu código compilado y constantes guardadas con `PROGMEM` / `F()` |
| **SRAM** | **2 KB (2048 bytes)** | Sí | Variables globales, buffers (`Serial`), pila (*stack*) y *heap* |
| **EEPROM** | 1 KB (1024 bytes) | No | Configuraciones que deben sobrevivir al apagado (límite ~100,000 escrituras) |

### Buenas prácticas desde el día 1
1. **Usá la macro `F()` en textos fijos de `Serial.print`:**
   ```cpp
   Serial.println(F("Texto guardado en Flash, no consume SRAM"));
   ```
2. **Elegí el tipo de dato más chico que alcance:** usar `uint8_t` en vez de `int` para números de pin o valores `0..255` ahorra la mitad de SRAM.
3. **Evitá abusar de la clase `String` en AVR:** asigna memoria dinámica en el *heap* y puede fragmentar los 2 KB de SRAM en programas que corren horas. Para textos fijos o simples, preferí arreglos `char[]` (`c-strings`) o imprimir por partes.
4. **Cuidá la EEPROM:** nunca escribas en EEPROM dentro de `loop()` sin una condición de cambio (usá `EEPROM.update()` en vez de `EEPROM.write()`).
