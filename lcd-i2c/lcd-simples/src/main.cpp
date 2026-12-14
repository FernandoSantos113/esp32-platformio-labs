// Programa de Teste do Display LCD I2C

#include <Arduino.h>           // Biblioteca base do framework Arduino (obrigatória no PlatformIO)
#include <LiquidCrystal_I2C.h> // Biblioteca que controla displays LCD de caracteres via I2C

/*
  Pinos I2C padrão no ESP32 DevKit V1:
  GPIO 21 (SDA) -> Dados
  GPIO 22 (SCL) -> Clock
  COMO MUDAR OS PINOS: Se precisar usar outros pinos, inclua #include <Wire.h> no topo
  e chame Wire.begin(PINO_SDA, PINO_SCL); antes do lcd.init() dentro da ConfigPlaca().
*/

// Endereço I2C do módulo adaptador soldado atrás do LCD
// COMO MUDAR: Se o display acender mas não mostrar nada, tente trocar 0x27 por 0x3F
// (e verifique também o parafuso azul do potenciômetro de contraste atrás do módulo).
#define I2C_ADDR 0x27

// Dimensões físicas do display em caracteres (não em pixels)
// COMO MUDAR: Se usar o modelo maior (20x4), troque LCD_COLUMNS para 20 e LCD_LINES para 4.
#define LCD_COLUMNS 16
#define LCD_LINES 2

// Cria o objeto 'lcd' passando o endereço I2C, número de colunas e número de linhas
LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

void ConfigPlaca()
{
  // --- ETAPA 1: INICIALIZAÇÃO ---
  // Inicia a comunicação I2C com o display LCD
  lcd.init();

  // --- ETAPA 2: LUZ DE FUNDO (BACKLIGHT) ---
  // Liga o LED de fundo para iluminar a tela
  // COMO MUDAR: Para apagar a luz de fundo (economizar energia ou fazer piscar), use lcd.noBacklight();
  lcd.backlight();

  // --- ETAPA 3: POSIÇÃO DO CURSOR NA LINHA 1 ---
  // Sintaxe: lcd.setCursor(coluna, linha) — a contagem sempre começa do zero!
  // Coluna: vai de 0 a 15 (no 16x2) | Linha: 0 é a primeira linha, 1 é a segunda
  // COMO MUDAR: Para centralizar um texto, use a conta: coluna = (16 - tamanho_do_texto) / 2
  lcd.setCursor(0, 0);

  // --- ETAPA 4: ESCRITA NA PRIMEIRA LINHA ---
  // Escreve imediatamente na tela a partir da posição do cursor (não precisa de lcd.display() como no OLED)
  // COMO MUDAR: Troque o texto entre aspas ou passe uma variável, ex: lcd.print(temperatura);
  // ATENÇÃO: Não use acentos (ç, ã, é) diretamente, pois o LCD padrão exibe símbolos estranhos no lugar.
  lcd.print("Display LCD");

  // --- ETAPA 5 e 6: SEGUNDA LINHA ---
  // Move o cursor para o início (coluna 0) da segunda linha (linha 1)
  lcd.setCursor(0, 1);
  lcd.print("16 x 2");
}

void setup()
{
  ConfigPlaca(); // Executa a configuração e exibe a mensagem inicial uma única vez
}

void loop()
{
  // Vazio porque a mensagem é estática.
  // COMO MUDAR: Para atualizar valores dinamicamente (ex: sensores ou contadores):
  // 1) Use lcd.setCursor(coluna, linha); para sobrescrever só a parte que muda.
  // 2) Evite chamar lcd.clear() o tempo todo no loop, pois faz a tela piscar;
  //    em vez disso, imprima espaços em branco no final do número (ex: lcd.print("   ");) para apagar sobras.
}