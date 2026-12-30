#include "buttons.h"
#include "alarm.h"

static volatile uint64_t last_isr_time = 0;    // used to keep track of last interrupt
static QueueHandle_t button_queue;             // used to track buttons and allow usage of them one at a time

void IRAM_ATTR hr_button_isr(void *arg);
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        update_hr(&alarm.clock);
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, NULL, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void IRAM_ATTR min_button_isr(void *arg);
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        update_min(&alarm.clock);
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, NULL, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void IRAM_ATTR sec_button_isr(void *arg);
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        if(!alarm.display_alarm) 
        {
            alarm.clock.sec = 0;
        }
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, NULL, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void IRAM_ATTR display_24_button_isr(void *arg);
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        alarm.display_24 = !alarm.display_24;
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, NULL, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void IRAM_ATTR switch_display_button_isr(void *arg);
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        alarm.display_alarm = !alarm.display_alarm;
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, NULL, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void set_interrupt_button(uint8_t btn)
{
    gpio_config_t io_conf = 
    {
        .intr_type = GPIO_INTR_POSEDGE, // Rising edge interrupt trigger
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << btn),
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_ENABLE
    };
    gpio_config(&io_conf);
}

void set_all_interrupt_buttons()
{
    // setup queue
    button_queue = xQueueCreate(10, sizeof(uint32_t));

    // call setting for each button
    set_interrupt_button(HR_BUTTON);
    set_interrupt_button(MIN_BUTTON);
    set_interrupt_button(SEC_BUTTON);
    set_interrupt_button(MODE_BUTTON);
    set_interrupt_button(SWITCH_DISPLAY_BUTTON);

    // Install GPIO ISR service
    gpio_install_isr_service(0);

    // Add ISR handler for button
    gpio_isr_handler_add(HR_BUTTON, hr_button_isr, NULL);
    gpio_isr_handler_add(MIN_BUTTON, min_button_isr, NULL);
    gpio_isr_handler_add(SEC_BUTTON, sec_button_isr, NULL);
    gpio_isr_handler_add(MODE_BUTTON, display_24_button_isr, NULL);
    gpio_isr_handler_add(SWITCH_DISPLAY_BUTTON, switch_display_button_isr, NULL);
}

void handle_buttons()
{ 
    xQueueReceive(button_queue, NULL, portMAX_DELAY);
}

