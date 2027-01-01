#pragma once

#include <stdlib.h>
#include "sdkconfig.h"
#include "esp_log.h"
#include "clock.h"

// these are the pins interfacing with the LED Dot Matrix
#define CLK         14
#define DIN         13
#define CS          15
#define HOST        SPI2_HOST

#define DECODE_MODE     0x09
#define INTENSITY       0x0A
#define SCAN_LIMIT      0x0B
#define SHUTDOWN        0x0C
#define DISPLAY_TEST    0x0F

#define NUM_LEDS        8

extern uint8_t sevseg[NUM_LEDS + 1];

// interfacing hardware
void init_spi();
void init_max7219();
void send_data(uint8_t addr, uint8_t data);
void display_leds();
void clear_leds();

uint8_t convert_num_to_sevseg(uint8_t num);
void update_display(alarm_t alarm);
