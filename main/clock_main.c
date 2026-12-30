#include <stdio.h>
#include "buttons.h"
#include "alarm.h"
#include "max7219.h"

alarm_t alarm;  // from alarm.h

TaskHandle_t clock_task_handle = NULL;   // for continously updating clock
TaskHandle_t button_task_handle = NULL;  // for handling buttons
TaskHandle_t display_task_handle = NULL; // for handling display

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
    }
}

void display_task(void *arg)
{
    while(1)
    {
        update_display(&alarm);
    }
}

void app_main(void)
{ 
    xTaskCreate(clock_task, "Clock_Task", STACK_SIZE, NULL, CLOCK_PRIORITY, &clock_task_handle);
    xTaskCreate(button_task, "Button_Task", STACK_SIZE, NULL, BUTTON_PRIORITY, &button_task_handle);
    xTaskCreate(display_task, "Clock_Task", STACK_SIZE, NULL, DISPLAY_PRIORITY, &display_task_handle);
}
