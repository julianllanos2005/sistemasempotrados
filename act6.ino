#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <DHT.h>

// 1. Configuración Pantalla LCD Nokia 5110
// (CLK=18, DIN=23, DC=4, CE=2, RST=15)
Adafruit_PCD8544 display = Adafruit_PCD8544(18, 23, 4, 2, 15);

// 2. Configuración Sensor DHT11
#define DHTPIN 21
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// 3. Configuración de Salidas (LEDs y Buzzer)
#define LED_VERDE 13
#define LED_AMARILLO 12
#define LED_ROJO 14
#define BUZZER 22

void setup() {
  Serial.begin(115200);
  
  // Iniciar periféricos
  dht.begin();
  display.begin();
  display.setContrast(50); // Si no se ve nada, intenta con 55 o 60
  display.clearDisplay();
  
  // Configurar pines como salidas
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // Mensaje de bienvenida en LCD
  display.setTextSize(1);
  display.setTextColor(BLACK);
  display.setCursor(0,0);
  display.println("SISTEMA LISTO");
  display.println("Cargando...");
  display.display();
  delay(2000);
}

void loop() {
  // Leer datos del sensor
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  
  // Validar lectura
  if (isnan(temp) || isnan(hum)) {
    Serial.println("Error: Sensor DHT11 desconectado.");
    return;
  }
  
  // --- MOSTRAR EN LCD ---
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("--- CLIMA ---");
  display.print("Temp: "); 
  display.print(temp); 
  display.println(" C");
  display.print("Hum:  "); 
  display.print(hum); 
  display.println(" %");
  
  // --- LÓGICA DE CONTROL ---
  
  // ESTADO 1: FRÍO / NORMAL (Menos de 30 grados)
  if (temp < 30.0) {
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_AMARILLO, LOW);
    digitalWrite(LED_ROJO, LOW);
    noTone(BUZZER);
    display.println("Estado: OK");
  } 
  // ESTADO 2: TEMPLADO (Entre 30 y 32 grados)
  else if (temp >= 30.0 && temp <= 32.0) {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARILLO, HIGH);
    digitalWrite(LED_ROJO, LOW);
    noTone(BUZZER);
    display.println("Estado: WARN");
  } 
  // ESTADO 3: CALOR / ALARMA (Más de 32 grados)
  else if (temp > 32.0) {
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARILLO, LOW);
    digitalWrite(LED_ROJO, HIGH);
    tone(BUZZER, 1000); // Pitido de 1kHz
    display.println("ALERTA CALOR!");
  }

  display.display(); // Actualizar pantalla
  
  // Enviar a Monitor Serial para debugear
  Serial.print("Temperatura: ");
  Serial.print(temp);
  Serial.println(" C");

  delay(2000); // Esperar 2 segundos para la siguiente lectura
}