# Arduino-Due-Projects-and-Demonstrations-and-Undocumented-Peripherals
Arduino Due sketches I wrote: 11 register-level demos (PLL clock speed, timers, RTC, RTT, sleep modes, TRNG), 12 demos (OLED, TFT, USB mouse/keyboard, DAC, 62256 SRAM) and 8 projects (IR remote mouse, 7-segment RTC clock, microphone record and playback, ultrasonic timer capture).

**Quick list of what's in here:***

**Complete projects**
- Controlling a PC mouse with a analog joystick
- Electret microphone recording and playback sketches
- IR Receiver (No libraries, manual decoding of standard NEC IR siganls)
- Multiplexing x4 7 segment displays
- Reading an ultrasonic distance sensor with timer peripheral
- Remote controlling a PC mouse with a IR remote
- RTC peripheral clock on a x4 7 segment display

**Demonstrations**
- 3.5" SPI TFT Display demo
- 128x128 SH1107 OLED display demo
- DAC Demo
- Drawing and animating images on 3.5" TFT display
- Keyboard simulator with native port
- Mouse simulator with native port
- Native TX and RX LED control (simple blinking LEDs, pins are 72 and 73)
- Interfacing with a 62256 SRAM IC]
- SSD 1306 128x32 OLED display demo
- XPT 4026 touchscreen demo/interfacing

**Register controlled peripherals**

__Note: These are the hidden features and stuff in the ATsam3X8E MCU that the Arduino IDE doesn't
have normal functions for, and to use them, you must learn register work. All of these sketches
teach you how to do this, with comments in every one showing what each line of code does, the name
and function of each register, and overall, tries to make such work simper and easier to understand. Some of them make up easy callable functions to easily do the following stuff, as in regular Arduino IDE, you use digitalWrite(), instead of manually setting bits in port registers.__

- Changing ATsam3X8E clock speed and clock source via PLL and PMC registers
- Reading and controlling the inbuilt RTC peripheral
- Reading internal temp sensor inside chip (CPU temp)
- Controlling and using the RTT (Real time timer) peripheral
- Controlling the PMC register and NVIC to put chip to sleep, backup, and CPU off state
- Software resetting board, like the reset button was pressed, done interally
- Controlling the 9 timer channels to capture waveforms and generate PWM independent from the CPU
- Controlling and reading the internal hardware RNG (Random number generator)
