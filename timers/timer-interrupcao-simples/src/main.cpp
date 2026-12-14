#include <Arduino.h>
#define LED1 2
hw_timer_t *timer = NULL;
// Rotina de Interrupção: inverte o estado atual do pino diretamente
void IRAM_ATTR piscaLed()
{
 digitalWrite(LED1, !digitalRead(LED1));
}
void ConfigPlaca()
{
 pinMode(LED1, OUTPUT);
 // 3 = TIMG1_Timer1 | 80 = Prescaler (1 tick = 1 us) | true = Contagem crescente
 timer = timerBegin(3, 80, true);

 timerAttachInterrupt(timer, &piscaLed, true);

 // Dispara a cada 500.000 us (500 ms) e repete automaticamente (true)
 timerAlarmWrite(timer, 500000, true);

 // "Gatilho" final que ativa o comparador de hardware do TIMG1_Timer1:
 timerAlarmEnable(timer);
}
void setup()
{
 ConfigPlaca();
}
void loop()
{
}