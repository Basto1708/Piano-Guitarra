# 🎹 Piano-Guitar

Um instrumento musical monofónico para **Arduino Uno**, onde 7 botões tocam as notas de uma escala, um joystick controla a oitava e o *pitch bend*, e um buzzer produz o som.

![Esquema do circuito](assets/schematic.png)

## 📖 Sobre o Projeto

O **Piano-Guitar** é um projeto desenvolvido em **C++** com **PlatformIO** para explorar programação modular e leitura de entradas analógicas e digitais no Arduino Uno.

O funcionamento está organizado em pequenos módulos independentes ligados no `loop()` principal:

- Leitura dos botões das 7 notas da escala (C, D, E, F, G, A, B) com `INPUT_PULLUP`.
- Calibração guiada do joystick no arranque através do Serial Monitor.
- Conversão das leituras analógicas do joystick para percentagens entre `-100%` e `+100%`, com *deadzone* de `5%`.
- Gestão da oitava atual (entre 2 e 6) com indicação visual em 4 LEDs.
- Cálculo contínuo da frequência final em Hz para *pitch bend* (até 2 notas acima ou abaixo).

> ⚠️ **Nota:** A calibração do joystick corre em cada arranque e requer o Serial Monitor a **9600 baud** para seguir as instruções.

> ⚠️ **Nota:** Como o buzzer utiliza a função `tone()` do Arduino Uno, o instrumento é monofónico (apenas uma nota de cada vez).

## ✨ Funcionalidades

- 🔘 **7 botões de nota** (C, D, E, F, G, A, B), ligados entre o pino e `GND` (`INPUT_PULLUP`).
- 🎚️ **5 oitavas** (2 a 6), com controlo por joystick no eixo X (atualização a cada `200 ms` acima de `80%`).
- 🎛️ **Pitch bend progressivo** no eixo Y, com desvio até 2 notas acima ou abaixo da nota tocada (tabela de 39 frequências com 2 notas de *padding* em cada extremo).
- 💡 **Indicador de oitava com 4 LEDs** (a oitava base `4` acende os dois LEDs centrais em conjunto).
- 🧭 **Calibração interativa do joystick** no arranque (centro, direita, esquerda, cima e baixo).
- 🔇 **Deadzone de 5%** para evitar oscilações indesejadas quando o joystick está em repouso.

## 🛠️ Tecnologias Utilizadas

- C++
- Arduino Framework (`arduino`, `atmelavr`)
- PlatformIO
- Hardware: Arduino Uno, 7 botões, joystick analógico, 4 LEDs, buzzer

## 🎮 Controlos

| Ação | Controlo |
|---|---|
| Tocar nota (C, D, E, F, G, A, B) | Pressionar botão (pinos `6`–`12`) |
| Subir / descer oitava | Empurrar joystick no eixo X (`A1`) para a direita / esquerda |
| Pitch bend (agudo / grave) | Empurrar joystick no eixo Y (`A0`) para cima / baixo |
| Botão do joystick (`A2`) | Reservado (ainda não utilizado) |

## 📁 Estrutura do Projeto

```text
Piano-Guitar/
├── assets/
│   ├── flowchart.png          Fluxograma da lógica e do fluxo de sinal
│   └── schematic.png          Esquema elétrico das ligações no Arduino Uno
├── include/
│   ├── buttonListener.h       Declaração da leitura dos botões das notas
│   ├── calibrator.h           Estruturas e funções de calibração do joystick
│   ├── config.h               Declaração dos pinos de hardware
│   ├── octave.h               Declaração do controlo e visualização de oitavas
│   └── pitchBend.h            Declaração do cálculo de frequência e pitch bend
├── src/
│   ├── buttonListener.cpp     Devolve o índice (0..6) do primeiro botão premido ou -1
│   ├── calibrator.cpp         Calibração guiada e conversão de eixos para percentagem
│   ├── config.cpp             Definição dos pinos (botões, buzzer, LEDs e joystick)
│   ├── main.cpp               Setup, calibração inicial e ciclo principal (loop)
│   ├── octave.cpp             Atualização da oitava (2..6) e controlo dos 4 LEDs
│   └── pitchBend.cpp          Tabela de frequências e interpolação linear do bend
├── platformio.ini             Configuração do ambiente PlatformIO (Arduino Uno, 9600 baud)
└── README.md
```

## ⚙️ Como Executar

1. Abrir o projeto no **VS Code** com a extensão **PlatformIO** (ou usar o PlatformIO CLI).
2. Compilar e carregar o código para o Arduino Uno:
   ```bash
   pio run                  # compilar
   pio run -t upload        # enviar para o Arduino Uno
   pio device monitor       # abrir Serial Monitor (9600 baud)
   ```
3. Aguardar 3 segundos no arranque e seguir as instruções de calibração no Serial Monitor:
   - Deixar o joystick em repouso.
   - Empurrar e segurar para a **direita**, **esquerda**, **cima** e **baixo** quando pedido.
4. Tocar as notas nos botões e usar o joystick para mudar de oitava ou aplicar *pitch bend*.

## 📸 Diagramas

### Fluxograma de Sinal

![Fluxograma do Piano-Guitar](assets/flowchart.png)

### Esquema Elétrico

![Esquema do circuito](assets/schematic.png)
> **Nota:** No uso real, o instrumento é tocado de frente para o lado superior da breadboard. Assim, os fios ficam atrás dos botões (fora do caminho das mãos), e da esquerda para a direita as notas seguem a ordem **C → D → E → F → G → A → B** (pinos `6`–`12`) e as oitavas seguem de **2 → 6** (pinos `2`–`5`).

## 🚀 Funções a Implementar / Melhorias Futuras

- Guardar a calibração na **EEPROM** com byte marcador para não precisar de recalibrar em cada arranque (permitindo forçar nova calibração mantendo o botão do joystick premido no boot).
- **Validação da calibração**: rejeitar leituras inválidas ou com amplitude nula e repetir o passo.
- Implementação de um **controlo de volume** utilizando um potenciómetro

## 👤 Autor

Desenvolvido por **Tomás Basto**