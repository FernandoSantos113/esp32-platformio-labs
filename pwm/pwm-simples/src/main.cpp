#include <Arduino.h>
#define PWMmotor1 19
int CH0 = 0;
/*
CANAIS DISPONÍVEIS (ch): 0 a 15
RANGE DE FREQUÊNCIA: 1 a 40MHz
RESOLUÇÃO: 1bit a 16 bits
Clock do Timer do PWM ESP32 80MHz
Frequência Máxima = Clock/Resolução.
Exemplo → 16 bits: 80E6/65535 = 1220Hz->1,22KHz
Exemplo → 12 bits: 80E6/4095 = 19536Hz->19,539KHz
Exemplo → 10 bits: 80E6/1023 = 78201Hz->78,2KHz
Exemplo → 08 bits: 80E6/255 = 313725Hz->313,72KHz
*/
// 1000Hz 16 bit
void ConfigPlaca()
{
pinMode(PWMmotor1,OUTPUT);
ledcAttachPin(PWMmotor1,CH0);// canal PWM CH0 está no GPIO19
ledcSetup(CH0,1000,16);// f = 1000Hz, resolução 16 bit
ledcWrite(CH0,32767);//Ciclo ativo D = 50%
}
void setup()
{
ConfigPlaca();
}
void loop()
{
}