#include <IRremote.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
const int irPin = 69;  // Pin A15 (digital 69) en Arduino Mega

// Mapeo de códigos IR para un control remoto NEC común (control Toshiba)
const unsigned long irCodes[10] = {
    0x0, // 0
    0x1, // 1
    0x2, // 2
    0x3, // 3
    0x4, // 4
    0x5, // 5
    0x6, // 6
    0x7, // 7
    0x8, // 8
    0x9  // 9
};

void setup() {
    Serial.begin(9600);
    IrReceiver.begin(irPin, ENABLE_LED_FEEDBACK);
    lcd.begin(16, 2);
    lcd.print("Presiona un numero");
}

void loop() {
    if (IrReceiver.decode()) {
        if (IrReceiver.decodedIRData.protocol != UNKNOWN) {
            unsigned long receivedCode = IrReceiver.decodedIRData.command;
            bool isNumber = false;

            // Buscar coincidencia con los números 0-9
            for (int i = 0; i < 10; i++) {
                if (receivedCode == irCodes[i]) {
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("Boton presionado:");
                    lcd.setCursor(0, 1);
                    lcd.print(i);  // Muestra el número (0-9)
                    isNumber = true;
                    break;
                }
            }

            // Si no es un número, mostrar el código en hexadecimal
            if (!isNumber) {
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Codigo no reconocido");
                lcd.setCursor(0, 1);
                lcd.print("0x");
                lcd.print(receivedCode, HEX);
            }
        }
        IrReceiver.resume();
    }
}
