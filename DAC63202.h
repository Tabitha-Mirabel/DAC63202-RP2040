#ifndef DAC63202_H
#define DAC63202_H

#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

// SPI pins
#define PIN_MISO 16
#define PIN_CS   17
#define PIN_SCK  18
#define PIN_MOSI 19

#define SPI_PORT spi0

// DAC register addresses
#define REG_INTERFACE_CONFIG 0x26
#define REG_COMMON_CONFIG    0x1F

// Timing from datasheet (ns)
#define T_CSS_NS        18
#define T_CSH_NS        10
#define T_CSHIGH_NS     50

#define T_CSS_READ_NS     400
#define T_CSH_READ_NS     400
#define T_CSHIGH_READ_NS  1000
#define delay_tSDODLY_READ()    delay_ns(300)

// DAC constants
#define TABLE_SIZE      256
#define DAC_MAX         4095     // 12-bit DAC

// === Function Prototypes ===
void dac_init(void);
void dac_write_reg(uint8_t reg_addr, uint8_t msb, uint8_t lsb);
void dac_read_reg(uint8_t reg_addr, uint8_t *msb, uint8_t *lsb);

#endif // DAC63202_H
