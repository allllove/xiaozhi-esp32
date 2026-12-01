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

// Display: 0.96 inch OLED, 128x64, I2C
// 地址不用纠结：代码会先探 DISPLAY_I2C_ADDR，探不到自动换 0x3C <-> 0x3D
#define DISPLAY_I2C_SDA_PIN GPIO_NUM_3
#define DISPLAY_I2C_SCL_PIN GPIO_NUM_4
#define DISPLAY_I2C_ADDR    0x3D

#define DISPLAY_WIDTH   128
#define DISPLAY_HEIGHT  64
#define DISPLAY_MIRROR_X true
#define DISPLAY_MIRROR_Y true

// 屏的控制器有两种常见型号，参数写法完全一样，只有驱动不同。
// SSD1306：正常能点亮，不用动这里。
// 若上电自检时屏幕能白一下、但画面错位/花屏/有雪花，说明是 SH1106，
// 把下面这行前面的 // 去掉，重新编译烧录即可。
// #define DISPLAY_USE_SH1106

// Button
#define BOOT_BUTTON_GPIO  GPIO_NUM_9

// On-board LED (set to GPIO_NUM_NC if your board has no LED)
#define BUILTIN_LED_GPIO  GPIO_NUM_2

#endif // _BOARD_CONFIG_H_
