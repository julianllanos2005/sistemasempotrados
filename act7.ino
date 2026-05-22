#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <math.h>

// Definición de pines para la Nokia 5110 y RX2
#define PIN_RST 15
#define PIN_CE   2
#define PIN_DC   4
#define PIN_DIN 23
#define PIN_CLK 18
#define PIN_RX2 16

// Inicializar la pantalla LCD
Adafruit_PCD8544 display = Adafruit_PCD8544(PIN_CLK, PIN_DIN, PIN_DC, PIN_CE, PIN_RST);

// Mapa del mundo (8x8)
const int MAP_W = 8;
const int MAP_H = 8;
const char worldMap[MAP_H][MAP_W + 1] = {
  "########",
  "#......#",
  "#..#...#",
  "#......#",
  "#.##...#",
  "#......#",
  "#......#",
  "########"
};

// Variables del jugador
float playerX = 1.5;
float playerY = 1.5;
float playerA = 0.0;
float FOV = 1.0; // Campo de visión (Field of View) en radianes

void setup() {
  Serial.begin(9600); // Para debug en consola
  Serial2.begin(9600, SERIAL_8N1, PIN_RX2, 17); // Inicia RX2 para escuchar al Esplora

  display.begin();
  display.setContrast(50); // Ajusta esto si la pantalla se ve muy clara o muy oscura
  display.clearDisplay();
  display.display();

  render(); // Renderizar el primer cuadro
}

void loop() {
  // Si hay datos llegando desde el Arduino Esplora
  if (Serial2.available()) {
    char cmd = Serial2.read();
    handleCommand(cmd);
  }
}

void handleCommand(char cmd) {
  float moveStep = 0.4; // Velocidad de movimiento
  float turnStep = 0.2; // Velocidad de giro
  float newX = playerX;
  float newY = playerY;

  // Calcular la nueva posición teórica
  switch (cmd) {
    case 'F':
      newX += cos(playerA) * moveStep;
      newY += sin(playerA) * moveStep;
      break;
    case 'B':
      newX -= cos(playerA) * moveStep;
      newY -= sin(playerA) * moveStep;
      break;
    case 'L':
      playerA -= turnStep;
      break;
    case 'R':
      playerA += turnStep;
      break;
  }

  // Detección de colisiones (solo se mueve si el destino no es una pared '#')
  if (worldMap[(int)newY][(int)newX] != '#') {
    playerX = newX;
    playerY = newY;
  }
  
  // Actualizar la pantalla
  render();
}

void castRay(int screenX) {
  // Calcular el ángulo del rayo para la columna actual
  float rayAngle = playerA - FOV / 2.0 + (screenX / 84.0) * FOV;
  float dist = 0.0;
  bool hit = false;
  
  // Lanzar el rayo hasta golpear una pared (máximo 16 unidades)
  while (!hit && dist < 16.0) {
    dist += 0.05;
    int testX = (int)(playerX + dist * cos(rayAngle));
    int testY = (int)(playerY + dist * sin(rayAngle));
    
    // Comprobar límites del mapa
    if (testX < 0 || testX >= MAP_W || testY < 0 || testY >= MAP_H) {
      hit = true;
      dist = 16.0;
    } else if (worldMap[testY][testX] == '#') {
      hit = true;
    }
  }

  // Corregir efecto "ojo de pez" (fish-eye)
  float correctedDist = dist * cos(rayAngle - playerA);
  if (correctedDist < 0.1) correctedDist = 0.1; // Evitar división por cero
  
  // Calcular la altura de la pared en la pantalla
  int wallHeight = 48 / correctedDist;
  int top = 24 - wallHeight / 2;
  int bottom = 24 + wallHeight / 2;
  
  // Limitar al tamaño físico de la pantalla (84x48 px)
  if (top < 0) top = 0;
  if (bottom > 47) bottom = 47;
  
  // Dibujar la línea vertical correspondiente a esta pared
  display.drawLine(screenX, top, screenX, bottom, BLACK);
}

void render() {
  display.clearDisplay();
  
  // Escanear cada columna de la pantalla LCD (de 0 a 83)
  for (int x = 0; x < 84; x++) {
    castRay(x);
  }
  
  // Dibujar una pequeña mira al centro de la pantalla
  display.drawPixel(41, 24, BLACK);
  display.drawPixel(42, 24, BLACK);
  display.drawPixel(41, 23, BLACK);
  display.drawPixel(42, 23, BLACK);
  
  display.display();
}