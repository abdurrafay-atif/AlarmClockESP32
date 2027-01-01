#ifndef BUTTON_H
#define BUTTON_H

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <driver/gpio.h>
#include <esp_timer.h>
#include "sdkconfig.h"
#include "clock.h"

#define SWITCH_BUTTON                 19    // switches button functionality
#define FUNCTION_BUTTON               21    // see ENUM below
#define NUM_FUNCTIONS                 6

#define DEBOUNCE_DELAY_US 200000ULL     // debounce delay in microseconds (200 ms)

typedef enum
{
    NOTHING, 
    MOD_HR, 
    MOD_MIN,
    MOD_SEC, 
    MOD_MODE,   // 24 or 12
    MOD_DISPLAY // clock or alarm
}
button_function_t;

void function_button_event();

void set_interrupt_button(uint8_t btn);
void set_all_interrupt_buttons();
void handle_buttons();

#endif
