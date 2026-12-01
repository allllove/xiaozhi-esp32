#include "wifi_board.h"
#include "codecs/no_audio_codec.h"
#include "display/display.h"
#include "display/oled_display.h"
#include "application.h"
#include "button.h"
#include "led/single_led.h"
#include "config.h"

#include <esp_log.h>
#include <driver/i2c_master.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_vendor.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <cstdlib>
#include <cstring>

#ifdef DISPLAY_USE_SH1106
#include <esp_lcd_panel_sh1106.h>
#endif

#define TAG "MyC3Lmd2718Board"

class MyC3Lmd2718Board : public WifiBoard {
private:
    i2c_master_bus_handle_t i2c_bus_ = nullptr;
    esp_lcd_panel_io_handle_t panel_io_ = nullptr;
    esp_lcd_panel_handle_t panel_ = nullptr;
    Display* display_ = nullptr;
    Button boot_button_;

    void InitializeI2c() {
        i2c_master_bus_config_t i2c_bus_cfg = {
            .i2c_port = I2C_NUM_0,
            .sda_io_num = DISPLAY_I2C_SDA_PIN,
            .scl_io_num = DISPLAY_I2C_SCL_PIN,
            .clk_source = I2C_CLK_SRC_DEFAULT,
.glitch_ignore_cnt = 7,
            .intr_priority = 0,
            .trans_queue_depth = 0,
            .flags = {
                .enable_internal_pullup = 1,
            },
        };
        ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_bus_cfg, &i2c_bus_));
    }

    // 先探 config.h 里的地址，没应答就自动换另一个常用地址
    uint16_t DetectDisplayAddr() {
        uint16_t addr = DISPLAY_I2C_ADDR;
        if (i2c_master_probe(i2c_bus_, addr, 100) == ESP_OK) {
            ESP_LOGI(TAG, "OLED answered at 0x%02X", addr);
            return addr;
        }
        uint16_t alt = (addr == 0x3C) ? 0x3D : 0x3C;
        if (i2c_master_probe(i2c_bus_, alt, 100) == ESP_OK) {
            ESP_LOGW(TAG, "0x%02X no answer, OLED answered at 0x%02X", addr, alt);
            return alt;
        }
        ESP_LOGE(TAG, "NO i2c device on 0x3C/0x3D - check wiring, VCC(3V3) and GND");
        return addr;
    }

    void InitializeDisplay() {
        uint16_t dev_addr = DetectDisplayAddr();

        esp_lcd_panel_io_i2c_config_t io_config = {};
io_config.dev_addr = dev_addr;
        io_config.scl_speed_hz = 100 * 1000;   // 先 100kHz 求稳，加上拉后可改回 400kHz
        io_config.control_phase_bytes = 1;
        io_config.dc_bit_offset = 6;
        io_config.lcd_cmd_bits = 8;
        io_config.lcd_param_bits = 8;
        io_config.on_color_trans_done = nullptr;
        io_config.user_ctx = nullptr;
        io_config.flags.dc_low_on_data = 0;
        io_config.flags.disable_control_phase = 0;
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus_, &io_config, &panel_io_));

        // 4 脚模块没有 RES 脚，上电复位不干净会花屏，先补一次软件复位
        esp_lcd_panel_io_tx_param(panel_io_, 0xAE, nullptr, 0);  // display off
        esp_lcd_panel_io_tx_param(panel_io_, 0xE2, nullptr, 0);  // software reset
        vTaskDelay(pdMS_TO_TICKS(20));

        esp_lcd_panel_dev_config_t panel_config = {};
        panel_config.reset_gpio_num = GPIO_NUM_NC;
        panel_config.bits_per_pixel = 1;

        esp_lcd_panel_ssd1306_config_t ssd1306_config = {
            .height = static_cast<uint8_t>(DISPLAY_HEIGHT),
};
        panel_config.vendor_config = &ssd1306_config;

#ifdef DISPLAY_USE_SH1106
        ESP_LOGI(TAG, "Using SH1106 driver");
        ESP_ERROR_CHECK(esp_lcd_new_panel_sh1106(panel_io_, &panel_config, &panel_));
#else
        ESP_LOGI(TAG, "Using SSD1306 driver");
        ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(panel_io_, &panel_config, &panel_));
#endif

        bool inited = false;
        for (int attempt = 1; attempt <= 3; attempt++) {
            ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_));
            if (esp_lcd_panel_init(panel_) == ESP_OK) {
                inited = true;
                break;
            }
            ESP_LOGW(TAG, "panel init failed (attempt %d/3)", attempt);
            esp_lcd_panel_io_tx_param(panel_io_, 0xE2, nullptr, 0);
            vTaskDelay(pdMS_TO_TICKS(100));
        }
        if (!inited) {
            ESP_LOGE(TAG, "panel init failed, display disabled");
            display_ = new NoDisplay();
            return;
        }

        ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel_, false));
ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_, true));

        // 上电自检：全屏点亮 200ms 再清屏。
        // 看到白屏说明 I2C 通了；完全没变化说明没通（接线/供电/模块）。
        uint8_t* pattern = static_cast<uint8_t*>(
            malloc(DISPLAY_WIDTH * DISPLAY_HEIGHT / 8));
        if (pattern != nullptr) {
            memset(pattern, 0xFF, DISPLAY_WIDTH * DISPLAY_HEIGHT / 8);
            esp_lcd_panel_draw_bitmap(panel_, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, pattern);
            vTaskDelay(pdMS_TO_TICKS(200));
            memset(pattern, 0x00, DISPLAY_WIDTH * DISPLAY_HEIGHT / 8);
            esp_lcd_panel_draw_bitmap(panel_, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, pattern);
            free(pattern);
        }

        display_ = new OledDisplay(panel_io_, panel_, DISPLAY_WIDTH, DISPLAY_HEIGHT,
                                   DISPLAY_MIRROR_X, DISPLAY_MIRROR_Y);
    }

    void InitializeButtons() {
        boot_button_.OnClick([this]() {
            auto& app = Application::GetInstance();
            if (app.GetDeviceState() == kDeviceStateStarting) {
                EnterWifiConfigMode();
                return;
            }
            app.ToggleChatState();
        });
    }

public:
    MyC3Lmd2718Board() : boot_button_(BOOT_BUTTON_GPIO) {
        InitializeI2c();
        InitializeDisplay();
        InitializeButtons();
    }

    virtual AudioCodec* GetAudioCodec() override {
        static NoAudioCodecDuplex audio_codec(
            AUDIO_INPUT_SAMPLE_RATE, AUDIO_OUTPUT_SAMPLE_RATE,
            AUDIO_I2S_GPIO_BCLK, AUDIO_I2S_GPIO_WS,
            AUDIO_I2S_GPIO_DOUT, AUDIO_I2S_GPIO_DIN);
        return &audio_codec;
    }

    virtual Display* GetDisplay() override {
        return display_;
    }

    virtual Led* GetLed() override {
        static SingleLed led(BUILTIN_LED_GPIO);
        return &led;
    }
};

DECLARE_BOARD(MyC3Lmd2718Board);
