/*
 * Proyecto:    Desk Buddy v1 (Núcleo Pomodoro + Expresiones LED + Buzzer)
 * Carpeta:     sketches/04-proyectos/desk-buddy-v1/desk-buddy-v1.ino
 * Descripción: Etapa 1 del compañero de escritorio. Implementa un temporizador
 *              Pomodoro no bloqueante (millis) con máquina de estados, barra de
 *              progreso y animaciones en WS2812B, display MM:SS en TM1637,
 *              patrones sonoros en buzzer activo y control por pulsadores o
 *              Monitor Serie (útil para probar antes de cablear los botones).
 *
 * Placa:       Arduino Uno R3
 * Librerías:   - TM1637 (Avishay Orpaz) -> #include <TM1637Display.h>
 *              - Adafruit NeoPixel      -> #include <Adafruit_NeoPixel.h>
 *
 * Pinout fijo (compatible con etapas futuras v2 IR y v3 LDR + Potenciómetro):
 *   D2 -> Pulsador PLAY / PAUSA   (INPUT_PULLUP, otra pata a GND)
 *   D3 -> Pulsador RESET / PRESET (INPUT_PULLUP, otra pata a GND)
 *   D4 -> TM1637 CLK
 *   D5 -> TM1637 DIO
 *   D6 -> WS2812B DIN (en serie con resistencia de 330 Ω)
 *   D8 -> Buzzer activo KY-012 pin S (pin - a GND)
 *
 * Comandos por Monitor Serie (9600 baudios):
 *   'p' -> Equivalente a presionar PLAY / PAUSA
 *   'r' -> Equivalente a presionar RESET / PRESET
 *   's' -> Imprime el estado actual y pomodoros completados
 */

#include <Adafruit_NeoPixel.h>
#include <TM1637Display.h>

// -----------------------------------------------------------------------------
// Configuración de pines y constantes de hardware
// -----------------------------------------------------------------------------
constexpr uint8_t PIN_BTN_PLAY   = 2;
constexpr uint8_t PIN_BTN_RESET  = 3;
constexpr uint8_t PIN_TM_CLK     = 4;
constexpr uint8_t PIN_TM_DIO     = 5;
constexpr uint8_t PIN_LEDS       = 6;
constexpr uint8_t PIN_BUZZER     = 8;

constexpr uint8_t CANT_LEDS      = 8;
constexpr uint8_t BRILLO_LEDS    = 40;   // Límite seguro para alimentar por USB (<100 mA)
constexpr uint8_t BRILLO_DISPLAY = 4;    // 0 (mínimo) a 7 (máximo)

constexpr uint32_t VELOCIDAD_SERIAL = 9600;
constexpr uint16_t DEBOUNCE_MS      = 45;
constexpr uint16_t AUTO_MUTE_MS     = 15000; // Silencia la alarma tras 15 s sin respuesta

// -----------------------------------------------------------------------------
// Presets de tiempo (en segundos)
// Incluye un preset de 10 s ("modo demo") para probar todo sin esperar 25 min.
// -----------------------------------------------------------------------------
struct Preset {
  const char* nombre;
  uint16_t enfoqueSeg;
  uint16_t descansoSeg;
};

constexpr Preset PRESETS[] = {
  {"Pomodoro 25/5", 25 * 60, 5 * 60},
  {"Sprint 15/3",   15 * 60, 3 * 60},
  {"Corto 5/1",      5 * 60, 1 * 60},
  {"Demo 10s/5s",        10,      5}
};
constexpr uint8_t CANT_PRESETS = sizeof(PRESETS) / sizeof(PRESETS[0]);

// -----------------------------------------------------------------------------
// Segmentos personalizados para palabras cortas en el TM1637
// -----------------------------------------------------------------------------
constexpr uint8_t SEG_HI[] = {
  0x00,
  SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,  // H
  SEG_E | SEG_F,                          // I
  0x00
};

constexpr uint8_t SEG_PAUS[] = {
  SEG_A | SEG_B | SEG_E | SEG_F | SEG_G,          // P
  SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,  // A
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          // U
  SEG_A | SEG_C | SEG_D | SEG_F | SEG_G           // S
};

constexpr uint8_t SEG_DONE[] = {
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_G,          // d
  SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,  // O
  SEG_C | SEG_E | SEG_G,                          // n
  SEG_A | SEG_D | SEG_E | SEG_F | SEG_G           // E
};

