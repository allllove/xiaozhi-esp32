#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

// 音频采样率
#define AUDIO_INPUT_SAMPLE_RATE  24000
#define AUDIO_OUTPUT_SAMPLE_RATE 24000

// I2S 音频 - 康小班功放麦克风一体板
#define AUDIO_I2S_GPIO_WS      GPIO_NUM_6   // LRCLK
#define AUDIO_I2S_GPIO_BCLK    GPIO_NUM_7   // BCLK
#define AUDIO_I2S_GPIO_DIN     GPIO_NUM_8   // 麦克风输入
#define AUDIO_I2S_GPIO_DOUT    GPIO_NUM_8   // 音频输出（按你这块模块单数据定义）

// ES8311 I2C 配置，和 OLED 共用一组 I2C
#define AUDIO_CODEC_I2C_SDA_PIN GPIO_NUM_4
#define AUDIO_CODEC_I2C_SCL_PIN GPIO_NUM_5

// 0.96 寸 I2C OLED 128 * 64
#define DISPLAY_WIDTH  128
#define DISPLAY_HEIGHT 64
#define DISPLAY_MIRROR_X false
#define DISPLAY_MIRROR_Y false

// 唤醒对话按键：接到 GPIO0
#define BOOT_BUTTON_GPIO GPIO_NUM_0

// 板载LED，本项目不用，设为 NC（无连接）
#define BUILTIN_LED_GPIO GPIO_NUM_NC

#endif
