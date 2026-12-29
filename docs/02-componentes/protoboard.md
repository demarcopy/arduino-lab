---
tipo: componente
subtipo: prototipado
polaridad: no
voltaje: "Baja tensión DC (3.3V - 12V típico)"
corriente_nominal: "Máximo recomendado ~500mA - 1A"
aliases:
  - breadboard
  - placa de pruebas
tags:
  - componente
  - prototipado
  - herramienta
  - electronica-basica
---

# Protoboard (Breadboard)

![[comp-protoboard.svg|600]]

La **protoboard** es una placa de pruebas con contactos metálicos internos que permite armar, modificar y probar circuitos electrónicos sin necesidad de soldar.

## Cómo está conectada por dentro

| Zona | Orientación de conexión | Uso habitual |
| :--- | :--- | :--- |
| **Rieles laterales (`+` / `-`)** | Continua a lo largo del borde | Distribuir alimentación (`5V` / `3.3V`) y `GND` |
| **Filas centrales (`a–e` y `f–j`)** | Grupos de **5 agujeros** en horizontal | Conectar patas de componentes entre sí |
| **Canal central (*trench*)** | Aislamiento entre lado izquierdo y derecho | Montar chips DIP y [[pulsador\|pulsadores]] de 4 patas |

> [!warning] Trampa clásica de protoboards de 830 puntos
> En muchas protoboards largas, los rieles laterales `+` y `-` están **divididos en dos mitades independientes** a la altura de la fila 30 (se nota porque la línea roja/azul pintada se corta en el medio). Si conectás algo en la mitad inferior y no tiene energía, uní ambas mitades con un cable puente.

## Buenas prácticas de cableado
1. **Usá código de colores consistente:**
   - Rojo → `5V` (o positivo de fuente)
   - Negro o azul → `GND`
   - Otros colores (amarillo, verde, blanco, naranja) → señales digitales y analógicas
2. **Desconectá el USB antes de recablear:** evitás cortocircuitos accidentales mientras movés cables.
3. **Respetá los límites de potencia:** las pinzas internas tienen resistencia de contacto; no pases más de ~500 mA – 1 A por la protoboard (motores de alta corriente o fuentes de potencia se cablean directo por fuera).
4. **No fuerces pines demasiado gruesos:** doblan las láminas internas y dejan el agujero flojo para siempre.

> [!tip] Diagnóstico rápido
> Si un circuito "a veces anda y a veces no" al mover la placa, sospechá de un falso contacto en un cable jumper flojo o una pata de componente mal insertada.

## Relacionados
- [[led]]
- [[resistencia]]
- [[pulsador]]
- [[potenciometro]]
- [[00-Inicio]]
