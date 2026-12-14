#include <Arduino.h>
#define LED1 2
hw_timer_t *timer = NULL;
volatile bool flag = false;
// Rotina de Interrupção: inverte o estado atual do pino diretamente
void IRAM_ATTR EstouroT0()
{
 flag = true;
}
void ConfigPlaca()
{
 pinMode(LED1, OUTPUT);
 // 0 = TIMG0_Timer0 | 80 = Prescaler (1 tick = 1 us) | true = Contagem crescente
 timer = timerBegin(0, 80, true);
 timerAttachInterrupt(timer, &EstouroT0, true);
 // Dispara a cada 500.000 us (500 ms) e repete automaticamente (true)
 timerAlarmWrite(timer, 500000, true);
 //"gatilho" final que ativa o comparador de hardware do timer:
 timerAlarmEnable(timer);
}
void Delay500ms()
{
 if(flag == true)
 {
 digitalWrite(LED1, !digitalRead(LED1));
 flag = false;
 }
}
void setup()
{
 ConfigPlaca();
}
void loop()
{
 Delay500ms();
} 