// -----------------------------------------------------------------------------
// Máquina de estados
// -----------------------------------------------------------------------------
enum class Estado : uint8_t {
  REPOSO,
  ENFOQUE,
  PAUSA,
  ALARMA,
  DESCANSO
};

// -----------------------------------------------------------------------------
// Utilidad de debounce no bloqueante para pulsadores INPUT_PULLUP
// -----------------------------------------------------------------------------
struct Boton {
  uint8_t pin;
  bool lecturaAnterior;
  bool estadoEstable;
  uint32_t ultimoCambioMs;

  void iniciar(uint8_t p) {
    pin = p;
    pinMode(pin, INPUT_PULLUP);
    lecturaAnterior = HIGH;
    estadoEstable = HIGH;
    ultimoCambioMs = 0;
  }

  // Devuelve true una sola vez por cada pulsación limpia (flanco de bajada)
  bool fuePresionado(uint32_t ahora) {
    bool lectura = digitalRead(pin);
    if (lectura != lecturaAnterior) {
      ultimoCambioMs = ahora;
      lecturaAnterior = lectura;
    }

    if ((ahora - ultimoCambioMs) >= DEBOUNCE_MS && lectura != estadoEstable) {
      estadoEstable = lectura;
      if (estadoEstable == LOW) {
        return true;
      }
    }
    return false;
  }
};

// -----------------------------------------------------------------------------
// Patrones de pitidos no bloqueantes para buzzer activo
// -----------------------------------------------------------------------------
struct BuzzerCtrl {
  uint8_t pin;
  uint8_t pitidosRestantes;
  bool sonando;
  uint16_t duracionOnMs;
  uint16_t duracionOffMs;
  uint32_t marcaMs;

  void iniciar(uint8_t p) {
    pin = p;
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    pitidosRestantes = 0;
    sonando = false;
    duracionOnMs = 0;
    duracionOffMs = 0;
    marcaMs = 0;
  }

  void emitir(uint8_t cantidad, uint16_t onMs, uint16_t offMs, uint32_t ahora) {
    if (cantidad == 0) return;
    pitidosRestantes = cantidad;
    duracionOnMs = onMs;
    duracionOffMs = offMs;
    sonando = true;
    marcaMs = ahora;
    digitalWrite(pin, HIGH);
  }

  void detener() {
    pitidosRestantes = 0;
    sonando = false;
    digitalWrite(pin, LOW);
  }

  void actualizar(uint32_t ahora) {
    if (pitidosRestantes == 0) return;

    if (sonando) {
      if ((ahora - marcaMs) >= duracionOnMs) {
        digitalWrite(pin, LOW);
        sonando = false;
        marcaMs = ahora;
        pitidosRestantes--;
      }
    } else {
      if ((ahora - marcaMs) >= duracionOffMs) {
        digitalWrite(pin, HIGH);
        sonando = true;
        marcaMs = ahora;
      }
    }
  }
};

// -----------------------------------------------------------------------------
// Objetos de hardware y variables globales de estado
// -----------------------------------------------------------------------------
TM1637Display display(PIN_TM_CLK, PIN_TM_DIO);
Adafruit_NeoPixel barra(CANT_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);

Boton btnPlay;
Boton btnReset;
BuzzerCtrl buzzer;

Estado estadoActual    = Estado::REPOSO;
Estado estadoPrePausa  = Estado::ENFOQUE;
bool alarmaDeEnfoque   = true;

uint8_t idxPreset         = 0;
uint16_t duracionTotalSeg = PRESETS[0].enfoqueSeg;
uint16_t segundosRest     = PRESETS[0].enfoqueSeg;
uint16_t pomodorosHoy     = 0;

uint32_t ultimoTickSegMs  = 0;
uint32_t ultimoFrameLedMs = 0;
uint32_t inicioAlarmaMs   = 0;
uint32_t ultimaRafagaMs   = 0;

// -----------------------------------------------------------------------------
// Helpers visuales (Display TM1637 y Barra WS2812B)
// -----------------------------------------------------------------------------
void mostrarTiempo(uint16_t totalSeg, bool dosPuntos) {
  uint16_t minutos  = totalSeg / 60;
  uint16_t segundos = totalSeg % 60;
  uint16_t valor    = minutos * 100 + segundos;
  uint8_t mascara   = dosPuntos ? 0b01000000 : 0x00;
  display.showNumberDecEx(valor, mascara, true);
}

