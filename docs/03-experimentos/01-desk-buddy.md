---
fecha: "2026-12-30"
estado: en-progreso
placa: Arduino Uno R3
sketch: "sketches/04-proyectos/desk-buddy-v1/desk-buddy-v1.ino"
componentes:
  - "[[arduino-uno]]"
  - "[[display-tm1637]]"
  - "[[tira-ws2812b]]"
  - "[[buzzer]]"
  - "[[pulsador]]"
  - "[[sensor-ir-obstaculos]]"
  - "[[potenciometro]]"
  - "[[resistencia]]"
tags:
  - experimento
  - proyecto
  - desk-buddy
  - arduino
  - maquina-de-estados
---

# 01 — Desk Buddy (Compañero de Escritorio)

> [!tip] Guía visual interactiva (abrir en el navegador)
> Abrí `docs/guias/desk-buddy-guia.html` en tu navegador (doble clic desde el Explorador de Windows) para ver el **diagrama interactivo de cableado paso a paso**, el **checklist con progreso guardado** y un **simulador en vivo** del Desk Buddy.

## Objetivo
Construir un **Desk Buddy** modular para el escritorio usando el inventario actual de `arduino-lab`, evolucionándolo por etapas sin recablear todo en cada versión:
1. **v1 (Base):** Temporizador Pomodoro con barra de progreso RGB, display `MM:SS`, avisos sonoros tipo robot y animaciones de estado ("respiración").
2. **v2 (Gestos sin contacto):** Sumar el [[sensor-ir-obstaculos|Sensor IR (FC-51)]] para silenciar alarmas (*snooze*), saludar al pasar la mano o alternar acciones sin tocar botones.
3. **v3 (Luz de escritorio inteligente):** Sumar la **LDR GL5528** y el [[potenciometro]] para encender una luz ambiental cálida automáticamente cuando oscurece y regular su brillo con la perilla.

---

## Plan por etapas

| Etapa | Estado | Módulos nuevos | Qué agrega |
| :---: | :---: | :--- | :--- |
| **v0** | Pendiente | Solo placa | Verificar carga y Monitor Serie con `01-basicos/blink-test` |
| **v1** | **En progreso** | `TM1637` + `WS2812B` + `Buzzer` + 2 `Pulsadores` | Pomodoro (`25/15/5 min` + modo demo `10 s`), barra de progreso, respiración en reposo, alarmas no bloqueantes y control por Serial |
| **v2** | Pendiente | `Sensor IR (FC-51)` | Pasar la mano para silenciar alarma, iniciar descanso o recibir saludo (`HI` + animación) |
| **v3** | Pendiente | `LDR GL5528` + `Potenciómetro` + 3er `Pulsador` | Modo luz de escritorio automática al oscurecer + brillo regulable por potenciómetro + selector de modo |

---

## Mapa de pines unificado (Arduino Uno R3)

> [!tip] Pinout fijo para las 3 etapas
> Los pines están reservados desde el inicio para que puedas pasar de **v1 → v2 → v3** simplemente sumando cables sin desarmar lo anterior.

| Pin Arduino | Componente / Señal | Etapa | Notas |
| :---: | :--- | :---: | :--- |
| `5V` | Riel `+` de la [[protoboard]] | v1 | Ojo: la MP-830A tiene los rieles partidos en la fila 30 |
| `GND` | Riel `-` de la [[protoboard]] | v1 | Tierra común para todos los módulos |
| `D2` | [[pulsador\|Pulsador 1 (`PLAY/PAUSA`)]] | v1 | `INPUT_PULLUP` — otra pata a `GND` |
| `D3` | [[pulsador\|Pulsador 2 (`RESET/PRESET`)]] | v1 | `INPUT_PULLUP` — otra pata a `GND` |
| `D4` | [[display-tm1637\|Display TM1637 (`CLK`)]] | v1 | Reloj del display |
| `D5` | [[display-tm1637\|Display TM1637 (`DIO`)]] | v1 | Datos del display |
| `D6` | [[tira-ws2812b\|Barra WS2812B (`DIN`)]] | v1 | **En serie con [[resistencia]] de `330 Ω`** |
| `D8` | [[buzzer\|Buzzer activo KY-012 (`S`)]] | v1 | Pin `-` a `GND` (el pin central suele quedar libre o a `5V` según revisión) |
| `D9` | [[sensor-ir-obstaculos\|Sensor IR (`OUT`)]] | v2 | Activo en `LOW` al acercar la mano |
| `D7` | [[pulsador\|Pulsador 3 (`MODO`)]] | v3 | `INPUT_PULLUP` — cambia entre Pomodoro / Luz / Info |
| `A0` | [[potenciometro\|Potenciómetro (cursor central)]] | v3 | Extremos a `5V` y `GND` — brillo o ajuste de minutos |
| `A1` | Fotoresistencia **LDR GL5528** (divisor) | v3 | `5V` → LDR → `A1` → R fija (`10 kΩ` aprox.) → `GND` |

