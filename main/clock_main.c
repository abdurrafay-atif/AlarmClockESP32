#include <stdio.h>
#include "buttons.h"
#include "alarm.h"
#include "max7219.h"

#define MERIDIEM_LED  21
#define BUZZER_PIN    3

alarm_t alarm;  // from alarm.h

TaskHandle_t clock_task_handle = NULL;   // for continously updating clock
TaskHandle_t button_task_handle = NULL;  // for handling buttons
TaskHandle_t display_task_handle = NULL; // for handling display
TaskHandle_t buzzer_task_handle = NULL;  // for sounding alarm when alarm == clock

void clock_task(void *arg)
{
    while(1)
    {
        update_sec(&alarm.clock);
        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}

void button_task(void *arg)
{
    while(1)
    {
        handle_buttons();
        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}

void display_task(void *arg)
{
    while(1)
    {
        update_display(&alarm);
        // do not use if on alarm display
        gpio_set_level(alarm.display_alarm ? 0 : in_pm(alarm.display_alarm ? alarm.clock.hr : alarm.alarm.hr));
        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}

void buzzer_task(void *arg)
{
    while(1)
    {
        gpio_set_level(BUZZER_PIN, clock_alarm_match(alarm));
        vTaskDelay(1000 / portTICK_RATE_MS);
    }
}

void app_main(void)
{ 
    xTaskCreate(clock_task, "Clock_Task", STACK_SIZE, NULL, CLOCK_PRIORITY, &clock_task_handle);
    xTaskCreate(button_task, "Button_Task", STACK_SIZE, NULL, BUTTON_PRIORITY, &button_task_handle);
    xTaskCreate(display_task, "Clock_Task", STACK_SIZE, NULL, DISPLAY_PRIORITY, &display_task_handle);
    xTaskCreate(buzzer_task, "Buzzer_Task", STACK_SIZE, NULL, BUZZER_PRIORITY, &buzzer_task_handle);
}
