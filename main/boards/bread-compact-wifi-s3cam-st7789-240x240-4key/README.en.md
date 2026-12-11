# XiaoKe 240×240 four-key board (Xiaozhi LCD breadboard wiring)

Board code `bread-compact-wifi-s3cam-st7789-240x240-4key`.

Use the GOOUUU ESP32-S3-CAM N16R8 with a non-touch 240×240 SPI ST7789. The display, microphone and amplifier follow the Xiaozhi AI LCD breadboard tutorial and use the same GPIOs as the Xiaozhi `bread-compact-wifi-lcd` board. Disconnect power before wiring.

| Module | Pins on the ESP32-S3 board |
| --- | --- |
| ST7789 | SCL/SCK → GPIO21, SDA/MOSI → GPIO47, RES → GPIO45, DC → GPIO40, CS → GPIO41, BLK → GPIO42 |
| Buttons | Normally open switches from GPIO38 (up), GPIO0 (center/BOOT) and GPIO39 (down) to GND. RST resets the chip. |
| INMP441 microphone | SCK → GPIO5, WS → GPIO4, SD → GPIO6, L/R → GND |
| MAX98357A amplifier | BCLK → GPIO15, LRC → GPIO16, DIN → GPIO7, SD/SD_MODE → 3V3, GAIN → GND. Connect VIN to 5V or 3V3 and the speaker across SPK+ and SPK−. |
| Onboard OV2640 | Not connected. Its pins conflict with the new audio and display wiring; unplug the camera ribbon if it is attached. |
| Onboard TF slot | Not connected. DAT0 (GPIO40) conflicts with the display DC pin; do not insert a card. Progress is saved to flash. |

Audio uses two separate I²S buses (Simplex): the microphone on GPIO5/4/6 and the amplifier on GPIO15/16/7. Power the display and microphone from 3V3, power the amplifier VIN from 5V (or 3V3 for lower volume), and use a common ground.

The optional BH1750 (0x23) and TMP117 (0x48) modules are also not connected: their I²C pins GPIO4/5 are now used by the microphone. The firmware disables the camera and I²C sensor tasks, so light falls back to the simulated day/night or tank lamp and temperature falls back to the forecast.

For serial installation of the launcher or startup logs, use the USB-C port marked **TTL**. The new wiring no longer uses GPIO19/20, but flashing over TTL is still recommended. Release BOOT for normal startup. If only the backlight lights up, power down and check continuity from SCL to GPIO21, SDA to GPIO47 and BLK to GPIO42.

[Firmware installation and controls](../../../README.en.md)
