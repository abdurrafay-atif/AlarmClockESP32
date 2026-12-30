#ifndef BUTTON_H
#define BUTTON_H

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <driver/gpio.h>
#include <esp_timer.h>
#include "sdkconfig.h"
#include "clock.h"

#define HR_BUTTON                 16
#define MIN_BUTTON                17
#define SEC_BUTTON                5
#define MODE_BUTTON               18    // 24 or 12
#define SWITCH_DISPLAY_BUTTON     19    // display clock or alarm

#define DEBOUNCE_DELAY_US 200000ULL     // debounce delay in microseconds (200 ms)

// interrupt service routine for each button
void IRAM_ATTR hr_button_isr(void *arg);
void IRAM_ATTR min_button_isr(void *arg);
void IRAM_ATTR sec_button_isr(void *arg);
void IRAM_ATTR display_24_button_isr(void *arg);
void IRAM_ATTR switch_display_button_isr(void *arg);

void set_interrupt_button(uint8_t btn);
void set_all_interrupt_buttons();
void handle_buttons();

#endif
