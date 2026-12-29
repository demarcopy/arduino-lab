---
tipo: componente
subtipo: pasivo
polaridad: no
voltaje: "Hasta 250V (típico 1/4W de película de carbón)"
potencia_tipica: "0.25W (1/4W)"
tags:
  - componente
  - pasivo
  - proteccion
  - electronica-basica
---

# Resistencia

![[comp-resistencia.svg|600]]

Una **resistencia** (o resistor) es un componente pasivo **sin polaridad** que se opone al paso de la corriente eléctrica. Se mide en **ohmios ($\Omega$)** y se rige por la Ley de Ohm:

$$V = I \cdot R \qquad P = V \cdot I = I^2 \cdot R$$

## Usos más frecuentes en Arduino
1. **Limitadora de corriente**: proteger un [[led]] conectado a un pin digital (`220 Ω` a `330 Ω`).
2. **Pull-up / Pull-down**: fijar un estado lógico estable (`HIGH` o `LOW`) en pulsadores y sensores digitales para evitar lecturas flotantes (`10 kΩ`). *(Nota: Arduino incluye pull-up internas activables con `INPUT_PULLUP`)*.
3. **Divisor de tensión**: reducir un voltaje (por ejemplo, de `5 V` a `3.3 V` para sensores que no toleran 5 V) o leer sensores resistivos como LDR y termistores.

## Valores recomendados para tener a mano
- **220 Ω / 330 Ω**: limitadoras para LEDs en 5 V.
- **1 kΩ**: protección general, base de transistores BJT.
- **4.7 kΩ**: pull-up para bus I2C o sensores 1-Wire (como DS18B20).
- **10 kΩ**: pull-up / pull-down para botones y divisores con LDR.

## Código de colores (4 bandas)
Se lee empezando por el extremo opuesto a la banda dorada/plateada (tolerancia):
- **Banda 1**: primer dígito.
- **Banda 2**: segundo dígito.
- **Banda 3**: multiplicador ($\times 10^n$).
- **Banda 4**: tolerancia (Dorado = ±5 %, Plateado = ±10 %).

| Color | Dígito | Multiplicador |
| :--- | :---: | :---: |
| Negro | 0 | $\times 1$ |
| Marrón | 1 | $\times 10$ |
| Rojo | 2 | $\times 100$ |
| Naranja | 3 | $\times 1\text{ k}$ |
| Amarillo | 4 | $\times 10\text{ k}$ |
| Verde | 5 | $\times 100\text{ k}$ |
| Azul | 6 | $\times 1\text{ M}$ |
| Violeta | 7 | $\times 10\text{ M}$ |
| Gris | 8 | — |
| Blanco | 9 | — |

**Ejemplos rápidos:**
- `220 Ω`: Rojo – Rojo – Marrón – Dorado
- `1 kΩ`: Marrón – Negro – Rojo – Dorado
- `10 kΩ`: Marrón – Negro – Naranja – Dorado

> [!tip] Consejo práctico
> Si dudás del valor por los colores (o hay poca luz), medila siempre con el multímetro en escala de ohmios ($\Omega$) **antes** de conectarla al circuito.

## Relacionados
- [[led]]
- [[00-Inicio]]
