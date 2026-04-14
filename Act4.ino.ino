#include <Keypad.h>

// Definimos el tamaño del teclado
const byte ROWS = 4; 
const byte COLS = 4; 

// Mapa de las teclas tal cual están en tu teclado físico
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Pines del ESP32 donde conectaste los 8 cables
byte rowPins[ROWS] = {13, 12, 14, 27}; 
byte colPins[COLS] = {26, 25, 33, 32}; 

// Inicializamos el teclado
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("--- Teclado Matricial Listo ---");
  Serial.println("Presiona cualquier tecla para probar:");
}

void loop() {
  char key = keypad.getKey(); // El ESP32 revisa si alguien picó algo

  if (key) { // Si detecta una tecla...
    Serial.print("Tecla detectada: ");
    Serial.println(key);
  }
}