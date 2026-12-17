# Instrumentação Geotécnica — ESP32-S3 e ADXL345

## Sobre o projeto

Este repositório reúne implementações desenvolvidas para a disciplina de Instrumentação Aplicada à Geotecnia do Programa de Pós-Graduação em Modelagem Matemática e Computacional (PPGMO) da Universidade Federal de Catalão (UFCAT).

O projeto tem como objetivo desenvolver um sistema de medição baseado em acelerômetros MEMS para o monitoramento de estruturas geotécnicas, especialmente barragens.

As simulações são executadas localmente utilizando PlatformIO e Wokwi, com um ESP32-S3 e um modelo personalizado do acelerômetro ADXL345.

## Funcionalidades

- Aquisição de acelerações nos três eixos por comunicação I²C.
- Conversão dos sinais digitais para o Sistema Internacional de Unidades (SI).
- Determinação de velocidades e deslocamentos por integração numérica.
- Compensação das componentes iniciais de aceleração.
- Determinação dos ângulos de inclinação Roll e Pitch.
- Análise espectral pela Transformada Rápida de Fourier (FFT).
- Identificação da frequência dominante e da frequência angular.
- Exportação dos dados em formato CSV.
- Processamento e visualização dos resultados em Python.

## Tecnologias utilizadas

| Tecnologia | Aplicação |
|---|---|
| ESP32-S3 | Microcontrolador |
| ADXL345 | Acelerômetro triaxial virtual |
| C/C++ | Desenvolvimento embarcado |
| Arduino Framework | Programação do microcontrolador |
| PlatformIO | Gerenciamento e compilação do projeto |
| Wokwi | Simulação do circuito eletrônico |
| arduinoFFT | Processamento espectral |
| Python | Processamento dos dados |
| Pandas e NumPy | Análise numérica |
| Matplotlib | Visualização dos resultados |
| Jupyter Notebook | Análise computacional |

## Experimentos

### 1. Velocidade e deslocamento

Determinação das velocidades e dos deslocamentos nos três eixos por integração numérica dos sinais de aceleração, utilizando um esquema de primeira ordem baseado no método de Euler.

### 2. Determinação da inclinação

Cálculo dos ângulos Roll e Pitch a partir das componentes de aceleração, considerando os princípios de funcionamento de inclinômetros baseados em sensores MEMS.

### 3. Análise espectral

Identificação da frequência dominante de um sinal vibracional utilizando FFT, remoção da componente contínua e aplicação da janela de Hamming.

## Configuração da simulação

| Parâmetro | Configuração |
|---|---|
| Microcontrolador | ESP32-S3 |
| Acelerômetro virtual | ADXL345 |
| Comunicação | I²C |
| Endereço I²C | 0x53 |
| SDA | GPIO 6 |
| SCL | GPIO 7 |
| Comunicação serial | 115200 baud |
| Amostragem — integração e inclinação | 10 Hz |
| Amostragem — FFT | 800 Hz |
| Amostras por janela FFT | 256 |

## Como executar

### Pré-requisitos

- Visual Studio Code;
- Extensão PlatformIO IDE;
- Extensão Wokwi for VS Code, devidamente configurada;
- Python 3 e Jupyter Notebook para análise dos resultados.

### Execução da simulação

1. Clone este repositório.
2. Abra o diretório do experimento desejado no Visual Studio Code.
3. Compile o firmware utilizando o comando `pio run`.
4. Pressione `F1` e selecione `Wokwi: Start Simulator`.
5. Acompanhe os dados gerados pelo monitor serial.
6. Exporte os dados em formato CSV para análise.

### Análise dos dados

Instale as dependências Python utilizando:

`pip install numpy pandas matplotlib jupyter`

Execute o notebook `executar.ipynb` para processar os dados, calcular as estatísticas descritivas e gerar os gráficos.

## Limitações

Os ensaios computacionais destinam-se à verificação funcional dos algoritmos implementados. Os resultados simulados não substituem a calibração e a validação metrológica do instrumento físico ADXL346.

## Documentação

- [PlatformIO](https://docs.platformio.org/)
- [Wokwi](https://docs.wokwi.com/)
- [ADXL345 — Datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/ADXL345.pdf)
- [ADXL346 — Datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/ADXL346.pdf)
- [arduinoFFT](https://github.com/kosme/arduinoFFT)

## Contexto acadêmico

**Instituição:** Universidade Federal de Catalão — UFCAT

**Programa:** Modelagem Matemática e Computacional — PPGMO

**Disciplina:** Instrumentação Aplicada à Geotecnia

**Ano:** 2026