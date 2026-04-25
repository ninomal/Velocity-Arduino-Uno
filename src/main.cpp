#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Configurações do Display OLED 0.96" I2C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 
#define SCREEN_ADDRESS 0x3C 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Controle de Refresh Rate
unsigned long lastDisplayUpdate = 0;
const int refreshInterval = 100; // 10 FPS

// Alocação Estática (Segurança para os 2KB de RAM do Arduino)
const byte numChars = 16;       
char serialBuffer[numChars];    
char dataToDisplay[numChars] = "Aguardando"; 
byte bufferIndex = 0;

// ---> PROTÓTIPO DA FUNÇÃO ADICIONADO AQUI <---
void updateOLED(const char* text);

void setup() {
  Serial.begin(115200); 

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Falha OLED")); 
    for(;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  updateOLED(dataToDisplay);
}

void loop() {
  // --- PASSO 1: LER A SERIAL ---
  while (Serial.available() > 0) {
    char incomingChar = Serial.read();

    if (incomingChar == '\n') {
      serialBuffer[bufferIndex] = '\0'; 
      strncpy(dataToDisplay, serialBuffer, numChars);
      bufferIndex = 0; 
    } 
    else {
      if (bufferIndex < numChars - 1) {
        serialBuffer[bufferIndex] = incomingChar;
        bufferIndex++;
      }
    }
  }

  // --- PASSO 2: ATUALIZAR O DISPLAY ---
  if (millis() - lastDisplayUpdate >= refreshInterval) {
    lastDisplayUpdate = millis();
    updateOLED(dataToDisplay);
  }
}

// Lógica real da função
void updateOLED(const char* text) {
  display.clearDisplay(); 
  
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println(F("Velocidade:")); 
  
  display.setCursor(0, 25);
  display.setTextSize(3); 
  display.print(text);
  
  display.display(); 
}