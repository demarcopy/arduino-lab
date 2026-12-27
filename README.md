# arduino-lab

Espacio de trabajo (*workbench*) local para programar y experimentar con **Arduino**, integrado con un **Vault de Obsidian** para documentar teoría, fichas de componentes y bitácoras de práctica en electrónica y sistemas embebidos.

Pensado para trabajar cómodamente en **Windows** usando **VS Code**, **PowerShell**, **Arduino IDE / PlatformIO** y **Obsidian**, manteniendo todo versionado en un único repositorio Git.

---

## Estructura del repositorio

```text
arduino-lab/
├── docs/                          # Vault de Obsidian (conocimiento y bitácoras)
│   ├── 00-Inicio.md               # MOC (Map of Content) / índice principal
│   ├── 01-conceptos/              # Apuntes teóricos de electrónica y C/C++
│   ├── 02-componentes/            # Una ficha por componente (YAML frontmatter)
│   │   ├── led.md
│   │   └── resistencia.md
│   ├── 03-experimentos/           # Documentación detallada de cada práctica
│   ├── assets/                    # Fotos de protoboard, diagramas y esquemáticos
│   └── templates/                 # Plantillas de Obsidian
│       └── experimento-template.md
├── sketches/                      # Código fuente de Arduino organizado por tema
│   ├── 01-basicos/
│   │   └── blink-test/
│   │       └── blink-test.ino
│   ├── 02-sensores/
│   ├── 03-actuadores/
│   └── 04-proyectos/
├── lib/                           # Librerías propias o módulos C/C++ reutilizables
├── cheatsheets/                   # Referencias rápidas de sintaxis y conceptos
│   └── fundamentos-c-arduino.md
├── bitacora.md                    # Registro cronológico resumido de experimentos
├── .gitignore                     # Reglas para Arduino, C++, PlatformIO, VS Code, Windows y Obsidian
└── README.md
```

---

## Cómo abrir y configurar Obsidian

Tenés dos formas de abrir este repositorio en Obsidian. La recomendada para mantener la vista limpia es **abrir `docs/` como Vault**:

1. Abrí **Obsidian** → **Abrir carpeta como bóveda** (*Open folder as vault*).
2. Seleccioná la carpeta `arduino-lab/docs`.
3. Abrí **Configuración (⚙️)**:
   - **Plugins principales → Plantillas (*Templates*)**:
     - Activá el plugin si no lo está.
     - En **Ubicación de la carpeta de plantillas** (*Template folder location*), configurá `templates` (corresponde a `docs/templates`).
     - Formato de fecha sugerido: `YYYY-MM-DD`.
   - **Archivos y enlaces (*Files and links*)**:
     - En **Ubicación por defecto para nuevos archivos adjuntos** (*Default location for new attachments*), elegí **En la carpeta especificada a continuación** y configurá `assets` (corresponde a `docs/assets`).
4. Empezá navegando desde `00-Inicio.md`.

> **Nota:** Si preferís abrir la raíz completa (`arduino-lab/`) como Vault para ver también `README.md`, `bitacora.md` y `cheatsheets/` dentro de Obsidian, usá `docs/templates` como carpeta de plantillas y `docs/assets` como carpeta de adjuntos. El `.gitignore` ya contempla ambos casos (`**/.obsidian/...`).

---

## Cómo agregar un nuevo experimento

Seguí este flujo corto para que el código y la documentación crezcan juntos:

1. **Creá el sketch** en la carpeta correspondiente dentro de `sketches/`, respetando que la carpeta y el `.ino` tengan exactamente el mismo nombre:
   - Ejemplo: `sketches/01-basicos/boton-led/boton-led.ino`
2. **Creá la nota del experimento** en `docs/03-experimentos/`:
   - Ejemplo: `docs/03-experimentos/01-boton-led.md`
   - Desde Obsidian, abrí la paleta de comandos (`Ctrl + P`) → **Plantillas: Insertar plantilla** → elegí `experimento-template`.
3. **Agregá evidencia visual**: pegá fotos de tu protoboard o esquemáticos en Obsidian (se guardarán automáticamente en `docs/assets/`).
4. **Actualizá las fichas** en `docs/02-componentes/` si usaste un componente nuevo y enlazalo con `[[nombre-componente]]`.
5. **Registrá la entrada** en la tabla de `bitacora.md`.
6. **Guardá el avance en Git** desde PowerShell:
   ```powershell
   git status
   git add .
   git commit -m "feat(experimento): agregar practica boton-led"
   ```

---

## Roadmap de aprendizaje

### Etapa 1: Fundamentos y entorno
- [ ] Verificar compilación y carga del sketch `blink-test` en la placa
- [ ] Usar el Monitor Serie (`Serial.begin` / `Serial.println`) para depuración
- [ ] Armar primer circuito en protoboard: LED externo + resistencia limitadora (Ley de Ohm)
- [ ] Entender entradas digitales con pulsador (`INPUT` vs `INPUT_PULLUP`) y rebote (*debounce*)

### Etapa 2: Señales analógicas y PWM
- [ ] Leer un potenciómetro con `analogRead()` y convertir lectura a voltaje
- [ ] Controlar brillo de un LED con `analogWrite()` (PWM)
- [ ] Armar divisor de tensión y leer una fotoresistencia (LDR)

### Etapa 3: Tiempo sin bloqueo y arquitectura de firmware
- [ ] Reemplazar `delay()` por temporización no bloqueante con `millis()`
- [ ] Implementar una máquina de estados finitos simple (ej. semáforo con botón peatonal)
- [ ] Crear el primer módulo reutilizable en `lib/` (archivos `.h` y `.cpp`)

### Etapa 4: Sensores, actuadores y protocolos
- [ ] Leer sensor de temperatura/humedad (DHT11/DHT22 o DS18B20) o ultrasonido (HC-SR04)
- [ ] Controlar un servomotor o un motor DC mediante transistor / puente H (nunca directo al pin)
- [ ] Conectar un dispositivo por **I2C** (ej. pantalla OLED SSD1306 o LCD con adaptador I2C)
- [ ] Entender bases de **SPI** y **UART**

### Etapa 5: Proyecto integrador
- [ ] Diseñar, cablear, programar y documentar un proyecto completo en `sketches/04-proyectos/`
