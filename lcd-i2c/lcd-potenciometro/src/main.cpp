#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#define I2C_ADDR 0x27
#define LCD_COLUMNS 16
#define LCD_LINES 2
LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);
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
pinMode(POT1,INPUT);
pinMode(POT2,INPUT);
lcd.init();// inicializa LCD
lcd.backlight();// ativa iluminação interna do LCD
lcd.clear(); // Limpa todo Display (DDRAM)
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
sprintf(vetor, "P1:%4d P2:%4d", MediaP1,MediaP2);
lcd.setCursor(0, 0);
lcd.print(vetor);
}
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