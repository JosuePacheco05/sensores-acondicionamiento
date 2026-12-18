# Sensores y Acondicionamiento de Señales — 6 prácticas con Arduino

Prácticas de la materia **Sensores y Acondicionamiento de Señales** (Ingeniería Mecatrónica, IPN UPIIH). Cada una toma un sensor distinto, acondiciona su señal y la usa para controlar algo real: una bomba, un motor, una lámpara o una pantalla.

| # | Práctica | Sensor | Qué hace | Placa |
|---|---|---|---|---|
| 1 | [Galga extensiométrica](01-galga-extensiometrica) | Celda de carga + HX711 | Llena un vaso con los mililitros que tecleas, midiendo el peso del líquido | Arduino + teclado 4×4 + LCD I2C, bomba y electroválvula |
| 2 | [Termistor](02-termistor) | NTC | Enciende un ventilador arriba de 30 °C y una lámpara abajo de 20 °C | Arduino + L298N + LCD |
| 3 | [Sensor capacitivo](03-sensor-capacitivo) | LJC18A3 + TCRT5000 | Llena un vaso solo si hay vaso y se detiene al llegar al nivel | Arduino Mega + relevador + bomba |
| 4 | [Sensor inductivo](04-sensor-inductivo) | Inductivo industrial | Invierte el giro de un motor CD cada vez que pasa una pieza metálica | Arduino UNO + L298N (PWM) |
| 5 | [Lectura de control remoto](05-lectura-control-remoto-ir) | Receptor IR VS1838B | Decodifica un control NEC y muestra la tecla en un LCD | Arduino Mega + LCD Keypad Shield |
| 6 | [Transmisión infrarroja](06-transmision-infrarroja) | KY-005 / KY-022 | Manda lo que tecleas de un Arduino a otro por infrarrojo | 2 Arduino Nano, teclado 4×4, LCD I2C |

Cada carpeta tiene el sketch (`.ino`), el reporte en PDF y fotos del montaje.

## Fotos

| Galga: llenado por peso | Termistor | Sensor capacitivo |
|---|---|---|
| ![](01-galga-extensiometrica/img/3.jpg) | ![](02-termistor/img/2.jpg) | ![](03-sensor-capacitivo/img/2.jpg) |

| Sensor inductivo | Control remoto IR | Transmisión IR |
|---|---|---|
| ![](04-sensor-inductivo/img/1.jpg) | ![](05-lectura-control-remoto-ir/img/1.jpg) | ![](06-transmision-infrarroja/img/1.jpg) |

## Lo que se trabajó

- **Acondicionamiento:** amplificación de la celda de carga con HX711 y calibración por peso; divisor de voltaje y curva resistencia–temperatura del NTC.
- **Sensores industriales** de 3 hilos (capacitivo e inductivo) conectados a un microcontrolador de 5 V.
- **Actuadores:** bombas, electroválvula y relevador; motor CD con puente H y PWM.
- **Comunicación infrarroja** con protocolo NEC: lectura, mapeo de códigos y transmisión entre dos placas.
- **Interfaz:** teclado matricial y LCD (paralelo e I2C).

## Cómo cargarlo

Abre el `.ino` en Arduino IDE. Librerías usadas: `HX711`, `LiquidCrystal_I2C`, `Keypad` e `IRremote`, todas desde el Gestor de librerías.

## Autores

Josué Emiliano Pacheco Díaz. En la galga participaron también Edgar Cortés García, Carlos Alberto García Mera y Daniel Zúñiga Barrera; en el termistor, Rodrigo Velasco Salazar.

El proyecto final de esta materia, el minisumo autónomo FERRAS, está en su propio repositorio: [Minizumo-autonomo-](https://github.com/JosuePacheco05/Minizumo-autonomo-).
