#include "oled_ssd1306.h"
#include "gfx.h"
#include "spi_sw.h"
#include "gpio.h"
#include "delay.h"
#include "board/dw20_board.h"

#define SSD1306_W 128
#define SSD1306_H 64

static const spi_sw_t oled_bus = {
    BOARD_OLED_SPI_SCK_PORT, BOARD_OLED_SPI_SCK_PIN,
    BOARD_OLED_SPI_MOSI_PORT, BOARD_OLED_SPI_MOSI_PIN,
    BOARD_OLED_SPI_CS_PORT, BOARD_OLED_SPI_CS_PIN,
    BOARD_OLED_SPI_DELAY_NOPS
};

static void oled_command(uint8_t cmd)
{
    const gpio_pin_t dc = {BOARD_OLED_DC_PORT, BOARD_OLED_DC_PIN};

    gpio_write(dc, 0);
    spi_sw_write(&oled_bus, &cmd, 1U);
}

static void oled_command2(uint8_t cmd, uint8_t arg)
{
    oled_command(cmd);
    oled_command(arg);
}

static void oled_reset(void)
{
    const gpio_pin_t rst = {BOARD_OLED_RST_PORT, BOARD_OLED_RST_PIN};

    gpio_write(rst, 1);
    delay_ms(10);
    gpio_write(rst, 0);
    delay_ms(10);
    gpio_write(rst, 1);
    delay_ms(10);
}

void oled_init(void)
{
    spi_sw_init(&oled_bus);
    gpio_out_init((gpio_pin_t){BOARD_OLED_DC_PORT, BOARD_OLED_DC_PIN}, 0);
    gpio_out_init((gpio_pin_t){BOARD_OLED_RST_PORT, BOARD_OLED_RST_PIN}, 1);
    oled_reset();

    oled_command(0xAE);
    oled_command2(0xD5, 0x80);
    oled_command2(0xA8, 0x3F);
    oled_command2(0xD3, 0x00);
    oled_command(0x40);
    oled_command2(0x8D, 0x14);
    oled_command2(0x20, 0x00);
    oled_command(0xA1);
    oled_command(0xC8);
    oled_command2(0xDA, 0x12);
    oled_command2(0x81, 0xCF);
    oled_command2(0xD9, 0xF1);
    oled_command2(0xDB, 0x40);
    oled_command(0xA4);
    oled_command(0xA6);
    oled_display(1);
}

void oled_display(int on)
{
    oled_command(on != 0 ? 0xAF : 0xAE);
}

void oled_flush(void)
{
    const gpio_pin_t dc = {BOARD_OLED_DC_PORT, BOARD_OLED_DC_PIN};
    const uint8_t *fb = gfx_buffer();

    oled_command(0x21);
    oled_command(0x00);
    oled_command(0x7F);
    oled_command(0x22);
    oled_command(0x00);
    oled_command(0x07);
    gpio_write(dc, 1);
    spi_sw_write(&oled_bus, fb, (uint32_t)SSD1306_W * SSD1306_H / 8U);
}

void oled_test_pattern(void)
{
    gfx_clear();
    gfx_frame_rect(0, 0, GFX_W, GFX_HEIGHT);
    gfx_char(2, 2, '0', 1);
    (void)gfx_string(10, 2, "12345678", 1);
    (void)gfx_string(10, 10, "0:.-+%", 1);
    gfx_fill_rect(100, 40, 10, 10);
    oled_flush();
}
