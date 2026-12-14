#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int posX = 64; // Começa no meio da tela
int posY = 32;
int velX = 2;  // Velocidade horizontal
int velY = 2;  // Velocidade vertical
const int raio = 4;

void setup()
{
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
}

void loop()
{
  // Atualiza a posição da bolinha
  posX += velX;
  posY += velY;

  // Inverte a direção horizontal ao bater nas bordas esquerda ou direita
  if (posX <= raio || posX >= SCREEN_WIDTH - raio)
  {
    velX = -velX;
  }

  // Inverte a direção vertical ao bater nas bordas superior ou inferior
  if (posY <= raio || posY >= SCREEN_HEIGHT - raio)
  {
    velY = -velY;
  }

  // Desenha o novo quadro
  display.clearDisplay();
  display.fillCircle(posX, posY, raio, SSD1306_WHITE);
  display.display();

  delay(20); // ~50 quadros por segundo
}