An ESP32 program which simulates an alarm clock. I have written most of the code, besides the part involving the buzzer. It is an alarm clock which includes a built-in clock & an alarm; the user can set both via push buttons

The push buttons work as follows:
* HOURS --> Increases by 1 (wrap-around)
* MINUTES --> Increases by 1 (wrap-around)
* SECONDS --> Resets to 0 (only works when in clock display)
* MODE --> Switch between 24 & 12 hour displays
* SWITCH_DISPLAY --> Switches between the clock & alarm setting (need to switch to change specified)

I am planning to include buzzer functionality where when clock = alarm then the buzzer goes off (until not equal)
I will make this more clear once I am done with this project