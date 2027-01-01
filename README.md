An ESP32 program which simulates an alarm clock on a 4-digit Seven-Segment Display.

Hardware Needed:
* MAX7219 (the one connecting to an 8x8 LED)
* 4-Digit Seven-Segment Display (5641AS-1) => Pins 13, 14, 15 for SPI Communication
* 2 Push-Buttons => Pins 19, 21 (one for switching functions, one for performing function)
* LED => Pin 18 (Meridiem, for 12-Hour Clock; lights up when in P.M.)
* Piezo Buzzer => Pin 5 (buzzes when alarm = clock in terms of time)

Button Functions (in order):
* Change Hour (changes for display selected)
* Change Minute (changes for display selected)
* Reset Seconds to 0 (only for clock)
* Switch Mode (default 12, switch to 24)
* Switch Display (default clock, switch to alarm)

Max7219 & SevSegs are mapped how they are in this tutorial: https://projecthub.arduino.cc/Dziubym/how-to-control-4-digit-7-segment-display-with-max7219-0cd894