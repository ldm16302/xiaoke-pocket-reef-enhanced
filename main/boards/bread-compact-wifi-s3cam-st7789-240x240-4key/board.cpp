// SPDX-License-Identifier: MIT
#include "audio_stream.hpp"

namespace reef_board {
namespace {
esp_err_t panelBrightness(esp_lcd_panel_io_handle_t io) {
    constexpr uint8_t adaptive_off=0,maximum=0xff,manual_without_dimming=0x24;
    auto status=esp_lcd_panel_io_tx_param(io,0x55,&adaptive_off,1);
    if(status==ESP_OK) status=esp_lcd_panel_io_tx_param(io,0x51,&maximum,1);
    if(status==ESP_OK) status=esp_lcd_panel_io_tx_param(io,0x53,&manual_without_dimming,1);
    return status;
}
// Xiaozhi LCD breadboard wiring: SPI display on 21/47/45/40/41 with BL on 42,
// INMP441 on 5/4/6 and MAX98357A on 15/16/7. The two I2S buses are separate.
const Hardware config{
    .display={
        .host=SPI2_HOST, .create=esp_lcd_new_panel_st7789,
        .sclk=21, .mosi=47, .cs=41, .dc=40, .reset=45, .backlight=42,
        .mode=0, .hz=20000000, .x_gap=0, .y_gap=80,
        .mirror_x=false, .mirror_y=true, .swap_xy=false, .invert=true, .bgr=false, .backlight_active_low=false, .round=false,
        .after_init=panelBrightness
    },
    .keys={.primary=0, .up=38, .down=39, .back=-1, .exit=0, .primary_alias=-1},
    .audio={
        .codec=AudioCodec::I2sSimplex,
        .bclk=15, .ws=16, .dout=7, .din=6, .mic_bclk=5, .mic_ws=4,
    },
    .open_audio=openRawAudio,
};
}
const Hardware& hardware() { return config; }
}
