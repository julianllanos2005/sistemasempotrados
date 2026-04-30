#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

// Definición de pines
#define RST 15
#define CE 2
#define DC 4
#define DIN 16 
#define CLK 17 

Adafruit_PCD8544 display = Adafruit_PCD8544(CLK, DIN, DC, CE, RST);

void setup() {
  display.begin();
  display.setContrast(50);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(BLACK);
  display.setCursor(0,0);
  display.println("HOLA");
  display.setCursor(24, 24);
  display.println("MUNDO");
  display.display();
}

void loop() {}