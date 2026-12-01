# Demonstrations

Small Arduino Due demo sketches for trying out individual parts and features of the board, such as displays, USB mouse and keyboard emulation, the DAC and external SRAM. There are 12 demos, each a single sketch in its own folder. The wiring is noted in the comments of each sketch.

Libraries used: Wire, SPI, Adafruit GFX, Adafruit SH110X, Adafruit SSD1306, ILI9488, XPT2046_Touchscreen, MCUFRIEND_kbv, Mouse and Keyboard.

## OLED

128x128_SH1107_OLED_Display_Demo
A tour of the display functions on a 1.5 inch 128x128 SH1107 OLED on the second I2C bus: text, inverting, shapes, random pixels, a bitmap image, text sizes, scrolling, blinking and contrast changes. It also changes the driver's scan rate and pixel current so the whole screen stays bright.

SSD_1306_128x32_OLED_Display_Demo
The same tour on a 0.91 inch 128x32 SSD1306 OLED.

## TFT (3.5 inch, 480x320)

3.5_480x320_SPI_TFT_Display_Demo
Cycles through a splash screen showing the ILI9488 SPI driver, shapes, lines, pixels, text, inverted colours and backlight brightness changes.

TFT_Touchscreen_XPT4026_Demo
Draws a dot wherever the touchscreen is touched and prints the raw X, Y and pressure readings over serial.

Drawing_Image_480x320_on_TFT_and_animation
Draws a full screen 480x320 landscape picture (mountains and a small hut) on the TFT, then wipes it away in a sweeping animation and draws it again.

## USB (native port)

Mouse_Simulator_Test
The Due acts as a USB mouse and moves the cursor by a random amount every second.

Keyboard_Simulator_Test
The Due acts as a USB keyboard, opens Notepad on Windows and types a message into it.

Native_TX_RX_LED_Control
Blinks the native port's RX and TX LEDs by hand, since they don't blink on their own. The LEDs are active low.

## 62256 SRAM

Writing_data_to_62256
Writes a 32768 byte array into a 62256 (32K x 8) SRAM chip.

Reading_62256_SRAM
Reads the whole 62256 SRAM and prints its contents as hex over the native USB port at 2000000 baud.

Testing_62256_SRAM
Writes a random pattern to the 62256, reads it back and reports the number of errors and the address of each one.

## Other

DAC_Demo
Type a value from 0 to 4095 into the Serial Monitor and DAC0 outputs it at 12 bit resolution.
