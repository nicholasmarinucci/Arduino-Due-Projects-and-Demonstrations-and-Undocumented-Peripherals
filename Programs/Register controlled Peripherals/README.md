# Register Controlled Peripherals

Arduino Due demo sketches that control the SAM3X8E chip's peripherals directly through its registers instead of Arduino functions, usually because at the time of writing this
Arduino IDE doesn't have functions for them. Each demo is a single sketch in its own folder, and there are comments at the top of each functions explaining what each register is
to make it very simple to understand.

## Clocks and timers

Changing_Atsam3X8E_Clock_speed_with_PLL
Changes the chip's clock speed by reprogramming the PLL multiplier and divider, the prescaler and the clock source. It prints the resulting speed over serial and blinks the LED to show that serial and timing still work.

Inbuilt_RTC_Demo
Sets the time and date on the built-in real-time clock and prints them over serial every second.

RTT_Demo
Uses the real-time timer to set an alarm. The alarm goes off after 5 seconds, then you type a number into the Serial Monitor to set how many seconds until the next one.

Timer_waveform_mode_demo
Sets up a timer in waveform mode to generate a 1 kHz, 50% duty cycle PWM signal on pin 2 without any CPU work.

Timer_capture_mode_demo
Measures the width of a pulse using a timer's capture mode and prints it in timer ticks. The sketch also generates its own test pulse on pin 3.

## Power modes

Each of these goes to sleep at startup and is woken by an RTT alarm 5 seconds later, after which the LED on pin 13 blinks.

Sleep_...sleep..._mode_demo
Sleep mode. The CPU stops but everything stays powered, and it carries on from where it stopped.

Sleep_...wait..._mode_demo
Wait mode. The main clock and most peripheral clocks stop, but the CPU state is kept, and it carries on from where it stopped.

Sleep_...backup..._mode_demo
Backup mode. Power to the CPU core is switched off, so waking up causes a full reset and the sketch restarts from the beginning. The LED never blinks, because it just goes back to sleep each time.

## Other

Reading_internal_core_temp_of_CPU
Reads the chip's internal temperature sensor through the ADC and prints the temperature in degrees Celsius every 5 seconds.

Software_Reset_Demo
Prints the reason for the last reset, then reboots itself every 5 seconds with a software reset.

TRNG_Demo
Prints a random number from the chip's hardware true random number generator every half second.