---

## Chequeos previos antes de energizar (v1)
- [ ] **Librerías instaladas** en Arduino IDE / PlatformIO:
  - `TM1637` (de *Avishay Orpaz*)
  - `Adafruit NeoPixel` (de *Adafruit*)
- [ ] **Barra WS2812B:** verificar si ya tiene pines soldados en el extremo **`DIN / 5V / GND`** (nunca entrar por `DOUT`). En el código el brillo está limitado a `40/255` para cuidar el puerto USB.
- [ ] **Pulsadores de panel `PBS-110`:** si las patas son anchas para la protoboard, conectalos con jumpers o probá primero v1 usando el **Monitor Serie** (`p` = play/pausa, `r` = reset/preset).
- [ ] **Tester `DT9205` (para v3):** medir el potenciómetro y las 2 tiras de resistencias pendientes (`21k`/`14k`) para elegir la mejor resistencia del divisor de la LDR.

---

## Funcionamiento de v1 (`sketches/04-proyectos/desk-buddy-v1/desk-buddy-v1.ino`)

### Estados de la máquina de estados
1. **`REPOSO`:** el display muestra la duración elegida (`25:00`, `15:00`, `05:00` o `00:10` de prueba) y la barra `WS2812B` hace una animación suave de respiración celeste.
   - `PLAY` (`D2` o tecla `p` en Serial): inicia `ENFOQUE`.
   - `RESET` (`D3` o tecla `r` en Serial): cambia el preset de duración.
2. **`ENFOQUE`:** cuenta regresiva `MM:SS` con los dos puntos `:` parpadeando. La barra LED se llena de izquierda a derecha en tono naranja/rojo cálido según el avance.
   - `PLAY`: pasa a `PAUSA`.
   - `RESET`: cancela y vuelve a `REPOSO`.
3. **`PAUSA`:** alterna en el display entre `PAUS` y el tiempo restante; la barra queda en ámbar suave.
   - `PLAY`: reanuda el estado anterior (`ENFOQUE` o `DESCANSO`).
   - `RESET`: vuelve a `REPOSO`.
4. **`ALARMA`:** suena un patrón de 3 pitidos cortos cada 2 segundos (auto-silencia el buzzer a los 15 s para no molestar) y la barra destella en verde (fin de enfoque) o celeste (fin de descanso), mostrando `dOnE`.
   - `PLAY`: si terminó un enfoque, inicia `DESCANSO` (`05:00`, o `00:05` en modo prueba); si terminó un descanso, vuelve a `REPOSO`.
   - `RESET`: vuelve a `REPOSO`.
5. **`DESCANSO`:** cuenta regresiva con la barra en verde/turquesa relajante.

---

## Notas de pruebas y troubleshooting
*(Completar al armar en protoboard)*
- **Prueba 1 (v1):**
- **Problemas encontrados:**

## Próximos pasos
- [ ] Correr `blink-test` y confirmar puerto COM de la placa.
- [ ] Armar y probar **Desk Buddy v1** en modo demo (`00:10`).
- [ ] Sumar **v2** (Sensor IR `FC-51` en `D9` para gestos sin contacto).
- [ ] Sumar **v3** (LDR `GL5528` en `A1` + Potenciómetro en `A0` + botón `MODO` en `D7`).