// Genera una onda triangular suave 0..255 a partir de millis() para "respiración"
uint8_t ondaRespiracion(uint32_t ahora, uint16_t periodoMs, uint8_t minimo, uint8_t maximo) {
  uint16_t fase = ahora % periodoMs;
  uint16_t mitad = periodoMs / 2;
  uint16_t nivel = (fase < mitad)
      ? map(fase, 0, mitad, minimo, maximo)
      : map(fase, mitad, periodoMs, maximo, minimo);
  return static_cast<uint8_t>(nivel);
}

void dibujarBarraProgreso(uint16_t restante, uint16_t total, uint8_t r, uint8_t g, uint8_t b, uint32_t ahora) {
  if (total == 0) total = 1;
  uint16_t transcurrido = (total >= restante) ? (total - restante) : 0;

  // Escalamos progreso a 0..CANT_LEDS
  uint8_t ledsCompletos = static_cast<uint8_t>((static_cast<uint32_t>(transcurrido) * CANT_LEDS) / total);
  uint8_t pulso = ondaRespiracion(ahora, 1200, 35, 255);

  barra.clear();
  for (uint8_t i = 0; i < CANT_LEDS; i++) {
    if (i < ledsCompletos) {
      barra.setPixelColor(i, barra.Color(r, g, b));
    } else if (i == ledsCompletos) {
      // El LED en curso respira suavemente para mostrar que el tiempo corre
      barra.setPixelColor(
        i,
        barra.Color(
          static_cast<uint8_t>((static_cast<uint16_t>(r) * pulso) / 255),
          static_cast<uint8_t>((static_cast<uint16_t>(g) * pulso) / 255),
          static_cast<uint8_t>((static_cast<uint16_t>(b) * pulso) / 255)
        )
      );
    }
  }
  barra.show();
}

void actualizarLeds(uint32_t ahora) {
  // Refresco ~30 FPS para animaciones suaves sin saturar el loop
  if ((ahora - ultimoFrameLedMs) < 33) return;
  ultimoFrameLedMs = ahora;

  switch (estadoActual) {
    case Estado::REPOSO: {
      // Respiración celeste tranquila (Desk Buddy esperando)
      uint8_t intensidad = ondaRespiracion(ahora, 3200, 15, 160);
      barra.clear();
      // Los 4 LEDs centrales respiran como "ojos / pecho" del compañero
      for (uint8_t i = 2; i <= 5; i++) {
        barra.setPixelColor(i, barra.Color(0, intensidad / 2, intensidad));
      }
      barra.show();
      break;
    }

    case Estado::ENFOQUE:
      // Progreso en naranja/rojo cálido
      dibujarBarraProgreso(segundosRest, duracionTotalSeg, 255, 70, 0, ahora);
      break;

    case Estado::DESCANSO:
      // Progreso en verde/turquesa relajante
      dibujarBarraProgreso(segundosRest, duracionTotalSeg, 0, 210, 90, ahora);
      break;

    case Estado::PAUSA: {
      // Ámbar suave en los extremos
      uint8_t pulso = ondaRespiracion(ahora, 1800, 20, 140);
      barra.clear();
      barra.setPixelColor(0, barra.Color(pulso, pulso / 2, 0));
      barra.setPixelColor(CANT_LEDS - 1, barra.Color(pulso, pulso / 2, 0));
      barra.show();
      break;
    }

    case Estado::ALARMA: {
      // Destello celebratorio verde (fin de enfoque) o celeste (fin de descanso)
      bool encendido = ((ahora / 300) % 2) == 0;
      barra.clear();
      if (encendido) {
        uint32_t color = alarmaDeEnfoque ? barra.Color(0, 255, 80) : barra.Color(0, 180, 255);
        for (uint8_t i = 0; i < CANT_LEDS; i++) {
          barra.setPixelColor(i, color);
        }
      }
      barra.show();
      break;
    }
  }
}

