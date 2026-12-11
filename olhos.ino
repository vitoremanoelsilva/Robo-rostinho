#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

unsigned long tempoAnteriorOlhar = 0;
unsigned long tempoAnteriorPiscar = 0;

int olhoX = 0; 
int olhoY = 0;
bool estaPiscando = false;

void setup() {
  Serial.begin(115200);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Falha ao iniciar o SSD1306"));
    for(;;); 
  }
  
  randomSeed(analogRead(0)); 
  
  display.clearDisplay();
}

void loop() {
  unsigned long tempoAtual = millis();


  if (tempoAtual - tempoAnteriorOlhar > random(1000, 3000)) {
    olhoX = random(-10, 11);
    olhoY = random(-5, 6);   
    tempoAnteriorOlhar = tempoAtual; 
  }

  if (tempoAtual - tempoAnteriorPiscar > random(2000, 5000)) {
    estaPiscando = true;
    tempoAnteriorPiscar = tempoAtual;
  } 
  else if (tempoAtual - tempoAnteriorPiscar > 150) { 
    estaPiscando = false;
  }

  desenharRosto();
}

void desenharRosto() {
  display.clearDisplay(); 
  
  if (estaPiscando) {

    display.fillRect(24, 30, 30, 4, SSD1306_WHITE);
    display.fillRect(74, 30, 30, 4, SSD1306_WHITE);
  } else {

    display.fillRoundRect(20, 15, 38, 34, 15, SSD1306_WHITE); // Olho Esquerdo
    display.fillRoundRect(70, 15, 38, 34, 15, SSD1306_WHITE); // Olho Direito
    

    display.fillCircle(39 + olhoX, 32 + olhoY, 8, SSD1306_BLACK); 
    display.fillCircle(89 + olhoX, 32 + olhoY, 8, SSD1306_BLACK);
  }

  display.display();
}