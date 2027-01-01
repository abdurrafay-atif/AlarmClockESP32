#include "buttons.h"
#include "alarm.h"
#include "max7219.h"
#include "tasks.h"
#include "esp_log.h"

#define MERIDIEM_LED  18
#define BUZZER_PIN    5
uint32_t counter = 0;

alarm_t alarm;  // from alarm.h

TaskHandle_t clock_task_handle = NULL;   // for continously updating clock
TaskHandle_t button_task_handle = NULL;  // for handling buttons
TaskHandle_t display_task_handle = NULL; // for handling display
TaskHandle_t buzzer_task_handle = NULL;  // for sounding alarm when alarm == clock

void clock_task(void *arg)
{
    while(1)
    {
        update_sec_auto(&alarm.clock);
        ESP_LOGI("CLOCK", "HR: %d, MIN: %d, SEC: %d", alarm.clock.hr, alarm.clock.min, alarm.clock.sec);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void button_task(void *arg)
{
    while(1)
    {
        handle_buttons();
        vTaskDelay(1000);
    }
}

void display_task(void *arg)
{
    while(1)
    {
        update_display(alarm);
        display_leds();
        gpio_set_level(MERIDIEM_LED, in_pm(alarm.display_alarm ? alarm.alarm.hr : alarm.clock.hr));
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void buzzer_task(void *arg)
{
    while(1)
    {
        gpio_set_level(BUZZER_PIN, clock_alarm_match(alarm));
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{ 
    // init
    init_spi();
    init_max7219();
    clear_leds();
    display_leds();
    alarm_init(&alarm);
    update_display(alarm);
    display_leds();
    set_all_interrupt_buttons();
    gpio_reset_pin(MERIDIEM_LED);
    gpio_reset_pin(BUZZER_PIN);
    gpio_set_direction(MERIDIEM_LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(BUZZER_PIN, GPIO_MODE_OUTPUT);
    // designate tasks
    xTaskCreate(clock_task, "Clock_Task", STACK_SIZE, NULL, CLOCK_PRIORITY, &clock_task_handle);
    xTaskCreate(button_task, "Button_Task", STACK_SIZE, NULL, BUTTON_PRIORITY, &button_task_handle);
    xTaskCreate(display_task, "Clock_Task", STACK_SIZE, NULL, DISPLAY_PRIORITY, &display_task_handle);
    xTaskCreate(buzzer_task, "Buzzer_Task", STACK_SIZE, NULL, BUZZER_PRIORITY, &buzzer_task_handle);
    while(1)
    {
        handle_buttons();
    }
}
