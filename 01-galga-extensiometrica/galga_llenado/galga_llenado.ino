#include "HX711.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/wdt.h>  // <-- Librería para usar el Watchdog

// ------------------- CONFIGURACIÓN INICIAL -------------------
const int DOUT = A1;
const int CLK = A0;

LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711 balanza;

// ------------------- TECLADO MATRICIAL -------------------
const byte ROWS = 4;
const byte COLS = 4;
char keymap[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},  // 'B' será usado para reiniciar
  {'7','8','9','C'},
  {'*','0','#','D'}   // 'D' como punto decimal
};
byte rowPins[ROWS] = {54, 55, 56, 57}; // PA0–PA3
byte colPins[COLS] = {58, 59, 60, 61}; // PA4–PA7

// ------------------- VARIABLES DE CONTROL -------------------
String entradaUmbral = "";
float umbralPesoKg = 0.0;
bool metaConfirmada = false;

void setup() {
  Serial.begin(9600);

  // LCD
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.clear();
  lcd.print("Iniciando...");

  // Balanza
  balanza.begin(DOUT, CLK);
  balanza.set_scale(-419410.25);  // Ajusta este valor a tu sensor
  balanza.tare(20);

  // Teclado (registro)
  DDRA &= ~0b00001111;  // PA0–PA3 como entradas
  PORTA |= 0b00001111;  // Pull-up activado
  DDRA |=  0b11110000;  // PA4–PA7 como salidas
  PORTA |= 0b11110000;  // Columnas en HIGH

  // LED en PD2
  DDRD |= (1 << PD2);    // PD2 como salida
  PORTD &= ~(0 << PD2);  // Apagado al inicio

  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Listo para pesar");
}

void loop() {
  float peso = balanza.get_units(20);  // Leer peso actual

  // Mostrar peso en LCD
  lcd.setCursor(0, 0);
  lcd.print("Peso: ");
  lcd.print(peso, 2);
  lcd.print("kg   ");

  leerTeclado(); // Verificar entradas

  if (metaConfirmada) {
    if (peso >= (umbralPesoKg - 0.025)) {  // <-- Ajuste: cerrar 25g antes
      PORTD = 0b00000000; // PD2 en HIGH (LED apagado o relé cerrado)
      lcd.setCursor(0, 1);
      lcd.print("Meta alcanzada! ");
    } else {
      PORTD = 0b00000100; // PD2 en LOW (LED encendido o relé abierto)
      lcd.setCursor(0, 1);
      lcd.print("Meta: ");
      lcd.print(umbralPesoKg, 2);
      lcd.print("kg       ");
    }
  }

  delay(300);
}

void leerTeclado() {
  for (int col = 0; col < 4; col++) {
    PORTA |= 0b11110000;
    PORTA &= ~(1 << (col + 4));
    delayMicroseconds(5);

    for (int row = 0; row < 4; row++) {
      if (!(PINA & (1 << row))) {
        char tecla = keymap[row][col];
        Serial.print("Tecla: ");
        Serial.println(tecla);

        if (tecla >= '0' && tecla <= '9') {
          entradaUmbral += tecla;
          metaConfirmada = false;
          lcd.setCursor(0, 1);
          lcd.print("Meta: ");
          lcd.print(entradaUmbral);
          lcd.print("kg        ");
        } else if (tecla == 'D') {  // Punto decimal
          if (entradaUmbral.indexOf('.') == -1) {
            entradaUmbral += ".";
            lcd.setCursor(0, 1);
            lcd.print("Meta: ");
            lcd.print(entradaUmbral);
            lcd.print("kg        ");
          }
        } else if (tecla == '#') {
          if (entradaUmbral.length() > 0) {
            umbralPesoKg = entradaUmbral.toFloat();
            metaConfirmada = true;
            Serial.print("Meta confirmada: ");
            Serial.println(umbralPesoKg);
          }
        } else if (tecla == '*') {
          entradaUmbral = "";
          metaConfirmada = false;
          lcd.setCursor(0, 1);
          lcd.print("Borrado           ");
        } else if (tecla == 'A') {
          balanza.tare(20);
          lcd.setCursor(0, 1);
          lcd.print("Tara realizada   ");
          delay(100);
        } else if (tecla == 'B') {
          lcd.setCursor(0, 1);
          lcd.print("Reiniciando...   ");
          delay(1000);
          wdt_enable(WDTO_15MS);  // Activa watchdog con 15 ms
          while (1);              // Espera el reinicio
        }

        while (!(PINA & (1 << row)));  // Esperar a que suelte la tecla
        delay(50);
      }
    }
  }
}
