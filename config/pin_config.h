#pragma once
#include "driver/gpio.h"

/* Pocket Pentester — ESP32-S3-WROOM-1 N16R8.
 * Keep all board pin assignments centralized here.
 * Confirm the exact DevKit routing before enabling reserved expansion pins.
 */
#define PIN_OLED_SDA       GPIO_NUM_8
#define PIN_OLED_SCL       GPIO_NUM_9
#define PIN_OLED_ADDR_0    0x3C
#define PIN_OLED_ADDR_1    0x3D

#define PIN_ENCODER_CLK    GPIO_NUM_4
#define PIN_ENCODER_DT     GPIO_NUM_5
#define PIN_ENCODER_SW     GPIO_NUM_6
#define PIN_BTN_BACK       GPIO_NUM_7
#define PIN_BTN_EXTRA      GPIO_NUM_10

#define PIN_PN532_TX       GPIO_NUM_17 /* ESP TX -> PN532 RX */
#define PIN_PN532_RX       GPIO_NUM_18 /* ESP RX <- PN532 TX */
#define PIN_PN532_IRQ      GPIO_NUM_16
#define PIN_PN532_RST      GPIO_NUM_15

/* Reserved; do not initialize until matching hardware is installed. */
#define PIN_IR_TX          GPIO_NUM_21
#define PIN_IR_RX          GPIO_NUM_47
#define PIN_SUBGHZ_SCK     GPIO_NUM_12
#define PIN_SUBGHZ_MISO    GPIO_NUM_13
#define PIN_SUBGHZ_MOSI    GPIO_NUM_11
#define PIN_SUBGHZ_CS      GPIO_NUM_14
#define PIN_SUBGHZ_GDO0    GPIO_NUM_48

#define BUTTON_ACTIVE_LEVEL 0
#define INPUT_PULLUP_ENABLED 1
