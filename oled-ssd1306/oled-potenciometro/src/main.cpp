#include <Arduino.h>           // Biblioteca principal do framework Arduino (obrigatória no PlatformIO)
#include <Adafruit_SSD1306.h>  // Biblioteca de controle do display OLED SSD1306
#include <Wire.h>              // Biblioteca para comunicação I2C (SDA e SCL)

/*
  Pinos I2C padrão no ESP32 DevKit V1:
  GPIO 21 (SDA) -> Dados
  GPIO 22 (SCL) -> Clock
*/

#define SCREEN_WIDTH 128     // Largura do display OLED em pixels
#define SCREEN_HEIGHT 64     // Altura do display OLED em pixels
#define OLED_RESET -1        // -1 indica que o OLED compartilha o reset do próprio ESP32
#define SCREEN_ADDRESS 0x3C  // Endereço I2C do display OLED

// Cria o objeto 'display' com as dimensões, barramento I2C e pino de reset
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Pinos analógicos (ADC1) onde estão ligados os dois potenciômetros
#define POT1 34
#define POT2 35

// Variáveis para armazenar as leituras instantâneas, somas e médias dos potenciômetros
int LerPot1, LerPot2;
int MediaP1, MediaP2;
int SomaP1 = 0, SomaP2 = 0;

// Vetor de caracteres (string) que guarda o texto formatado antes de enviar ao display
// ATENÇÃO: Veja o aviso de tamanho abaixo do código (16 bytes é pequeno para esse texto!)
char vetor[16];
char vetor1[32];

// Variáveis de controle de tempo sem travar o processador (substitui o delay() comum)
const unsigned long INTERVALO1 = 100; // Intervalo desejado: 100 milissegundos (10x por segundo)
unsigned long ultimoMillis1 = 0;      // Guarda o instante da última execução

// Função de temporizador não-bloqueante de 100ms
bool Delay_100ms()
{
  unsigned long agora = millis();              // Lê o tempo atual (em ms) desde que o ESP32 ligou
  if (agora - ultimoMillis1 >= INTERVALO1)     // Verifica se já passaram 100ms desde a última vez
  {
    ultimoMillis1 = agora; // Atualiza o marcador de tempo para reiniciar a contagem
    return true;           // Avisa que já deu 100ms
  }
  return false;            // Ainda não completou 100ms
}

// Função de configuração inicial da placa, serial, display e pinos
void ConfigPlaca()
{
  Serial.begin(115200); // Inicia a comunicação serial (para debug)

  // Inicializa o OLED; se falhar (fio solto ou endereço errado), trava o programa
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Loop infinito de travamento
  }

  pinMode(POT1, INPUT); // Configura GPIO 34 como entrada
  pinMode(POT2, INPUT); // Configura GPIO 35 como entrada
}

// Função que lê os potenciômetros 20 vezes e tira a média para reduzir ruído elétrico
void Leitura_ADC()
{
  for (int i = 0; i < 20; i++)
  {
    LerPot1 = analogRead(POT1); // Lê valor de 0 a 4095 no POT1
    LerPot2 = analogRead(POT2); // Lê valor de 0 a 4095 no POT2
    SomaP1 = SomaP1 + LerPot1;  // Acumula a leitura na soma do POT1
    SomaP2 = SomaP2 + LerPot2;  // Acumula a leitura na soma do POT2
  }
  MediaP1 = SomaP1 / 20; // Divide por 20 para obter a média do POT1
  MediaP2 = SomaP2 / 20; // Divide por 20 para obter a média do POT2
  SomaP1 = 0;            // Zera o acumulador para o próximo ciclo
  SomaP2 = 0;            // Zera o acumulador para o próximo ciclo
}

// Função que formata os valores médios e desenha no display OLED
void Trans_ADC()
{
  // Agora todo o bloco de escrita fica DENTRO do if (atualiza 10x por segundo)
  if (Delay_100ms())
  {
    // Separa cada potenciômetro em seu próprio vetor (%4d reserva espaço para até 4095)
    sprintf(vetor,  "P1: [%3d]", MediaP1);
    sprintf(vetor1, "P2: [%3d]", MediaP2);

    display.clearDisplay();              // 1. Limpa o buffer
    display.setTextSize(1);              // 2. Tamanho da fonte
    display.setTextColor(SSD1306_WHITE); // 3. Cor: pixels acesos

    display.setCursor(0, 0);             // Linha do título
    display.print("ADC ESP32 OLED");

    display.setCursor(0, 16);            // Linha do POT1
    display.print(vetor);

    display.setCursor(0, 32);            // Linha do POT2
    display.print(vetor1);

    display.display();                   // Envia tudo de uma única vez para a tela
  }
}

void setup()
{
  ConfigPlaca(); // Roda uma única vez ao ligar o ESP32
}

void loop()
{
  Leitura_ADC(); // Faz a leitura e média dos potenciômetros continuamente
  Trans_ADC();   // Atualiza a tela com os valores lidos
}