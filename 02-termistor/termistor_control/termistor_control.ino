// Pines del puente H y del calefactor
#define EN 2       // Activador (PD0 → Pin 2)
#define IN_1 3     // Sentido de giro 1 (PD1 → Pin 3)
#define IN_2 4     // Sentido de giro 2 (PD2 → Pin 4)
#define Calefactor 5 // Puerto para el calefactor (PD3 → Pin 5)

#define VREF 5.0   // el ADC usa los 5 V del Arduino como referencia
#define Canal_ADC A0 // Canal de lectura del sensor LM335

void setup() {
    Serial.begin(2400);

    pinMode(EN, OUTPUT);
    pinMode(IN_1, OUTPUT);
    pinMode(IN_2, OUTPUT);
    pinMode(Calefactor, OUTPUT);

    digitalWrite(EN, LOW);
    digitalWrite(IN_1, LOW);
    digitalWrite(IN_2, LOW);
    digitalWrite(Calefactor, LOW);
}

// El LM335 da 10 mV por kelvin
float Read_Temperature() {
    uint16_t adc_value = analogRead(Canal_ADC); // 0-1023
    float V = (adc_value * VREF) / 1023.0;
    float T_K = (V * 1000) / 10;                // mV / 10 = K
    float T_C = T_K - 273.15;
    return T_C;
}

void loop() {
    float temperatura = Read_Temperature();

    Serial.print("La temperatura actual es de: ");
    Serial.print(temperatura, 2);
    Serial.println("°C");

    delay(900);

    if (temperatura >= 40) {
        digitalWrite(EN, HIGH);
        digitalWrite(IN_1, HIGH);
        digitalWrite(IN_2, LOW);
        Serial.println("La temperatura actual excede los 40°C");
        Serial.println("Ventilador Activado.");
    } 
    else if (temperatura <= 20) {
        digitalWrite(EN, LOW);
        digitalWrite(Calefactor, HIGH);
        Serial.println("La temperatura actual está por debajo de los 20°C");
        Serial.println("Calefactor encendido");
    } 
    else {
        digitalWrite(EN, LOW);
        digitalWrite(Calefactor, LOW);
    }
}
