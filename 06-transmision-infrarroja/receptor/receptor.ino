#include <IRremote.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // Ajusta la dirección I2C si es necesario (0x3F es común)

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(11);  // KY-022 en el pin 11 (sin ENABLE_LED_FEEDBACK en v3.x)

  // Inicialización del LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Esperando señal IR...");
}

void loop() {
  if (IrReceiver.decode()) {
    lcd.clear();  // Limpia la pantalla solo cuando llega una señal nueva

    // Verifica si el protocolo es NEC (el mismo que usa el transmisor)
    if (IrReceiver.decodedIRData.protocol == NEC) {
      uint8_t comando = IrReceiver.decodedIRData.command;
      char teclaRecibida = (char)comando;

      Serial.print("Recibido: ");
      Serial.println(teclaRecibida);

      // Muestra la tecla en el LCD
      lcd.setCursor(0, 0);
      lcd.print("Tecla:");
      lcd.setCursor(6, 0);
      lcd.print(teclaRecibida);
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Señal IR no reconocida");
    }

    delay(100);  // Pequeña pausa para evitar saturación
    IrReceiver.resume();  // Prepara el receptor para la siguiente señal
  }
}
