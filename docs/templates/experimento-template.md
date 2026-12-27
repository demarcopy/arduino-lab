---
fecha: "{{date:YYYY-MM-DD}}"
estado: en-progreso
placa: Arduino Uno
sketch: "sketches/01-basicos/nombre-del-sketch/nombre-del-sketch.ino"
componentes:
  - "[[led]]"
  - "[[resistencia]]"
tags:
  - experimento
  - arduino
---

# {{title}}

## Objetivo
Describí en 1 o 2 frases qué querés probar, medir o aprender con este experimento.

## Materiales y componentes
- Placa: Arduino Uno / Nano
- [[led]] (ej. rojo 5 mm)
- [[resistencia]] (ej. 220 Ω)
- Protoboard y cables jumper

## Conexiones y esquemático
Detallá el pinout utilizado para poder reconstruir el circuito fácilmente:

| Pin Arduino | Componente / Señal | Notas |
| :--- | :--- | :--- |
| `D13` | Ánodo del LED (vía R 220 Ω) | Salida digital |
| `GND` | Cátodo del LED | Referencia común |

<!-- Pegá fotos de tu protoboard o capturas de esquemáticos en docs/assets/ y enlazalas así: -->
<!-- ![[foto-protoboard.jpg]] -->

## Código de referencia
- Archivo del proyecto: `sketches/...`

```cpp
// Pegá aquí el fragmento clave del código o la lógica principal que quieras recordar.
```

## Qué aprendí
- Concepto clave 1
- Concepto clave 2

## Errores comunes y troubleshooting
- **Problema**: qué falló durante la prueba (ej. LED no encendía / puerto COM ocupado).
- **Causa**: por qué ocurrió (ej. LED invertido / Monitor Serie abierto en otra ventana).
- **Solución**: cómo lo resolviste.

## Próximos pasos
- [ ] Idea para extender o mejorar este experimento
