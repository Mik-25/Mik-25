#ifndef DW20_BOARD_H
#define DW20_BOARD_H

#include <stdint.h>

/* DW-20 board bring-up configuration.
 * The factory pinout of this watch model is undocumented and can differ
 * between production batches. Every value below must be confirmed against
 * your specific board (see README section "Mappatura pin") before the first
 * flash of the display/accel paths. Defaults follow the most common LeFun
 * Health era nRF52832 wiring, but treat them as a starting hypothesis. */

#define CPU_FREQ_HZ 64000000UL

/* Display: SSD1306 OLED, software SPI */
#define BOARD_OLED_128X64 1
#define BOARD_OLED_SPI_SCK_PORT 0
#define BOARD_OLED_SPI_SCK_PIN  2
#define BOARD_OLED_SPI_MOSI_PORT 0
#define BOARD_OLED_SPI_MOSI_PIN  3
#define BOARD_OLED_SPI_CS_PORT 0
#define BOARD_OLED_SPI_CS_PIN  4
#define BOARD_OLED_DC_PORT 0
#define BOARD_OLED_DC_PIN  5
#define BOARD_OLED_RST_PORT 0
#define BOARD_OLED_RST_PIN  6
#define BOARD_OLED_SPI_DELAY_NOPS 8

/* Accelerometer: KX022 on software I2C */
#define BOARD_ACCEL_I2C_SCL_PORT 0
#define BOARD_ACCEL_I2C_SCL_PIN  7
#define BOARD_ACCEL_I2C_SDA_PORT 0
#define BOARD_ACCEL_I2C_SDA_PIN  8
#define BOARD_ACCEL_I2C_ADDR 0x1E
#define BOARD_ACCEL_I2C_DELAY_NOPS 40

/* Haptic motor */
#define BOARD_VIBRO_PORT 0
#define BOARD_VIBRO_PIN  9

/* User button, active low with pull-up */
#define BOARD_BUTTON_PORT 0
#define BOARD_BUTTON_PIN  11

/* Battery voltage divider on SAADC analog input (0 disables battery read).
 * BOARD_BATT_AIN: 1..8 map to AIN0..AIN7. */
#define BOARD_BATT_AIN 1
#define BOARD_BATT_DIVIDER_NUM 1U
#define BOARD_BATT_DIVIDER_DEN 1U

/* Low frequency clock source: 1 = external 32.768 kHz crystal,
 * 0 = internal RC (fallback is automatic if the crystal is missing). */
#define BOARD_USE_XTAL_LFCLK 1

#endif
