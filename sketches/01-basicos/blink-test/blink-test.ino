/*
 * Proyecto:    Blink Test (Prueba inicial de placa)
 * Carpeta:     sketches/01-basicos/blink-test/blink-test.ino
 * Descripción: Hace parpadear el LED integrado en la placa (LED_BUILTIN)
 *              y envía el estado actual por el Monitor Serie.
 *
 * Placa:       Arduino Uno / Nano / Mega (o cualquier placa compatible)
 * Hardware:    No requiere componentes externos (usa el LED integrado en D13).
 *              Si conectás un LED externo al mismo pin, recordá colocar una
 *              resistencia limitadora de 220 Ω o 330 Ω en serie.
 */

// -----------------------------------------------------------------------------
// Configuración (constantes en tiempo de compilación, no ocupan SRAM extra)
// -----------------------------------------------------------------------------
constexpr uint8_t PIN_LED = LED_BUILTIN;         // Pin 13 en Arduino Uno / Nano
constexpr uint16_t INTERVALO_MS = 1000;          // Tiempo de espera en milisegundos
constexpr uint32_t VELOCIDAD_SERIAL = 9600;      // Baudios del Monitor Serie

// -----------------------------------------------------------------------------
// setup(): se ejecuta UNA sola vez al encender o resetear la placa
// -----------------------------------------------------------------------------
void setup() {
  // Configuramos el pin del LED como salida digital
  pinMode(PIN_LED, OUTPUT);

  // Iniciamos la comunicación serie para depurar desde la PC (opcional)
  Serial.begin(VELOCIDAD_SERIAL);
  Serial.println(F("arduino-lab: blink-test iniciado"));
}

// -----------------------------------------------------------------------------
// loop(): se repite indefinidamente mientras la placa tenga energía
// -----------------------------------------------------------------------------
void loop() {
  // Encender el LED (5V en Uno/Nano -> estado lógico HIGH)
  digitalWrite(PIN_LED, HIGH);
  Serial.println(F("LED: ON"));
  delay(INTERVALO_MS);  // Espera bloqueante de 1 segundo

  // Apagar el LED (0V -> estado lógico LOW)
  digitalWrite(PIN_LED, LOW);
  Serial.println(F("LED: OFF"));
  delay(INTERVALO_MS);  // Espera bloqueante de 1 segundo
}

/*
 * Nota de aprendizaje:
 * delay() detiene por completo la ejecución del microcontrolador durante el
 * tiempo indicado. Para ejercicios iniciales es ideal por su simplicidad;
 * cuando necesites leer botones o sensores al mismo tiempo que parpadea un LED,
 * el siguiente paso es reemplazar delay() por temporización con millis().
 */