// -----------------------------------------------------------------------------
// Transiciones de estado y acciones
// -----------------------------------------------------------------------------
void imprimirEstado() {
  Serial.print(F("[DeskBuddy] Preset: "));
  Serial.print(PRESETS[idxPreset].nombre);
  Serial.print(F(" | Restante: "));
  Serial.print(segundosRest / 60);
  Serial.print(F(":"));
  if ((segundosRest % 60) < 10) Serial.print('0');
  Serial.print(segundosRest % 60);
  Serial.print(F(" | Pomodoros hoy: "));
  Serial.println(pomodorosHoy);
}

void irAReposo(uint32_t ahora) {
  estadoActual = Estado::REPOSO;
  duracionTotalSeg = PRESETS[idxPreset].enfoqueSeg;
  segundosRest = duracionTotalSeg;
  buzzer.detener();
  mostrarTiempo(segundosRest, true);
  Serial.print(F("-> REPOSO ("));
  Serial.print(PRESETS[idxPreset].nombre);
  Serial.println(F(")"));
  (void)ahora;
}

void iniciarEnfoque(uint32_t ahora) {
  estadoActual = Estado::ENFOQUE;
  duracionTotalSeg = PRESETS[idxPreset].enfoqueSeg;
  segundosRest = duracionTotalSeg;
  ultimoTickSegMs = ahora;
  buzzer.emitir(1, 90, 60, ahora);
  mostrarTiempo(segundosRest, true);
  Serial.println(F("-> ENFOQUE iniciado"));
}

void iniciarDescanso(uint32_t ahora) {
  estadoActual = Estado::DESCANSO;
  duracionTotalSeg = PRESETS[idxPreset].descansoSeg;
  segundosRest = duracionTotalSeg;
  ultimoTickSegMs = ahora;
  buzzer.emitir(2, 70, 70, ahora);
  mostrarTiempo(segundosRest, true);
  Serial.println(F("-> DESCANSO iniciado"));
}

void entrarEnAlarma(bool veniaDeEnfoque, uint32_t ahora) {
  estadoActual = Estado::ALARMA;
  alarmaDeEnfoque = veniaDeEnfoque;
  inicioAlarmaMs = ahora;
  ultimaRafagaMs = ahora;

  if (veniaDeEnfoque) {
    pomodorosHoy++;
    buzzer.emitir(3, 120, 90, ahora);
    Serial.print(F("-> POMODORO COMPLETADO! Total hoy: "));
    Serial.println(pomodorosHoy);
  } else {
    buzzer.emitir(2, 140, 100, ahora);
    Serial.println(F("-> DESCANSO TERMINADO!"));
  }
  display.setSegments(SEG_DONE);
}

void accionPlayPausa(uint32_t ahora) {
  switch (estadoActual) {
    case Estado::REPOSO:
      iniciarEnfoque(ahora);
      break;

    case Estado::ENFOQUE:
    case Estado::DESCANSO:
      estadoPrePausa = estadoActual;
      estadoActual = Estado::PAUSA;
      buzzer.emitir(1, 60, 50, ahora);
      display.setSegments(SEG_PAUS);
      Serial.println(F("-> PAUSA"));
      break;

    case Estado::PAUSA:
      estadoActual = estadoPrePausa;
      ultimoTickSegMs = ahora;
      buzzer.emitir(1, 80, 50, ahora);
      mostrarTiempo(segundosRest, true);
      Serial.println(F("-> REANUDADO"));
      break;

    case Estado::ALARMA:
      buzzer.detener();
      if (alarmaDeEnfoque) {
        iniciarDescanso(ahora);
      } else {
        irAReposo(ahora);
      }
      break;
  }
}

void accionResetPreset(uint32_t ahora) {
  if (estadoActual == Estado::REPOSO) {
    idxPreset = (idxPreset + 1) % CANT_PRESETS;
    duracionTotalSeg = PRESETS[idxPreset].enfoqueSeg;
    segundosRest = duracionTotalSeg;
    mostrarTiempo(segundosRest, true);
    buzzer.emitir(1, 45, 40, ahora);
    Serial.print(F("-> Preset cambiado a: "));
    Serial.println(PRESETS[idxPreset].nombre);
  } else {
    irAReposo(ahora);
    buzzer.emitir(1, 120, 50, ahora);
  }
}

