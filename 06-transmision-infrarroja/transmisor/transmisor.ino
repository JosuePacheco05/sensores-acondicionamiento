#include <Keypad.h>
#include <IRremote.h>

const int irLedPin = 3;  // KY-005 en el pin 3

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {2, 4, 5, 6};
byte colPins[COLS] = {7, 8, 9, 10};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  IrSender.begin(irLedPin);  // Inicializa el envío IR (sin ENABLE_LED_FEEDBACK en v3.x)
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.print("Enviando: ");
    Serial.println(key);
    
    // Envía el código NEC: (dirección 0x00, comando = tecla, sin repeticiones)
    IrSender.sendNEC(0x00, (uint32_t)key, 0);
    delay(100);  // Pequeña pausa para evitar rebotes
  }
}
