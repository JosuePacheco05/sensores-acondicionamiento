# Sensores y Acondicionamiento de Señales: 6 prácticas con Arduino

Seis prácticas de la materia, cada una con un sensor distinto cuya señal se acondiciona y se usa para controlar algo: una bomba, un motor, un calefactor o una pantalla. Cada carpeta tiene su sketch, su reporte en PDF y fotos del montaje.

Ingeniería Mecatrónica, IPN UPIIH. En la galga trabajé con Edgar Cortés García, Carlos Alberto García Mera y Daniel Zúñiga Barrera; en el termistor, con Rodrigo Velasco Salazar.

| Galga: llenado por peso | Sensor capacitivo | Transmisión IR |
|---|---|---|
| ![](01-galga-extensiometrica/img/3.jpg) | ![](03-sensor-capacitivo/img/2.jpg) | ![](06-transmision-infrarroja/img/1.jpg) |

## Requisitos

- Arduino IDE
- Bibliotecas, todas desde el gestor de bibliotecas:

| Biblioteca | Práctica |
|---|---|
| **HX711** (bogde) | 1 |
| **LiquidCrystal_I2C** | 1 y 6 |
| **Keypad** (Mark Stanley) | 6 |
| **IRremote** 3.x o más nueva | 5 y 6 |
| LiquidCrystal (ya viene en el IDE) | 5 |

## Prácticas

| # | Carpeta y sketch | Sensor | Qué hace | Placa |
|---|---|---|---|---|
| 1 | `01-galga-extensiometrica/galga_llenado` | Celda de carga + HX711 | Llena un recipiente hasta el peso que tecleas | Arduino Mega |
| 2 | `02-termistor/termistor_control` | LM335 | Ventilador arriba de 40 °C y calefactor abajo de 20 °C | Arduino UNO + L298N |
| 3 | `03-sensor-capacitivo/llenado_vasos` | Capacitivo LJC18A3 + TCRT5000 | Bombea solo si hay vaso y para al llegar al nivel | Arduino Mega + relevador |
| 4 | `04-sensor-inductivo/inversion_giro` | Inductivo industrial | Invierte el giro de un motor cada vez que pasa una pieza metálica | Arduino UNO + L298N |
| 5 | `05-lectura-control-remoto-ir/lectura_ir_lcd` | Receptor IR VS1838B | Decodifica un control NEC y muestra la tecla en el LCD | Arduino Mega + LCD Keypad Shield |
| 6 | `06-transmision-infrarroja/transmisor` y `receptor` | KY-005 / KY-022 | Manda por infrarrojo lo que tecleas de un Arduino a otro | 2 Arduino Nano |

Para cargar cualquiera: abre el `.ino` de su carpeta, elige la placa de la tabla y súbelo. Todas usan el monitor serie a **9600 baudios**, menos el termistor, que usa **2400**.

## Conexiones y uso

### 1. Galga extensiométrica

| Señal | Pin del Mega |
|---|---|
| HX711 DOUT / SCK | A1 / A0 |
| LCD I2C (`0x27`) | SDA 20 / SCL 21 |
| Teclado 4 × 4: filas / columnas | puerto A, PA0–PA3 / PA4–PA7 |
| Bomba o electroválvula (por relevador) | PD2 |

Teclea la meta en kg (`D` es el punto decimal) y confírmala con `#`. `*` borra, `A` hace la tara y `B` reinicia la placa. La salida se corta 25 g antes de la meta. El factor de escala (`set_scale`) es el de nuestra celda; con otra celda hay que calibrarlo con un peso conocido.

### 2. Termistor (LM335)

| Señal | Pin |
|---|---|
| Salida del LM335 | A0 |
| L298N EN / IN1 / IN2 (ventilador) | 2 / 3 / 4 |
| Calefactor (por relevador) | 5 |

Imprime la temperatura cada 900 ms. La conversión es 10 mV por kelvin con referencia de 5 V.

### 3. Sensor capacitivo

| Señal | Pin |
|---|---|
| TCRT5000 (hay vaso) | 9 |
| Sensor capacitivo (nivel alcanzado) | 8 |
| Relevador de la bomba | 7 |

Los dos sensores dan LOW cuando detectan.

### 4. Sensor inductivo

| Señal | Pin |
|---|---|
| Sensor inductivo | 2 |
| L298N IN1 / IN2 / ENA (PWM) | 9 / 10 / 5 |

El sentido cambia en el flanco de subida del sensor; `velocidadPWM` (0 a 255) fija la velocidad.

### 5. Lectura de control remoto

El receptor va en A15 (pin digital 69) y el LCD Keypad Shield se monta directo sobre el Mega. Los dígitos 0 a 9 aparecen como número; cualquier otra tecla, como código en hexadecimal.

### 6. Transmisión infrarroja

| Placa | Señal | Pin |
|---|---|---|
| Transmisor | LED IR KY-005 | 3 |
| Transmisor | Teclado 4 × 4: filas / columnas | 2, 4, 5, 6 / 7, 8, 9, 10 |
| Receptor | Receptor KY-022 | 11 |
| Receptor | LCD I2C (`0x27`) | A4 SDA / A5 SCL |

Cada tecla se manda como comando NEC con dirección `0x00`. Si el LCD no muestra nada, prueba la dirección `0x3F` en `receptor.ino`.

## Estructura

```
01-galga-extensiometrica/    sketch, reporte, caracterización con 50 ml y fotos
02-termistor/                sketch, reporte y fotos
03-sensor-capacitivo/
04-sensor-inductivo/
05-lectura-control-remoto-ir/
06-transmision-infrarroja/   transmisor/ y receptor/
```

El proyecto final de la materia, el minisumo FERRAS, está en su propio repositorio: [Minizumo-autonomo-](https://github.com/JosuePacheco05/Minizumo-autonomo-).
