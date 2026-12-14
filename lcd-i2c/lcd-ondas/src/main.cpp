#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <math.h> // Biblioteca necessária para a função matemática sin() (Seno)

#define I2C_ADDR 0x27
#define LCD_COLUMNS 16
#define LCD_LINES 2
LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

#define POT1 34 // Potenciômetro 1 (Controla o Tamanho / Amplitude)
#define POT2 35 // Potenciômetro 2 (Controla a Frequência / Largura)

int LerPot1, LerPot2;
int MediaP1, MediaP2;
int SomaP1 = 0, SomaP2 = 0;

// Vetor aumentado para 17 para comportar 16 letras + o caractere invisível de fim de texto ('\0')
char vetor[17]; 

const unsigned long INTERVALO1 = 100; // Taxa de atualização em 100ms garante a fluidez da animação
unsigned long ultimoMillis1 = 0;

// Variável de tempo contínuo para fazer a onda "andar" pelo visor
float offset = 0.0;

// Criando 8 "pedaços" da onda. Cada caractere tem uma barra horizontal em uma altura diferente
byte waveChars[8][8] = {
  {B11111, B00000, B00000, B00000, B00000, B00000, B00000, B00000}, // Topo
  {B00000, B11111, B00000, B00000, B00000, B00000, B00000, B00000},
  {B00000, B00000, B11111, B00000, B00000, B00000, B00000, B00000},
  {B00000, B00000, B00000, B11111, B00000, B00000, B00000, B00000},
  {B00000, B00000, B00000, B00000, B11111, B00000, B00000, B00000},
  {B00000, B00000, B00000, B00000, B00000, B11111, B00000, B00000},
  {B00000, B00000, B00000, B00000, B00000, B00000, B11111, B00000},
  {B00000, B00000, B00000, B00000, B00000, B00000, B00000, B11111}  // Base
};

// Função Delay de 100ms (Não-bloqueante, excelente para animações)
bool Delay_100ms()
{
  unsigned long agora = millis();
  if (agora - ultimoMillis1 >= INTERVALO1)
  {
    ultimoMillis1 = agora; // reinicia a contagem
    return true;           // a função retorna true
  }
  return false;            // a função retorna false
}

void ConfigPlaca()
{
  pinMode(POT1, INPUT);
  pinMode(POT2, INPUT);
  
  lcd.init();      // inicializa LCD
  lcd.backlight(); // ativa iluminação interna do LCD
  
  // Gravando os 8 pedaços da onda na memória (CGRAM) do display LCD
  for (int i = 0; i < 8; i++) {
    lcd.createChar(i, waveChars[i]);
  }
  
  lcd.clear(); // Limpa todo Display
}

void Leitura_ADC()
{
  for (int i = 0; i < 20; i++)
  {
    LerPot1 = analogRead(POT1);
    LerPot2 = analogRead(POT2);
    SomaP1 = SomaP1 + LerPot1; // soma 20 medidas POT1
    SomaP2 = SomaP2 + LerPot2; // soma 20 medidas POT2
  }
  MediaP1 = SomaP1 / 20; // calculo média POT1
  MediaP2 = SomaP2 / 20; // calculo média POT2
  SomaP1 = 0; SomaP2 = 0; // reset Soma
}

void Trans_ADC()
{
  if (Delay_100ms())
  {
    // ==========================================
    // 1. Mostrar Texto e Porcentagens na Linha 0
    // ==========================================
    
    // O ADC do ESP32 vai de 0 a 4095. Mapeamos isso para 0 a 100%
    int ampPercent = map(MediaP1, 0, 4095, 0, 100);
    int freqPercent = map(MediaP2, 0, 4095, 0, 100);
    
    // Escreve os parâmetros na primeira linha
    sprintf(vetor, "Amp:%3d%% Fq:%3d%%", ampPercent, freqPercent);
    lcd.setCursor(0, 0);
    lcd.print(vetor);

    // ==========================================
    // 2. Gerar a Onda Animada na Linha 1
    // ==========================================
    
    // Converte leitura do POT1 para a amplitude da onda (0 até 3.5, que é o raio máximo dos 8 pixels)
    float amplitude = (MediaP1 / 4095.0) * 3.5; 
    
    // Converte leitura do POT2 para a frequência (espreme ou alarga a onda no display)
    float frequencia = 0.2 + (MediaP2 / 4095.0) * 0.8; 

    // Diminui o offset para dar o efeito visual de onda "caminhando" para a direita
    offset -= 0.6; 

    lcd.setCursor(0, 1); // Prepara para imprimir na segunda linha
    
    for (int x = 0; x < 16; x++) // Faz as contas coluna por coluna (0 a 15)
    {
      // Equação matemática de uma Onda Senoidal
      float angulo = (x * frequencia) + offset;
      float eixoY = 3.5 + (sin(angulo) * amplitude);
      
      // Arredonda o valor para escolher a imagem correta (de 0 a 7)
      int charIndex = round(eixoY); 
      
      // Travas de segurança para nunca acessar um índice inválido
      if (charIndex < 0) charIndex = 0;
      if (charIndex > 7) charIndex = 7;
      
      // Imprime a barrinha na altura exata que o cálculo mandou
      lcd.write(byte(charIndex)); 
    }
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