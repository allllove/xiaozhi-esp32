#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

// Audio: LMD2718 (I2S mic) + NS4168 (I2S digital amp), one shared I2S bus
#define AUDIO_I2S_GPIO_BCLK GPIO_NUM_8
#define AUDIO_I2S_GPIO_WS   GPIO_NUM_6
#define AUDIO_I2S_GPIO_DIN  GPIO_NUM_7   // LMD2718 data -> ESP32-C3
#define AUDIO_I2S_GPIO_DOUT GPIO_NUM_5   // ESP32-C3 -> NS4168 DIN

#define AUDIO_INPUT_SAMPLE_RATE  24000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

// Display: 0.96 inch SSD1306 OLED, 128x64, I2C
#define DISPLAY_I2C_SDA_PIN GPIO_NUM_3
#define DISPLAY_I2C_SCL_PIN GPIO_NUM_4
#define DISPLAY_I2C_ADDR    0x3C

#define DISPLAY_WIDTH   128
#define DISPLAY_HEIGHT  64
#define DISPLAY_MIRROR_X true
#define DISPLAY_MIRROR_Y true

// Button
#define BOOT_BUTTON_GPIO  GPIO_NUM_9

// On-board LED (set to GPIO_NUM_NC if your board has no LED)
#define BUILTIN_LED_GPIO  GPIO_NUM_2

#endif // _BOARD_CONFIG_H_

