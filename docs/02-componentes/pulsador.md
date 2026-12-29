---
tipo: componente
subtipo: entrada-digital
polaridad: no
voltaje: "3.3V - 5V (lógica digital)"
corriente_nominal: "< 1mA (señal lógica)"
aliases:
  - botón
  - push button
  - tactile switch
tags:
  - componente
  - entrada
  - digital
  - interfaz
---

# Pulsador (Push Button)

![[comp-pulsador.svg|600]]

Un **pulsador táctil** (*tactile switch*) es un interruptor momentáneo **normalmente abierto (NA)**: solo cierra el circuito mientras lo mantenés presionado. No tiene polaridad.

## Pinout (pulsador clásico de 4 patas)

Las 4 patas están conectadas internamente de a pares:
- Las patas que apuntan en la **misma dirección** (salen por el mismo borde) suelen estar unidas internamente; al presionar se unen ambos pares.
- En la [[protoboard]], montalo **cruzando el canal central** para evitar cortocircuitos accidentales.

> [!tip] Regla práctica infalible
> Si dudás qué patas están unidas internamente, conectá siempre **dos patas en diagonal opuesta**. Así el botón funciona independientemente de cómo lo gires.

## Cómo conectarlo a Arduino

### Opción 1: `INPUT_PULLUP` (recomendada)
Usa la [[resistencia]] pull-up interna del microcontrolador (~20 kΩ – 50 kΩ). No necesita componentes externos:
- Una pata del pulsador → Pin digital (ej. `D2`).
- Pata opuesta en diagonal → `GND`.
- **Lógica invertida:** suelto = `HIGH`, presionado = `LOW`.

### Opción 2: Pull-down externa
- Una pata → `5V`.
- Otra pata → Pin digital **y** una [[resistencia]] de `10 kΩ` hacia `GND`.
- **Lógica directa:** suelto = `LOW`, presionado = `HIGH`.

```cpp
constexpr uint8_t PIN_BOTON = 2;

void setup() {
  pinMode(PIN_BOTON, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  // Con INPUT_PULLUP, LOW significa presionado
  if (digitalRead(PIN_BOTON) == LOW) {
    Serial.println(F("Botón presionado"));
  }
}
```

## Rebote mecánico (*Debounce*)

Al presionar o soltar un pulsador físico, los contactos metálicos rebotan durante **5 ms a 30 ms**, generando múltiples pulsos falsos. Si necesitás contar pulsaciones exactas o alternar el estado de un [[led]], filtrá el rebote verificando que el estado se mantenga estable ~50 ms usando `millis()`.

> [!warning] Errores comunes
> - **Pin flotante:** usar `pinMode(pin, INPUT)` sin resistencia pull-up ni pull-down hace que el pin lea valores aleatorios (`HIGH`/`LOW`) por ruido eléctrico.
> - **Conectar dos patas del mismo par interno:** queda siempre en cortocircuito como si el botón estuviera presionado todo el tiempo.

## Relacionados
- [[resistencia]]
- [[protoboard]]
- [[led]]
- [[00-Inicio]]
