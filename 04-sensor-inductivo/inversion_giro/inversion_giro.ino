const int in1 = 9;            // IN1 del L298N
const int in2 = 10;           // IN2 del L298N
const int enablePin = 5;      // ENA del L298N (PWM)
const int sensorPin = 2;      // Sensor inductivo

int sentidoHorario = true;
bool estadoSensorPrevio = false;
int velocidadPWM = 150;       // 0-255

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enablePin, OUTPUT);
  pinMode(sensorPin, INPUT);

  // Inicia motor sentido horario
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enablePin, velocidadPWM);

  Serial.begin(9600);
}

void loop() {
  bool estadoSensor = digitalRead(sensorPin);

  // Cambio de sentido solo cuando detecta paso (LOW->HIGH)
  if (estadoSensor && !estadoSensorPrevio) {
    sentidoHorario = !sentidoHorario;
    Serial.println("Sensor detectado: cambio de sentido!");

    if (sentidoHorario) {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      Serial.println("Motor sentido horario");
    } else {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      Serial.println("Motor sentido antihorario");
    }
  }

  estadoSensorPrevio = estadoSensor;
  delay(100);  // deja que se estabilice la lectura del sensor
}
