# ESP32 PlatformIO Labs

Coleção de **17 projetos práticos de Sistemas Microcontrolados** desenvolvidos para **ESP32 (`esp32doit-devkit-v1`)** utilizando **PlatformIO** e o framework **Arduino** em C++.

## Projetos Incluídos

| Categoria | Projeto | Descrição |
| :--- | :--- | :--- |
| `lcd-i2c` | [`lcd-i2c/lcd-simples`](./lcd-i2c/lcd-simples) | Teste básico de exibição de texto em display LCD 16x2 via I2C |
| `lcd-i2c` | [`lcd-i2c/lcd-centralizado`](./lcd-i2c/lcd-centralizado) | Cálculo de centralização automática de strings no LCD I2C |
| `lcd-i2c` | [`lcd-i2c/lcd-contador-dinamico`](./lcd-i2c/lcd-contador-dinamico) | Contador dinâmico atualizado em tempo real no LCD I2C |
| `lcd-i2c` | [`lcd-i2c/lcd-ondas`](./lcd-i2c/lcd-ondas) | Animação de ondas senoidais com caracteres customizados no LCD I2C |
| `lcd-i2c` | [`lcd-i2c/lcd-pisca-pisca`](./lcd-i2c/lcd-pisca-pisca) | Efeito pisca-pisca de mensagem no display LCD I2C |
| `lcd-i2c` | [`lcd-i2c/lcd-potenciometro`](./lcd-i2c/lcd-potenciometro) | Leitura analógica (ADC) de potenciômetro exibida no LCD I2C |
| `oled-ssd1306` | [`oled-ssd1306/oled-simples`](./oled-ssd1306/oled-simples) | Inicialização e escrita básica em display OLED SSD1306 (128x64 I2C) |
| `oled-ssd1306` | [`oled-ssd1306/oled-barra-carregamento-animada`](./oled-ssd1306/oled-barra-carregamento-animada) | Barra de progresso animada com porcentagem em tempo real no OLED |
| `oled-ssd1306` | [`oled-ssd1306/oled-bolinha-quicando`](./oled-ssd1306/oled-bolinha-quicando) | Animação física simples de bolinha quicando nas bordas do OLED |
| `oled-ssd1306` | [`oled-ssd1306/oled-cartao-boas-vindas`](./oled-ssd1306/oled-cartao-boas-vindas) | Layout gráfico com moldura e texto de boas-vindas no OLED |
| `oled-ssd1306` | [`oled-ssd1306/oled-potenciometro`](./oled-ssd1306/oled-potenciometro) | Leitura ADC de potenciômetro com barra gráfica e tensão no OLED |
| `oled-ssd1306` | [`oled-ssd1306/oled-potenciometro-simples`](./oled-ssd1306/oled-potenciometro-simples) | Versão simplificada de leitura de potenciômetro no OLED |
| `pwm` | [`pwm/pwm-simples`](./pwm/pwm-simples) | Controle de saída PWM básico no ESP32 (LEDC) |
| `pwm` | [`pwm/pwm-potenciometro`](./pwm/pwm-potenciometro) | Controle de duty cycle PWM via potenciômetro com feedback no OLED |
| `timers` | [`timers/delay-500ms-1-led`](./timers/delay-500ms-1-led) | Pisca LED de 500ms utilizando timer de hardware do ESP32 |
| `timers` | [`timers/timer-interrupcao-simples`](./timers/timer-interrupcao-simples) | Rotina de interrupção (ISR) simples com timer de hardware |
| `timers` | [`timers/timers-pisca-led`](./timers/timers-pisca-led) | Controle independente de múltiplos LEDs usando timers de hardware |

## Como Compilar e Enviar para o ESP32

1. Instale o [PlatformIO](https://platformio.org/) (extensão do VS Code ou CLI `pio`).
2. Entre na pasta do projeto desejado:
   ```bash
   cd oled-ssd1306/oled-barra-carregamento-animada
   ```
3. Compile e faça upload para a placa conectada via USB:
   ```bash
   pio run --target upload
   ```
4. (Opcional) Abra o monitor serial:
   ```bash
   pio device monitor -b 115200
   ```

## Hardware de Referência

- **Placa:** DOIT ESP32 DEVKIT V1
- **Barramento I2C padrão (LCD / OLED):** `SDA = GPIO 21`, `SCL = GPIO 22`
- **Displays:** LCD 16x2 I2C (`LiquidCrystal_I2C`) e OLED 0.96" 128x64 (`Adafruit_SSD1306`)
