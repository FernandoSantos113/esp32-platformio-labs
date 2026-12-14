#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#define I2C_ADDR 0x27
#define LCD_COLUMNS 16
#define LCD_LINES 2

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

void setup()
{
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(2, 0);      // Coluna 2, Linha 0
  lcd.print("ESP32 Ativo"); 
  
  lcd.setCursor(4, 1);      // Coluna 4, Linha 1
  lcd.print("Pronto!");     
}

void loop()
{
  // Permanece vazio, o texto é estático
}