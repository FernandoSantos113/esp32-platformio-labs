#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int progresso = 0;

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
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // Exibe o texto com a porcentagem atual
  display.setCursor(20, 14);
  display.print("Carregando: ");
  display.print(progresso);
  display.print("%");

  // Contorno da barra (x=14, y=32, largura=100, altura=14)
  display.drawRect(14, 32, 100, 14, SSD1306_WHITE);

  // Preenchimento interno proporcional ao progresso (máx. 96px para não encostar na borda)
  int larguraPreenchida = map(progresso, 0, 100, 0, 96);
  display.fillRect(16, 34, larguraPreenchida, 10, SSD1306_WHITE);

  display.display();

  // Avança o progresso e reinicia ao chegar em 100%
  progresso++;
  if (progresso > 100)
  {
    progresso = 0;
    delay(500); // Pequena pausa quando completa 100%
  }

  delay(30); // Controla a velocidade da animação
}