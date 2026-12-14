#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
/*
I2C ESP32 Devkit Kit V1
GPIO 21 (SDA)
GPIO 22 (SCL)
*/
#define SCREEN_WIDTH 128 // OLED display Largura em pixels
#define SCREEN_HEIGHT 64 // OLED display altura em pixels
#define OLED_RESET -1 // Reset Oled)
#define SCREEN_ADDRESS 0x3C // endereço I2C Oled
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#define POT1 34
#define POT2 35
int LerPot1,LerPot2;
int MediaP1, MediaP2;
int SomaP1 = 0, SomaP2 = 0;
char vetor[16];
const unsigned long INTERVALO1 = 100;
unsigned long ultimoMillis1 = 0;
// função Delay de 100ms
bool Delay_100ms()
{
unsigned long agora = millis();
if (agora - ultimoMillis1 >= INTERVALO1)
{
ultimoMillis1 = agora; // reinicia a contagem
return true;// a função retorna true
}
return false;// a função retorna false
}
void ConfigPlaca()
{
Serial.begin(115200);
if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
{
Serial.println(F("SSD1306 allocation failed"));
for (;;);
}
pinMode(POT1,INPUT);
pinMode(POT2,INPUT);
}
void Leitura_ADC()
{
for(int i = 0; i < 20; i++)
{
LerPot1 = analogRead(POT1);
LerPot2 = analogRead(POT2);
SomaP1 = SomaP1 + LerPot1;// soma 20 medidas POT1
SomaP2 = SomaP2 + LerPot2;// soma 20 medidas POT2
}
MediaP1 = SomaP1 / 20;// calculo média POT1
MediaP2 = SomaP2 / 20;// calculo média POT2
SomaP1 = 0; SomaP2 = 0;// reset Soma
}
void Trans_ADC()
{
// 10 amostras por segundo
if (Delay_100ms())
{
}
sprintf(vetor, "P1:[%4d] P2:[%4d]", MediaP1,MediaP2);
display.clearDisplay(); // 1. Limpa o bu er do Display
display.setTextSize(1); // 2. Tamanho da fonte do Display
display.setTextColor(SSD1306_WHITE);// 3. Cor: pixels acesos
display.setCursor(0,0); // 4. Posição (coluna 0, linha 0)
display.print("ADC ESP32 OLED"); // 5. Escreve no bu er do Display
display.setCursor(0,16);// 6. Posição (coluna 0, linha 16)
display.print(vetor); // 7. Escreve no bu er do Display
display.display();// 8. Envia o bu er para a tela do Display
}
void setup()
{
ConfigPlaca();
}
void loop()
{
Leitura_ADC();
Trans_ADC();
}