#ifndef TASK_H
#define TASK_H

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#define STACK_SIZE        2048

#define CLOCK_PRIORITY    20    // clock accuracy is the most important thing
#define DISPLAY_PRIORITY  15    // display is next important
#define BUTTON_PRIORITY   5    
#define BUZZER_PRIORITY   10

extern TaskHandle_t clock_task_handle;
extern TaskHandle_t button_task_handle;
extern TaskHandle_t display_task_handle;
extern TaskHandle_t buzzer_task_handle;

#endif