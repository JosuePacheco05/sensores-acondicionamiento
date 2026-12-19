const int sensorVasoPin = 9;       // TCRT5000 OUT
const int sensorNivelPin = 8;      // Sensor capacitivo OUT
const int bombaPin = 7;            // al relé de la bomba

void setup() {
  pinMode(sensorVasoPin, INPUT);
  pinMode(sensorNivelPin, INPUT);
  pinMode(bombaPin, OUTPUT);
  digitalWrite(bombaPin, LOW);

  Serial.begin(9600);
}

void loop() {
  bool vasoDetectado = digitalRead(sensorVasoPin) == LOW;   // el TCRT5000 da LOW cuando ve el vaso
  bool nivelDetectado = digitalRead(sensorNivelPin) == LOW; // Líquido detectado (LOW = agua presente)

  if (vasoDetectado) {
    if (!nivelDetectado) {
      digitalWrite(bombaPin, HIGH);
      Serial.println("Llenando vaso...");
    } else {
      digitalWrite(bombaPin, LOW);     // ya llegó al nivel
      Serial.println("¡Límite alcanzado, bomba apagada!");
    }
  } else {
    digitalWrite(bombaPin, LOW);       // sin vaso no se bombea
    Serial.println("Esperando vaso...");
  }

  delay(200);
}
