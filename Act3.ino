const int ledPin = 2; 
const int freq = 5000;       // Frecuencia de 5kHz
const int resolution = 8;    // Resolución de 0 a 255

void setup() {
    Serial.begin(115200); // Iniciamos comunicación con la compu
    ledcAttach(ledPin, freq, resolution);
    Serial.println("Ingresa un valor de brillo entre 0 y 255:");
}

void loop() {
    if (Serial.available()) {
        String input = Serial.readStringUntil('\n');
        input.trim();
        int brillo = input.toInt();
        
        if (brillo >= 0 && brillo <= 255) {
            ledcWrite(ledPin, brillo); // Cambia la intensidad
            Serial.print("Brillo ajustado a: ");
            Serial.println(brillo);
        } else {
            Serial.println("Valor invalido. Usa un numero entre 0 y 255.");
        }
    }
}