#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void ConfigPlaca()
{
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // 1. Moldura contornando toda a tela (x=0, y=0, largura=128, altura=64)
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);

  // 2. Cabeçalho com fonte tamanho 1 (13 letras * 6px = 78px -> centralizado em X=25)
  display.setTextSize(1);
  display.setCursor(25, 6);
  display.print("SISTEMA ESP32");

  // 3. Linha horizontal dividindo o cabeçalho (de x=0 a x=127, na altura y=18)
  display.drawLine(0, 18, 127, 18, SSD1306_WHITE);

  // 4. Texto central com fonte tamanho 2 (5 letras * 12px = 60px -> centralizado em X=34)
  display.setTextSize(2);
  display.setCursor(34, 34);
  display.print("ATIVO");

  display.display();
}

void setup()
{
  ConfigPlaca();
}

void loop()
{
  // Tela estática
}