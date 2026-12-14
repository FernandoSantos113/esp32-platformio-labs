#include <Arduino.h>
#define LED1 2
#define LED2 4
hw_timer_t *timer = NULL;
hw_timer_t *timer1 = NULL;
volatile bool flag = false;
volatile bool flag1 = false;
// Rotina de Interrupção: inverte o estado atual do pino diretamente
void IRAM_ATTR EstouroT0()
{
 flag = true;
}
void IRAM_ATTR EstouroT1()
{
 flag1 = true;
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
 pinMode(LED2, OUTPUT);
 // 1 = TIMG0_Timer1 | 80 = Prescaler (1 tick = 1 us) | true = Contagem crescente
 timer1 = timerBegin(1, 80, true);
 timerAttachInterrupt(timer1, &EstouroT1, true);
 // Dispara a cada 100.000 us (100 ms) e repete automaticamente (true)
 timerAlarmWrite(timer1, 100000, true);
 //"gatilho" final que ativa o comparador de hardware do timer:
 timerAlarmEnable(timer1);
}
void Delay500ms()
{
 if(flag == true)
 {
 digitalWrite(LED1, !digitalRead(LED1)); 
 flag = false;
 }
}
void Delay100ms() 
{
 if(flag1 == true)
 {
 digitalWrite(LED2, !digitalRead(LED2));
 flag1 = false;
 }
}
void setup()
{
 ConfigPlaca();
}
void loop()
{
 Delay500ms();
 Delay100ms();
}