#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <interface.h>

// Single-wire Touch Control Pins (touchRead values < 25 = touched)
#define TOUCH_NEXT_PIN 13  // T4 (GPIO 13) - താഴേക്ക് / അടുത്തത് (Next)
#define TOUCH_PREV_PIN 14  // T6 (GPIO 14) - മുകളിലേക്ക് / പിന്നിലേക്ക് (Prev)
#define TOUCH_SEL_PIN  27  // T7 (GPIO 27) - സെലക്ട് (OK / Select)
#define TOUCH_ESC_PIN  33  // T8 (GPIO 33) - ബാക്ക് (Back / Esc)
#define BOOT_BTN_PIN   0   // ESP32-ലെ ഇൻബിൽറ്റ് BOOT ബട്ടൺ (Select ആയി പ്രവർത്തിക്കും)

#define TOUCH_THRESHOLD 25

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    pinMode(BOOT_BTN_PIN, INPUT_PULLUP);

    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 2;
    bruceConfigPins.i2c_bus = {(gpio_num_t)21, (gpio_num_t)22};
    bruceConfigPins.rfTx = 21;
    bruceConfigPins.rfRx = 22;
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1};

    // Shared VSPI Bus (SCK=18, MISO=19, MOSI=23)
    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)2
    };
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)4
    }; // sck, miso, mosi, cs(ss)=15, ce=4
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)12
    }; // sck, miso, mosi, cs=12

    bruceConfig.colorInverted = 0; // ST7735-ന് സാധാരണ കളർ ഇൻവേർഷൻ ആവശ്യമില്ല
}

/***************************************************************************************
** Function name: _post_setup_gpio()
** Location: main.cpp
** Description:   second stage gpio setup — runs AFTER tft.init()
***************************************************************************************/
void _post_setup_gpio() {
    // Backlight on
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

/*********************************************************************
** Function: InputHandler
** Handles PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static unsigned long lastTouchTime = 0;
    checkPowerSaveTime();

    if (millis() - lastTouchTime < 220) return;

    // 1. Inbuilt BOOT Button (GPIO 0) as Select
    if (digitalRead(BOOT_BTN_PIN) == LOW) {
        lastTouchTime = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        SelPress = true;
        return;
    }

    // 2. Single-wire Touch Pins
    if (touchRead(TOUCH_NEXT_PIN) < TOUCH_THRESHOLD) {
        lastTouchTime = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        NextPress = true;
    } else if (touchRead(TOUCH_PREV_PIN) < TOUCH_THRESHOLD) {
        lastTouchTime = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        PrevPress = true;
    } else if (touchRead(TOUCH_SEL_PIN) < TOUCH_THRESHOLD) {
        lastTouchTime = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        SelPress = true;
    } else if (touchRead(TOUCH_ESC_PIN) < TOUCH_THRESHOLD) {
        lastTouchTime = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        EscPress = true;
    }
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
**********************************************************************/
void powerOff() { esp_deep_sleep_start(); }

/*********************************************************************
** Function: goToDeepSleep
** location: mykeyboard.cpp
**********************************************************************/
void goToDeepSleep() { esp_deep_sleep_start(); }

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
**********************************************************************/
void checkReboot() {}
