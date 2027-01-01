#include "max7219.h"
#include "driver/spi_master.h"

uint8_t sevseg[NUM_LEDS + 1] = {0};
static spi_device_handle_t sevsegs = NULL;

void init_spi() 
{
    esp_err_t ret;

    spi_bus_config_t buscfg = 
    {
        .miso_io_num = -1,
        .mosi_io_num = DIN,
        .sclk_io_num = CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32,
    };

    spi_device_interface_config_t devcfg = 
    {
        .clock_speed_hz = 1000000, 
        .mode = 0,                
        .spics_io_num = CS,
        .queue_size = 1,
        .flags = SPI_DEVICE_HALFDUPLEX,
        .pre_cb = NULL,
        .post_cb = NULL,
    };

    ret = spi_bus_initialize(HOST, &buscfg, SPI_DMA_CH_AUTO); 
    ESP_ERROR_CHECK(ret);

    ret = spi_bus_add_device(HOST, &devcfg, &sevsegs); 
    ESP_ERROR_CHECK(ret);
}

void init_max7219() 
{
    send_data(DISPLAY_TEST, 0);   
    send_data(SCAN_LIMIT, 0x07);  
    send_data(DECODE_MODE, 0x00); 
    send_data(INTENSITY, 0x07);   
    send_data(SHUTDOWN, 1);
}

void send_data(uint8_t addr, uint8_t data) 
{
    uint8_t spi_send[] = {addr, data};

    spi_transaction_t msg = 
    {
        .length = 8 * 2,
        .tx_buffer = spi_send,
    };

    ESP_ERROR_CHECK(spi_device_polling_transmit(sevsegs, &msg));
}

void display_leds() 
{
    for(uint8_t i = 1; i < NUM_LEDS + 1; i++)
    {
        send_data(i, sevseg[i - 1]);
    }
}

void clear_leds()
{
    for(uint8_t i = 0; i < NUM_LEDS; i++)
    {
        sevseg[i] = 0b00000000;
    }
}

// helper function for converting numbers to bit representations of their seven segment
uint8_t convert_num_to_sevseg(uint8_t num)
{
    switch(num)
    {
        case 0: return 0b01111110;
        case 1: return 0b00110000;
        case 2: return 0b01101101;
        case 3: return 0b01111001;
        case 4: return 0b00110011;
        case 5: return 0b01011011;
        case 6: return 0b01011111;
        case 7: return 0b01110000;
        case 8: return 0b01111111;
        case 9: return 0b01110011;
        default: return 0b00000000;
    }
}

void update_display(alarm_t alarm)
{
    clock_digits_t digits;
    convert_clock_to_digits(alarm, &digits);
    sevseg[0] = convert_num_to_sevseg(digits.hr_msb);
    sevseg[1] = convert_num_to_sevseg(digits.hr_lsb);
    sevseg[2] = convert_num_to_sevseg(digits.min_msb);
    sevseg[3] = convert_num_to_sevseg(digits.min_lsb);
}