void revisarSerial(uint32_t ahora) {
  while (Serial.available() > 0) {
    char cmd = static_cast<char>(Serial.read());
    if (cmd == 'p' || cmd == 'P') {
      accionPlayPausa(ahora);
    } else if (cmd == 'r' || cmd == 'R') {
      accionResetPreset(ahora);
    } else if (cmd == 's' || cmd == 'S') {
      imprimirEstado();
    }
  }
}

// -----------------------------------------------------------------------------
// Saludo inicial del Desk Buddy (único lugar donde usamos delay corto)
// -----------------------------------------------------------------------------
void animacionSaludo() {
  display.setSegments(SEG_HI);
  digitalWrite(PIN_BUZZER, HIGH);
  delay(70);
  digitalWrite(PIN_BUZZER, LOW);
  delay(70);
  digitalWrite(PIN_BUZZER, HIGH);
  delay(90);
  digitalWrite(PIN_BUZZER, LOW);

  for (uint8_t i = 0; i < CANT_LEDS; i++) {
    barra.clear();
    barra.setPixelColor(i, barra.Color(0, 180, 255));
    barra.show();
    delay(60);
  }
  barra.clear();
  barra.show();
}

// -----------------------------------------------------------------------------
// setup() y loop()
// -----------------------------------------------------------------------------
void setup() {
  Serial.begin(VELOCIDAD_SERIAL);

  btnPlay.iniciar(PIN_BTN_PLAY);
  btnReset.iniciar(PIN_BTN_RESET);
  buzzer.iniciar(PIN_BUZZER);

  display.setBrightness(BRILLO_DISPLAY);
  barra.begin();
  barra.setBrightness(BRILLO_LEDS);
  barra.clear();
  barra.show();

  Serial.println(F("========================================"));
  Serial.println(F("Desk Buddy v1 iniciado"));
  Serial.println(F("Comandos Serial: [p]=Play/Pausa [r]=Reset/Preset [s]=Estado"));
  Serial.println(F("========================================"));

  animacionSaludo();
  irAReposo(millis());
}

void loop() {
  uint32_t ahora = millis();

  // 1. Leer entradas físicas y Monitor Serie
  if (btnPlay.fuePresionado(ahora)) {
    accionPlayPausa(ahora);
  }
  if (btnReset.fuePresionado(ahora)) {
    accionResetPreset(ahora);
  }
  revisarSerial(ahora);

  // 2. Actualizar temporizador y lógica del estado activo
  if (estadoActual == Estado::ENFOQUE || estadoActual == Estado::DESCANSO) {
    uint32_t transcurrido = ahora - ultimoTickSegMs;

    // Parpadeo de los dos puntos ":" cada 500 ms
    static bool colonPrevio = true;
    bool colonActual = (transcurrido < 500);
    if (colonActual != colonPrevio) {
      colonPrevio = colonActual;
      mostrarTiempo(segundosRest, colonActual);
    }

    // Descuento exacto de 1 segundo
    if (transcurrido >= 1000) {
      ultimoTickSegMs += 1000;
      if (segundosRest > 0) {
        segundosRest--;
        mostrarTiempo(segundosRest, true);
        colonPrevio = true;
      }
      if (segundosRest == 0) {
        entrarEnAlarma(estadoActual == Estado::ENFOQUE, ahora);
      }
    }
  } else if (estadoActual == Estado::PAUSA) {
    // Alterna "PAUS" y el tiempo congelado cada 1.5 s
    static bool mostrandoPalabra = false;
    bool deberiaMostrarPalabra = ((ahora / 1500) % 2) == 0;
    if (deberiaMostrarPalabra != mostrandoPalabra) {
      mostrandoPalabra = deberiaMostrarPalabra;
      if (mostrandoPalabra) {
        display.setSegments(SEG_PAUS);
      } else {
        mostrarTiempo(segundosRest, true);
      }
    }
  } else if (estadoActual == Estado::ALARMA) {
    // Repite ráfaga de pitidos cada 2.5 s durante los primeros 15 s
    if ((ahora - inicioAlarmaMs) < AUTO_MUTE_MS && (ahora - ultimaRafagaMs) >= 2500) {
      ultimaRafagaMs = ahora;
      buzzer.emitir(alarmaDeEnfoque ? 3 : 2, 110, 85, ahora);
    }
  }

  // 3. Actualizar salidas no bloqueantes
  buzzer.actualizar(ahora);
  actualizarLeds(ahora);
}
