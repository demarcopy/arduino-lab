---
tipo: componente
subtipo: optoelectronica
polaridad: si
voltaje: "1.8V - 3.3V (caída directa Vf según color)"
corriente_nominal: "10mA - 20mA"
tags:
  - componente
  - salida
  - digital
  - optoelectronica
---

# LED (Diodo Emisor de Luz)

![[comp-led.svg|600]]

Un **LED** (*Light Emitting Diode*) es un semiconductor que emite luz cuando circula corriente eléctrica a través de él en sentido directo. **Siempre requiere una [[resistencia]] en serie** para limitar la corriente; de lo contrario, puede quemarse el LED o dañar el pin del microcontrolador.

## Polaridad e identificación
- **Ánodo (`+`)**: pata más **larga**. Se conecta hacia el lado positivo (ej. pin digital de Arduino o `5V`).
- **Cátodo (`-`)**: pata más **corta**, lado con el **borde plano** en el encapsulado y placa interna más grande. Se conecta hacia `GND`.

## Caída de tensión típica ($V_f$)

| Color | $V_f$ aproximada | Corriente típica ($I_f$) |
| :--- | :---: | :---: |
| Rojo | 1.8 V – 2.0 V | 15 mA – 20 mA |
| Amarillo / Ámbar | 2.0 V – 2.2 V | 15 mA – 20 mA |
| Verde | 2.0 V – 2.4 V | 15 mA – 20 mA |
| Azul / Blanco | 3.0 V – 3.3 V | 15 mA – 20 mA |

## Cálculo de la resistencia limitadora
Aplicando la Ley de Ohm:

$$R = \frac{V_{cc} - V_f}{I_f}$$

**Ejemplo con Arduino Uno ($V_{cc} = 5\text{ V}$) y LED rojo ($V_f = 2\text{ V}$, $I_f = 15\text{ mA} = 0.015\text{ A}$):**

$$R = \frac{5\text{ V} - 2\text{ V}}{0.015\text{ A}} = 200\,\Omega$$

Valor comercial recomendado: **220 Ω** o **330 Ω** (la corriente queda entre ~9 mA y ~14 mA, brillo excelente y margen seguro para el pin del microcontrolador).

## Límites importantes en Arduino (AVR: Uno / Nano)
- Corriente recomendada por pin digital: **máximo 20 mA** (límite absoluto 40 mA).
- Para controlar múltiples LEDs o tiras de LED, usar un transistor o MOSFET como etapa de potencia.

## Errores comunes
- Conectarlo al revés (no enciende, pero a 5 V normalmente no se quema).
- Omitir la resistencia limitadora en serie.
- Confundir el LED integrado en placa (`LED_BUILTIN`, pin 13 en Uno/Nano) con un LED externo.

## Relacionados
- [[resistencia]]
- [[00-Inicio]]
