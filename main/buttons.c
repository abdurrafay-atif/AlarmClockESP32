#include "buttons.h"
#include "alarm.h"
#include "esp_log.h"

static volatile uint32_t counter = 0;
static volatile uint64_t last_isr_time = 0;
static QueueHandle_t button_queue;             // used to track buttons and allow usage of them one at a time
static button_function_t function = NOTHING;

// the switch button simply changes the button functionality to the next one on the list
static void IRAM_ATTR switch_button_isr(void *arg)
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        counter = (counter + 1) % NUM_FUNCTIONS;
        uint32_t cnt = counter;
        function = (function + 1) % NUM_FUNCTIONS;
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, &cnt, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

// this performs the function the button has been set on (via function_button_event())
static void IRAM_ATTR function_button_isr(void *arg)
{
    uint64_t now = esp_timer_get_time();          // gets current time
    if(now - last_isr_time > DEBOUNCE_DELAY_US)   // checks if surpasses delay
    {
        uint32_t cnt = counter;
        function_button_event();
        BaseType_t higher_priority_task_woken = pdFALSE;                    // not sure what is this
        xQueueSendFromISR(button_queue, &cnt, &higher_priority_task_woken); // sends value (none for this)
        last_isr_time = now;    
        if(higher_priority_task_woken) 
        {
            portYIELD_FROM_ISR();
        }
    }
}

void function_button_event()
{
    switch(function)
    {
        case MOD_HR: update_hr(&alarm); break;
        case MOD_MIN: update_min(&alarm); break;
        case MOD_SEC: update_sec(&alarm); break;
        case MOD_MODE: alarm.display_24 = !alarm.display_24; break;
        case MOD_DISPLAY: alarm.display_alarm = !alarm.display_alarm; break;
        default: break; // do nothing
    }
}

void set_interrupt_button(uint8_t btn)
{
    gpio_config_t io_conf = 
    {
        .intr_type =      GPIO_INTR_POSEDGE, // Rising edge interrupt trigger
        .mode =           GPIO_MODE_INPUT,
        .pin_bit_mask =   (1ULL << btn),
        .pull_down_en =   GPIO_PULLDOWN_DISABLE,
        .pull_up_en =     GPIO_PULLUP_ENABLE
    };
    gpio_config(&io_conf);
}

void set_all_interrupt_buttons()
{
    // setup queue
    button_queue = xQueueCreate(10, sizeof(uint32_t));

    if(button_queue == NULL)
    {
        ESP_LOGE("ERROR", "QUEUE IS NULL");
    }

    // call setting for each button
    set_interrupt_button(SWITCH_BUTTON);
    set_interrupt_button(FUNCTION_BUTTON);

    // Install GPIO ISR service
    gpio_install_isr_service(0);

    // Add ISR handler for button
    gpio_isr_handler_add(SWITCH_BUTTON, switch_button_isr, NULL);
    gpio_isr_handler_add(FUNCTION_BUTTON, function_button_isr, NULL);
}

void handle_buttons()
{ 
    uint32_t button_counter;
    if(xQueueReceive(button_queue, &button_counter, portMAX_DELAY)) 
    {
      printf("Button pressed %lu times.\n", button_counter);
    }
}

