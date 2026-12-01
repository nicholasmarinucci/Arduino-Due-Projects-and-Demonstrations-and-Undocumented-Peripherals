# Complete Projects

A set of finished Arduino Due projects. Each project is a single sketch in its own folder, and the comments in each sketch cover the wiring.

## Projects

Controlling_PC_Mouse_with_analog_joystick
The Due acts as a USB mouse. An analog joystick moves the cursor, and pressing the joystick button left clicks.

Remote_Controlled_Mouse_Native_Port_and_IR
The Due acts as a USB mouse and keyboard controlled by an infrared remote. The remote's buttons move the cursor, left and right click, scroll and toggle a faster speed. It also opens the Windows on-screen keyboard on startup.

IR_Receiver
Decodes NEC infrared remote signals on one pin by timing the pulses, and prints each button's hex code, binary code and name over serial.

Multiplexing_4_7_segment_displays
Shows a number from 0 to 9999 on a 4 digit 7 segment display, driven by multiplexing. Type the number into the Serial Monitor.

RTC_Clock_on_4_7_segment_display_multiplex
A clock on the 4 digit 7 segment display, showing hours and minutes from the Due's built-in RTC with a blinking colon. The time is set in the code. The RTC runs from the chip's internal oscillator, so it is not very accurate.

Electret_Microphone_Record
Records about 15 seconds of audio from an electret microphone and prints the samples over serial at 460800 baud, ready to paste into the playback sketch.

Electret_Microphone_Playback
Plays back the recorded audio samples (about 30 seconds) through a DAC output.

Reading_Ultrasonic_distance_sensor_with_timer_capture_mode
Measures the echo pulse of an ultrasonic sensor using the timer's capture mode, so the hardware does the timing, and prints the pulse width in microseconds and the distance in cm.
