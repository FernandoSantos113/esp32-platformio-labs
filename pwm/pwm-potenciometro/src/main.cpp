#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

/*
  I2C OLED: GPIO 21 (SDA) | GPIO 22 (SCL)
  POT1:     GPIO 34
  PWM:      GPIO 19 (Canal 0)
*/

// --- Configurações do Display OLED ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- Configurações do Potenciômetro e PWM ---
#define POT1 34
#define PWMmotor1 19
int CH0 = 0;

// --- Variáveis de Leitura e Controle ---
int LerPot1 = 0;
int SomaP1 = 0;
int MediaP1 = 0;
int ValorPWM = 0;
int Porcentagem = 0;

char texto[20];

// --- Controle de Tempo (100ms) ---
const unsigned long INTERVALO1 = 100;
unsigned long ultimoMillis1 = 0;

bool Delay_100ms()
{
  unsigned long agora = millis();
  if (agora - ultimoMillis1 >= INTERVALO1)
  {
    ultimoMillis1 = agora;
    return true;
  }
  return false;
}

void ConfigPlaca()
{
  Serial.begin(115200);

  // Inicializa o OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  // Configura entrada do potenciômetro
  pinMode(POT1, INPUT);

  // Configura saída PWM (1000Hz, 16 bits -> escala de 0 a 65535)
  pinMode(PWMmotor1, OUTPUT);
  ledcAttachPin(PWMmotor1, CH0);
  ledcSetup(CH0, 1000, 16);
  ledcWrite(CH0, 0); // Garante que o motor comece desligado (0%)
}

// Lê o potenciômetro 20 vezes e calcula a média para estabilizar o sinal
void Leitura_ADC()
{
  for (int i = 0; i < 20; i++)
  {
    LerPot1 = analogRead(POT1);
    SomaP1 = SomaP1 + LerPot1;
  }
  MediaP1 = SomaP1 / 20;
  SomaP1 = 0;
}

// Atualiza o PWM do motor e desenha a porcentagem no OLED a cada 100ms
void Atualiza_Motor_OLED()
{
  if (Delay_100ms())
  {
    // 1. Converte ADC (0 a 4095) para PWM 16 bits (0 a 65535) e envia ao motor
    ValorPWM = map(MediaP1, 0, 4095, 0, 65535);
    ledcWrite(CH0, ValorPWM);

    // 2. Converte ADC (0 a 4095) para Porcentagem (0 a 100%)
    Porcentagem = map(MediaP1, 0, 4095, 0, 100);

    // 3. Monta a tela do OLED
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    // Título no topo
    display.setTextSize(1);
    display.setCursor(16, 0);
    display.print("CONTROLE DE MOTOR");

    // Porcentagem em destaque no meio
    sprintf(texto, "Vel: %3d%%", Porcentagem);
    display.setTextSize(2);
    display.setCursor(10, 18);
    display.print(texto);

    // Barra gráfica de velocidade na parte inferior
    display.drawRect(14, 46, 100, 12, SSD1306_WHITE); // Moldura (100px)
    int larguraBarra = map(Porcentagem, 0, 100, 0, 96);
    display.fillRect(16, 48, larguraBarra, 8, SSD1306_WHITE); // Preenchimento

    display.display();
  }
}

void setup()
{
  ConfigPlaca();
}

void loop()
{
  Leitura_ADC();
  Atualiza_Motor_OLED();
}