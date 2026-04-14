const int analogPin = 34; // Pata centro del pot
const int ledPin = 2;    // Pin del LED verde

// Parámetros PWM
const int freq = 5000;       
const int resolution = 8;    

void setup() {
  Serial.begin(115200);
  
  // Configuración del PWM para el LED
  ledcAttach(ledPin, freq, resolution);
}

void loop() {
  // 1. Lee el valor del potenciómetro (0 a 4095)
  int valorADC = analogRead(analogPin);
  
  // 2. Convierte ese valor al rango del LED (0 a 255)
  int brillo = map(valorADC, 0, 4095, 0, 255);
  
  // 3. Aplica el brillo al LED
  ledcWrite(ledPin, brillo);
  
  // 4. Imprime en el Monitor Serial para tu evidencia
  Serial.print("Valor ADC: ");
  Serial.print(valorADC);
  Serial.print(" -> Brillo LED: ");
  Serial.println(brillo);
  
  delay(100); 
}