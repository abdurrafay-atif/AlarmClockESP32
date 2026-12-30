#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#include <stdbool.h>

#define HR_INIT   12

#define SEC_MAX     59
#define MIN_MAX     59
#define HR_MAX_24   23

typedef struct 
{
    uint8_t hr;
    uint8_t min;
    uint8_t sec;
}
time_clock_t;

// by default 12 hour clock (but internally is always 24 hour clock)
typedef struct 
{
    time_clock_t clock;
    time_clock_t alarm;   // ignores seconds 
    bool display_24;      // if true displays 24 hour clock
    bool display_alarm;   // indicates whether to display clock time or alarm time
}
alarm_t;

// used to send to display
typedef struct
{
    uint8_t hr_msb;
    uint8_t hr_lsb;
    uint8_t min_msb;
    uint8_t min_lsb;
}
clock_digits_t;

// init
void clock_init(time_clock_t *clock);
void alarm_init(time_clock_t *clock);

// updating
void update_sec(time_clock_t *clock);   // ALWAYS RUNNING
void update_min(time_clock_t *clock);   // manual
void update_hr(time_clock_t *clock);    // manual
bool clock_alarm_match(alarm_t *clock); // for buzzer

// converting 24 hr to 12 hr & vice-versa
uint8_t convert_24to12(uint8_t hr);
bool in_pm(uint8_t hr);   // if >= 12

// extract digits
void convert_clock_to_digits(alarm_t *alarm, clock_digits_t *digits);





#endif