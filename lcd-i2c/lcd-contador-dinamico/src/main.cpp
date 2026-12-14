#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#define I2C_ADDR 0x27
#define LCD_COLUMNS 16
#define LCD_LINES 2

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

int contador = 0; // Cria a variável que vai guardar os segundos

void setup()
{
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("Tempo (s):"); // Texto fixo impresso apenas uma vez
}

void loop()
{
  lcd.setCursor(0, 1);     // Posiciona sempre no início da segunda linha
  lcd.print(contador);     // Imprime o valor atual
  
  contador = contador + 1; // Soma 1 ao contador
  delay(1000);             // Espera 1000 milissegundos (1 segundo)
}