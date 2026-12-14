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
  
  // "SISTEMA OK" tem 10 caracteres. (16 - 10) / 2 = 3.
  lcd.setCursor(3, 0);
  lcd.print("SISTEMA OK");
}

void loop()
{
  lcd.noBacklight(); // Desliga a luz de fundo
  delay(500);        // Espera meio segundo
  
  lcd.backlight();   // Liga a luz de fundo
  delay(500);        // Espera meio segundo
}