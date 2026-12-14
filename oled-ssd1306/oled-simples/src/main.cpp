#include <Arduino.h>           // Biblioteca base do framework Arduino (obrigatória no PlatformIO)
#include <Adafruit_SSD1306.h>  // Biblioteca que controla o display OLED SSD1306
#include <Wire.h>              // Biblioteca para comunicação I2C (pinos SDA e SCL)

/*
  Pinos I2C padrão no ESP32 DevKit V1:
  GPIO 21 (SDA) -> Dados
  GPIO 22 (SCL) -> Clock
  COMO MUDAR OS PINOS: Se quiser usar outros pinos, chame Wire.begin(PINO_SDA, PINO_SCL);
  antes do display.begin() dentro da função ConfigPlaca().
*/

#define SCREEN_WIDTH 128     // Largura da tela em pixels (mude apenas se usar outro modelo de OLED)
#define SCREEN_HEIGHT 64     // Altura da tela em pixels (se o seu OLED for o modelo fino, mude para 32)
#define OLED_RESET -1        // Pino de reset (-1 indica que o OLED compartilha o reset do próprio ESP32)
#define SCREEN_ADDRESS 0x3C  // Endereço I2C do display (COMO MUDAR: se a tela não ligar, tente 0x3D)

// Cria o objeto 'display' passando largura, altura, barramento I2C (&Wire) e pino de reset
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void ConfigPlaca()
{
  Serial.begin(115200); // Inicia o Monitor Serial a 115200 bps (usado para ver mensagens de erro)

  // Tenta inicializar o display usando a tensão interna (SWITCHCAPVCC) e o endereço I2C
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed")); // Avisa no Monitor Serial se falhar
    for (;;); // Trava o código aqui em loop infinito para não rodar sem o display
  }

  // --- ETAPA 1: LIMPEZA ---
  // Apaga tudo o que estava na memória temporária (buffer) do display (inclusive o logo da Adafruit)
  display.clearDisplay();

  // --- ETAPA 2: TAMANHO DA FONTE ---
  // Define o multiplicador do tamanho da letra (1 = normal, 2 = dobro, 3 = triplo...)
  // COMO MUDAR: Você pode usar 1, 2, 3 ou mais. Pode mudar esse valor no meio do código
  // para ter um título grande e um texto pequeno na mesma tela.
  display.setTextSize(2);

  // --- ETAPA 3: COR DO TEXTO ---
  // Define que os pixels das letras ficarão acesos (branco/azul/amarelo dependendo do seu OLED)
  // COMO MUDAR: Para texto invertido (fundo aceso e letra apagada), use:
  // display.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
  display.setTextColor(SSD1306_WHITE);

  // --- ETAPA 4: POSIÇÃO DO CURSOR (X, Y) ---
  // Posiciona onde o texto começa: X vai de 0 a 127 (esquerda -> direita), Y vai de 0 a 63 (topo -> base)
  display.setCursor(0, 0);

  // --- ETAPA 5: ESCRITA NO BUFFER ---
  // Escreve o texto na memória (ainda não aparece na tela física!)
  // COMO MUDAR: Troque o texto entre aspas ou passe uma variável, ex: display.print(temperatura);
  display.print("Display Oled");

  // --- ETAPA 6 e 7: SEGUNDA LINHA ---
  // Reposiciona o cursor na coluna 0, linha 16 pixels abaixo do topo
  // ATENÇÃO: Com setTextSize(2), "Display Oled" tem 12 letras e passa de 128px, quebrando para a linha Y=16!
  // Se o texto sobrepor, aumente este Y para 32 ou 40, ou diminua o setTextSize para 1.
  display.setCursor(0, 16);
  display.print("128x64");

  // --- ETAPA 8: ATUALIZAÇÃO DA TELA ---
  // Envia tudo o que foi desenhado no buffer de uma vez para a tela física.
  // Sem essa linha, o display continua totalmente preto.
  display.display();
}

void setup()
{
  ConfigPlaca(); // Executa a configuração e desenha a tela inicial uma única vez
}

void loop()
{
  // Vazio porque a mensagem é estática.
  // COMO MUDAR: Para animações ou leituras de sensores, coloque aqui:
  // 1) display.clearDisplay();
  // 2) novos comandos de setCursor() e print();
  // 3) display.display();
}