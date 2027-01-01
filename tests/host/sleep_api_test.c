#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "solar_os_sleep.h"

int main(void)
{
    assert(!solar_os_sleep_duration_valid(0U));
    assert(solar_os_sleep_duration_valid(1U));
    assert(solar_os_sleep_duration_valid(SOLAR_OS_SLEEP_MS_MAX));
    assert(!solar_os_sleep_duration_valid(SOLAR_OS_SLEEP_MS_MAX + 1U));

    assert(solar_os_sleep_usb_gate(false));
    assert(!solar_os_sleep_usb_gate(true));

    assert(solar_os_sleep_timer_deadline_us(5000U * 1000U, false, 0U) ==
           5000U * 1000U);
    assert(solar_os_sleep_timer_deadline_us(0U, true, 1234U) == 1234U);
    assert(solar_os_sleep_timer_deadline_us(0U, false, 1234U) == 0U);
    assert(solar_os_sleep_timer_deadline_us(5000U * 1000U, true, 1234U) ==
           1234U);
    assert(solar_os_sleep_timer_deadline_us(1234U, true, 5000U * 1000U) ==
           1234U);
    assert(solar_os_sleep_timer_deadline_us(1234U, true, 1234U) == 1234U);

    assert(!solar_os_sleep_ext1_has_gpio(0U, 0));
    assert(!solar_os_sleep_ext1_has_gpio(1U, -1));
    assert(!solar_os_sleep_ext1_has_gpio(UINT64_MAX, 64));
    assert(solar_os_sleep_ext1_has_gpio(1ULL << 18, 18));
    assert(solar_os_sleep_ext1_has_gpio(1ULL << 15, 15));
    assert(!solar_os_sleep_ext1_has_gpio(1ULL << 18, 15));

    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_TIMER),
                  "timer") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_EXT1),
                  "ext1") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_KEY),
                  "key") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_RTC),
                  "rtc") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_USB),
                  "usb") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_REJECTED),
                  "rejected") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_NONE),
                  "rejected") == 0);
    assert(strcmp(solar_os_sleep_result_name(SOLAR_OS_SLEEP_RESULT_DEFERRED),
                  "rejected") == 0);

    puts("sleep_api_test: PASS");
    return 0;
}
