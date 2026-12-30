#ifndef TASK_H
#define TASK_H

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

#define STACK_SIZE        2048

#define CLOCK_PRIORITY    20
#define DISPLAY_PRIORITY  15
#define BUTTON_PRIORITY   10
#define BUZZER_PRIORITY   30

extern TaskHandle_t clock_task_handle;
extern TaskHandle_t button_task_handle;
extern TaskHandle_t display_task_handle;
extern TaskHandle_t buzzer_task_handle = NULL;

#endif