#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

// Audio sample rate
#define AUDIO_INPUT_SAMPLE_RATE  24000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

// I2S for Kangxiaoban audio board
#define AUDIO_I2S_GPIO_WS      GPIO_NUM_6   // LRCLK
#define AUDIO_I2S_GPIO_BCLK    GPIO_NUM_7   // BCLK
#define AUDIO_I2S_GPIO_DIN     GPIO_NUM_8   // Mic data in
#define AUDIO_I2S_GPIO_DOUT    GPIO_NUM_8   // Audio out (match your module)

// I2C for ES8311 codec + OLED shared bus
#define AUDIO_CODEC_I2C_SDA_PIN GPIO_NUM_4
#define AUDIO_CODEC_I2C_SCL_PIN GPIO_NUM_5

// 0.96" I2C OLED 128*64
#define DISPLAY_WIDTH  128
#define DISPLAY_HEIGHT 64
#define DISPLAY_MIRROR_X false
#define DISPLAY_MIRROR_Y false

// Chat trigger button, GPIO2 (safe, not strapping)
#define BOOT_BUTTON_GPIO GPIO_NUM_2

// Unused LED
#define BUILTIN_LED_GPIO GPIO_NUM_NC

#endif
