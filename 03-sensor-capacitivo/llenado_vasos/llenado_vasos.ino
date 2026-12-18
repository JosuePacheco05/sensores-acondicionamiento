const int sensorVasoPin = 9;       // TCRT5000 OUT
const int sensorNivelPin = 8;      // Sensor capacitivo OUT
const int bombaPin = 7;            // Pin para encender/apagar la bomba

void setup() {
  pinMode(sensorVasoPin, INPUT);
  pinMode(sensorNivelPin, INPUT);
  pinMode(bombaPin, OUTPUT);
  digitalWrite(bombaPin, LOW);     // Bomba inicialmente apagada

  Serial.begin(9600);
}

void loop() {
  bool vasoDetectado = digitalRead(sensorVasoPin) == LOW;   // Vaso detectado
  bool nivelDetectado = digitalRead(sensorNivelPin) == LOW; // Líquido detectado (LOW = agua presente)

  if (vasoDetectado) {
    if (!nivelDetectado) {
      digitalWrite(bombaPin, HIGH);    // Encender bomba
      Serial.println("Llenando vaso...");
    } else {
      digitalWrite(bombaPin, LOW);     // Apagar bomba si nivel alcanzado
      Serial.println("¡Límite alcanzado, bomba apagada!");
    }
  } else {
    digitalWrite(bombaPin, LOW);       // Apagar bomba si no hay vaso
    Serial.println("Esperando vaso...");
  }

  delay(200);
}
