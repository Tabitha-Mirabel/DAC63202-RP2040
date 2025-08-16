#include <stdio.h>
#include "pico/stdlib.h"
#include "DAC63202.h"

int main() {
    stdio_init_all();
    sleep_ms(500);

    // Init DAC
    dac_init();

    // === DAC63202 configuration sequence ===
    dac_write_reg(0x1C, 0x55, 0x40); // DAC0 nominal code
    dac_write_reg(0x1F, 0x12, 0x01); // Power-up both channels
    dac_write_reg(0x15, 0x08, 0x00); // Gain setting CH0
    dac_write_reg(0x24, 0x01, 0x35); // Configure GPI
    dac_write_reg(0x18, 0x03, 0x06); // Slew settings
    dac_write_reg(0x13, 0xA5, 0x40); // 1.164V ref
    dac_write_reg(0x14, 0x05, 0x00); // 36mV ref
    dac_write_reg(0x03, 0x08, 0x00); // Gain CH1
    dac_write_reg(0x20, 0x00, 0x02); // Save to NVM

    while (1) {
        uint8_t msb, lsb;

        // Enable SDO
        dac_write_reg(REG_INTERFACE_CONFIG, 0x00, 0x01);

        // Read COMMON-CONFIG
        dac_read_reg(REG_COMMON_CONFIG, &msb, &lsb);
        printf("REG_COMMON_CONFIG: 0x%02X 0x%02X\n", msb, lsb);

        dac_read_reg(REG_INTERFACE_CONFIG, &msb, &lsb);
        printf("REG_INTERFACE_CONFIG: 0x%02X 0x%02X\n", msb, lsb);

        dac_read_reg(0x22, &msb, &lsb);
        printf("GEN_STATUS: 0x%02X 0x%02X\n", msb, lsb);

        // Toggle DAC0 output
        dac_write_reg(0x1C, 0x0F, 0xF0);
        sleep_ms(20);
        dac_write_reg(0x1C, 0x00, 0x00);
    }

    return 0;
}
