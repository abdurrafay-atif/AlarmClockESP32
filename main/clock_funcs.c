#include "clock.h"

void clock_init(time_clock_t *clock)
{
    clock->hr = 0;
    clock->min = 0;
    clock->sec = 0;
}

void alarm_init(alarm_t *alarm)
{
    clock_init(&alarm->clock);
    clock_init(&alarm->alarm);
    alarm->display_24 = false;
    alarm->display_alarm = false;
}

void update_sec_auto(time_clock_t *clock)
{ 
    clock->sec++;
    if(clock->sec >= SEC_MAX)
    {
        clock->sec = 0;
        clock->min++;
    }
    if(clock->min >= MIN_MAX)
    {
        clock->min = 0;
        clock->hr++;
    }
    if(clock->hr >= HR_MAX_24)
    {
        clock->hr = 0;
    }
}

// update sec to be 0 (manual button press), only when user is on clock display
void update_sec(alarm_t *alarm)
{
    if(!alarm->display_alarm)
    {
        alarm->clock.sec = 0;
    }
}

// updates min but does not update hr if exceeds 59 (goes back to 0)
// this is when user is manually updating
void update_min(alarm_t *alarm)
{
    if(alarm->display_alarm)
    {
        alarm->alarm.min = (alarm->alarm.min + 1) % MIN_MAX + 1;
    }
    else
    {
        alarm->clock.min = (alarm->clock.min + 1) % MIN_MAX;
    }
}

// same idea as above but with hours (24)
void update_hr(alarm_t *alarm)
{
    if(alarm->display_alarm)
    {
        alarm->alarm.hr = (alarm->alarm.hr + 1) % HR_MAX_24;
    }
    else
    {
        alarm->clock.hr = (alarm->clock.hr + 1) % HR_MAX_24;
    }
}

// returns true if alarm & clock have same time
bool clock_alarm_match(alarm_t alarm)
{
    return alarm.clock.hr == alarm.alarm.hr && alarm.clock.min == alarm.alarm.min;
}

// special case: 0 & 12, should be converted to 12
// otherwise it's just hr % 12
uint8_t convert_24to12(uint8_t hr)
{
    return (hr == 0 || hr == HR_MAX_12) ? HR_MAX_12 : hr % HR_MAX_12;
}

bool in_pm(uint8_t hr)
{
    return hr >= HR_MAX_12;
}

void convert_clock_to_digits(alarm_t alarm, clock_digits_t *digits)
{
    time_clock_t time = alarm.display_alarm ? alarm.alarm : alarm.clock;
    uint8_t hr = alarm.display_24 ? time.hr : convert_24to12(time.hr);
    uint8_t min = time.min;
    digits->hr_msb = hr / 10;
    digits->hr_lsb = hr % 10;
    digits->min_msb = min / 10;
    digits->min_lsb = min % 10;
}