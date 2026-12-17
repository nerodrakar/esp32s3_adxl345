
#include "wokwi-api.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

// Endereço I2C e registradores do ADXL345
#define ADXL_ADDR       0x53
#define REG_DEVID       0x00
#define REG_POWER_CTL   0x2D
#define REG_DATA_FORMAT 0x31
#define REG_DATAX0      0x32
#define REG_DATAY0      0x34
#define REG_DATAZ0      0x36

typedef struct {
    i2c_dev_t i2c;

    // Identificadores dos controles
    uint32_t attr_x;
    uint32_t attr_y;
    uint32_t attr_z;

    uint32_t attr_freq;
    uint32_t attr_amp;

    // Memória de registradores
    uint8_t registers[256];

    uint8_t reg_address;
    bool expecting_register;

} chip_state_t;

// Armazena um valor de 16 bits em dois registradores
static void store_axis(chip_state_t *chip,
                       uint8_t reg, int16_t value) {

    uint16_t raw = (uint16_t)value;

    chip->registers[reg] = raw & 0xFF;
    chip->registers[reg + 1] = (raw >> 8) & 0xFF;
}

// Atualiza os valores de aceleração
static void update_acceleration(chip_state_t *chip) {

    if (!(chip->registers[REG_POWER_CTL] & 0x08)) {
        return;
    }

    // Acelerações definidas pelos controles
    int16_t x = (int16_t)attr_read_float(chip->attr_x);
    int16_t y = (int16_t)attr_read_float(chip->attr_y);

    double baseZ = attr_read_float(chip->attr_z);

    // Parâmetros da vibração
    double freq = attr_read_float(chip->attr_freq);
    double amp = attr_read_float(chip->attr_amp);

    // Tempo virtual da simulação em segundos
    double t = get_sim_nanos() / 1e9;

    // Geração do sinal senoidal
    double sinal = baseZ +
        amp * sin(2.0 * 3.141592653589793 * freq * t);

    // Limites do modelo virtual
    if (sinal > 511) sinal = 511;
    if (sinal < -512) sinal = -512;

    int16_t z = (int16_t)round(sinal);

    // Atualiza os registradores
    store_axis(chip, REG_DATAX0, x);
    store_axis(chip, REG_DATAY0, y);
    store_axis(chip, REG_DATAZ0, z);
}

// Inicia uma comunicação I2C
static bool chip_i2c_connect(void *user_data,
                             uint32_t address,
                             bool read) {

    chip_state_t *chip = user_data;

    if (read) {
        update_acceleration(chip);
    } else {
        chip->expecting_register = true;
    }

    return true;
}

// Recebe dados enviados pelo ESP32
static bool chip_i2c_write(void *user_data,
                           uint8_t data) {

    chip_state_t *chip = user_data;

    if (chip->expecting_register) {

        // Primeiro byte: endereço do registrador
        chip->reg_address = data;
        chip->expecting_register = false;

    } else {

        // Próximos bytes: dados dos registradores
        chip->registers[chip->reg_address] = data;
        chip->reg_address++;
    }

    return true;
}

// Envia dados ao ESP32
static uint8_t chip_i2c_read(void *user_data) {

    chip_state_t *chip = user_data;

    uint8_t data = chip->registers[chip->reg_address];

    // Permite a leitura sequencial dos registradores
    chip->reg_address++;

    return data;
}

// Inicialização do componente virtual
void chip_init() {

    chip_state_t *chip = calloc(1, sizeof(chip_state_t));

    // Inicialização dos controles de aceleração
    chip->attr_x = attr_init_float("Controlx", 0);
    chip->attr_y = attr_init_float("Controly", 0);
    chip->attr_z = attr_init_float("Controlz", 256);

    chip->attr_freq = attr_init_float("Frequency", 50);
    chip->attr_amp = attr_init_float("Amplitude", 64);

    // Valores iniciais dos registradores
    chip->registers[REG_DEVID] = 0xE5;
    chip->registers[REG_POWER_CTL] = 0x00;
    chip->registers[REG_DATA_FORMAT] = 0x00;

    // Configuração da comunicação I2C
    const i2c_config_t config = {
        .address = ADXL_ADDR,
        .scl = pin_init("SCL", INPUT_PULLUP),
        .sda = pin_init("SDA", INPUT_PULLUP),
        .connect = chip_i2c_connect,
        .read = chip_i2c_read,
        .write = chip_i2c_write,
        .user_data = chip,
    };

    chip->i2c = i2c_init(&config);

    printf("ADXL345 I2C inicializado!\n");
}
