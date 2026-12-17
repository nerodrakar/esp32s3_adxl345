#include <Arduino.h>
#include <Wire.h>
#include <arduinoFFT.h>
#include <math.h>

// Configuração da FFT
#define SAMPLES 256
#define SAMPLING_FREQ 800.0

double vReal[SAMPLES];
double vImag[SAMPLES];

// Armazena o sinal original
double sinalOriginal[SAMPLES];

// Instantes de aquisição
uint32_t tempos[SAMPLES];

// Intervalo de amostragem em microssegundos
const uint32_t sampling_period_us =
    1000000.0 / SAMPLING_FREQ;

// Comunicação I2C
#define I2C_SDA 6
#define I2C_SCL 7
#define ADXL_ADDR 0x53

// Conversão para o SI
const double ESCALA = 0.0039;
const double GRAVIDADE = 9.80665;

bool accelConectado = false;
unsigned long janela = 0;


// Escrita em registradores
bool escreverRegistrador(uint8_t reg, uint8_t valor) {

  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(reg);
  Wire.write(valor);

  return Wire.endTransmission() == 0;
}


// Leitura do eixo Z
bool readAxisZ(int16_t &z) {

  Wire.beginTransmission(ADXL_ADDR);
  Wire.write(0x36);

  if (Wire.endTransmission(false) != 0)
    return false;

  Wire.requestFrom(ADXL_ADDR, 2, true);

  if (Wire.available() != 2)
    return false;

  uint8_t low = Wire.read();
  uint8_t high = Wire.read();

  z = (int16_t)(low | (high << 8));

  return true;
}


void setup() {

  Serial.begin(115200);

  // Inicialização I2C a 400 kHz
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);

  // Configura a taxa de saída para 800 Hz
  if (!escreverRegistrador(0x2C, 0x0D))
    return;

  // Configura resolução completa
  if (!escreverRegistrador(0x31, 0x08))
    return;

  // Ativa o modo de medição
  if (!escreverRegistrador(0x2D, 0x08))
    return;

  accelConectado = true;

  // Cabeçalho CSV
  Serial.println(
    "janela,tempo_s,az_ms2,"
    "frequencia_hz,amplitude_ms2,"
    "fs_real_hz,pico_hz,omega_rad_s,"
    "jitter_max_us"
  );
}


void loop() {

  if (!accelConectado)
    return;

  // 1. Aquisição das amostras
  uint32_t inicio = micros();

  for (int i = 0; i < SAMPLES; i++) {

    // Mantém o intervalo nominal de aquisição
    while ((uint32_t)(micros() - inicio) <
           i * sampling_period_us) {
    }

    tempos[i] = micros() - inicio;

    int16_t rawZ;

    if (!readAxisZ(rawZ))
      return;

    // Conversão para m/s²
    vReal[i] = rawZ * ESCALA * GRAVIDADE;
    vImag[i] = 0.0;

    // Preserva o sinal antes da FFT
    sinalOriginal[i] = vReal[i];
  }

  // 2. Frequência efetiva de amostragem
  double fsReal =
    (SAMPLES - 1) * 1000000.0 /
    (tempos[SAMPLES - 1] - tempos[0]);

  // Maior desvio do intervalo nominal
  double jitterMax = 0.0;

  for (int i = 1; i < SAMPLES; i++) {

    double intervalo = tempos[i] - tempos[i - 1];

    double desvio =
      fabs(intervalo - sampling_period_us);

    if (desvio > jitterMax)
      jitterMax = desvio;
  }

  ArduinoFFT<double> FFT(
    vReal, vImag, SAMPLES, fsReal
  );

  // 3. Processamento da FFT

  // Remove a componente contínua
  FFT.dcRemoval();

  // Aplica a janela de Hamming
  FFT.windowing(
    FFTWindow::Hamming,
    FFTDirection::Forward
  );

  // Calcula a transformada
  FFT.compute(FFTDirection::Forward);

  // Obtém as magnitudes
  FFT.complexToMagnitude();

  // 4. Normalização da amplitude
  double somaJanela = 0.0;

  for (int i = 0; i < SAMPLES; i++) {

    somaJanela += 0.54 - 0.46 *
      cos(2.0 * PI * i / (SAMPLES - 1));
  }

  for (int i = 0; i <= SAMPLES / 2; i++) {

    double fator = 2.0;

    if (i == 0 || i == SAMPLES / 2)
      fator = 1.0;

    vReal[i] = fator * vReal[i] / somaJanela;
  }

  // 5. Identifica o pico do espectro
  int indicePico = 1;

  for (int i = 2; i <= SAMPLES / 2; i++) {

    if (vReal[i] > vReal[indicePico])
      indicePico = i;
  }

  double peakFrequency = NAN;

  if (vReal[indicePico] > 1e-6) {
    peakFrequency =
      indicePico * fsReal / SAMPLES;
  }

  // Frequência angular
  double omega = 2.0 * PI * peakFrequency;

  // 6. Exportação em CSV
  janela++;

  for (int i = 0; i < SAMPLES; i++) {

    Serial.print(janela);
    Serial.print(",");

    Serial.print(tempos[i] / 1e6, 6);
    Serial.print(",");

    Serial.print(sinalOriginal[i], 6);
    Serial.print(",");

    // Espectro unilateral
    if (i <= SAMPLES / 2) {

      double frequencia = i * fsReal / SAMPLES;

      Serial.print(frequencia, 6);
      Serial.print(",");

      Serial.print(vReal[i], 6);
    } else {
      Serial.print(",");
    }

    Serial.print(",");
    Serial.print(fsReal, 6);

    Serial.print(",");
    Serial.print(peakFrequency, 6);

    Serial.print(",");
    Serial.print(omega, 6);

    Serial.print(",");
    Serial.println(jitterMax, 2);
  }

  delay(500);
}
