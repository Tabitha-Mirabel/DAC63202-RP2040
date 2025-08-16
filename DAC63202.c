#include "DAC63202.h"

// ns delay helper
static inline void delay_ns(uint32_t ns) {
    uint32_t cycles = (ns + 7) / 8; // 125MHz core = 8 ns per cycle
    for (volatile uint32_t i = 0; i < cycles; i++) {
        __asm volatile("nop" ::: "memory");
    }
}

static void cs_select() {
    gpio_put(PIN_CS, 0);
    delay_ns(T_CSS_NS);
}

static void cs_deselect() {
    delay_ns(T_CSH_NS);
    gpio_put(PIN_CS, 1);
    delay_ns(T_CSHIGH_NS);
}

static void cs_select_read() {
    gpio_put(PIN_CS, 0);
    delay_ns(T_CSS_READ_NS);
}

static void cs_deselect_read() {
    delay_ns(T_CSH_READ_NS);
    gpio_put(PIN_CS, 1);
    delay_ns(T_CSHIGH_READ_NS);
}

// === Public Functions ===

// Initialize SPI and CS
void dac_init(void) {
    spi_init(SPI_PORT, 1000 * 1000); // 1 MHz
    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    // Manual CS
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);
    sleep_ms(10);
}

// Send a 24-bit write (R/W = 0)
void dac_write_reg(uint8_t reg_addr, uint8_t msb, uint8_t lsb) {
    uint8_t tx[3];
    tx[0] = reg_addr & 0x7F; // R/W = 0
    tx[1] = msb;
    tx[2] = lsb;

    cs_select();
    spi_write_blocking(SPI_PORT, tx, 3);
    cs_deselect();
}

// Read a 24-bit register (R/W = 1)
void dac_read_reg(uint8_t reg_addr, uint8_t *msb, uint8_t *lsb) {
    uint8_t tx[3], rx[3];

    // Step 1: Send read command
    tx[0] = reg_addr | 0x80;
    tx[1] = 0x00;
    tx[2] = 0x00;

    cs_select_read();
    spi_write_blocking(SPI_PORT, tx, 3);
    cs_deselect_read();

    sleep_us(1); // tCSHIGH = 1 µs min

    // Step 2: Dummy write
    tx[0] = tx[1] = tx[2] = 0x00;
    cs_select_read();
    spi_write_blocking(SPI_PORT, tx, 3);
    delay_tSDODLY_READ();
    cs_deselect_read();

    // Step 3: Read response
    cs_select_read();
    spi_read_blocking(SPI_PORT, 0x00, rx, 3);
    cs_deselect_read();

    *msb = rx[1];
    *lsb = rx[2];
}
