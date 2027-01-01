An ESP32 program which simulates an alarm clock on a 4-digit Seven-Segment Display.

Hardware Needed:
* MAX7219 
* 4-Digit Seven-Segment Display (5641AS-1) => Pins 13, 14, 15 for SPI Communication
* 5 Push-Buttons => Pins 16, 17, 5, 18, 19 for HR, MIN, SEC, MODE, SWITCH_DISPLAY
* LED => Pin 21 (Meridiem, for 12-Hour Clock)
* Piezo Buzzer => Pin 3

I will specify how MAX7219 & SevSegs are mapped later.

To-Do:
* Figure out wiring for MAX7219 onto 4-digit Seven-Segment (fsr it was bugging out on 8x8)
* Figure out piezo buzzer function
* Setup the board
* Debug functionality