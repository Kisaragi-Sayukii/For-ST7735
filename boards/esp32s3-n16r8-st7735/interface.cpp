#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

#if defined(HAS_6_BUTTONS)
// Order: Prev, Next, Up, Down, Sel, Esc (all wired to GND)
static DeviceButtons buttonsCfg() { return DeviceButtons{1, 2, 4, 6, 5, 7}; }
#else
static DeviceButtons buttonsCfg() { return DeviceButtons{0}; } // BOOT button
#endif

void _setup_gpio() {
#if defined(HAS_6_BUTTONS)
    hal_buttons_init(buttonsCfg(), 6);
#else
    hal_buttons_init(buttonsCfg(), 1);
#endif

    // Keep every SPI chip-select idle before the first bus access
    const int cs[] = {10, 15, 41, 42};
    for (int pin : cs) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
    }

    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 47;
    bruceConfigPins.irRx = 38;
    bruceConfigPins.rfTx = 39;
    bruceConfigPins.rfRx = 40;
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)9};       // sda, scl
    bruceConfigPins.uart_bus = {(gpio_num_t)44, (gpio_num_t)43};    // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)44, (gpio_num_t)43};     // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)44, (gpio_num_t)43};  // rx, tx

    // SD card and radio modules share one SPI bus: sck, miso, mosi, cs
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)16, (gpio_num_t)17, (gpio_num_t)18, (gpio_num_t)15};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)16, (gpio_num_t)17, (gpio_num_t)18, (gpio_num_t)41, (gpio_num_t)40, GPIO_NUM_NC
    }; // sck,miso,mosi,cs,gdo0,gdo2
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)16, (gpio_num_t)17, (gpio_num_t)18, (gpio_num_t)42, (gpio_num_t)39
    }; // sck,miso,mosi,cs,ce
    bruceConfigPins.outer_bus = {(gpio_num_t)16, (gpio_num_t)17, (gpio_num_t)18, (gpio_num_t)42};
    bruceConfigPins.PN532_bus = bruceConfigPins.outer_bus;
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
#if defined(HAS_6_BUTTONS)
    hal_buttons_poll_6(buttonsCfg(), true);
#else
    hal_buttons_poll_1(buttonsCfg());
#endif
}

void powerOff() {}

void checkReboot() {}
