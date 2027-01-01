#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Matches the existing time.sleep_ms() cap. */
#define SOLAR_OS_SLEEP_MS_MAX 3600000U

typedef enum {
    SOLAR_OS_SLEEP_RESULT_NONE = 0,
    SOLAR_OS_SLEEP_RESULT_TIMER,
    SOLAR_OS_SLEEP_RESULT_EXT1,
    SOLAR_OS_SLEEP_RESULT_KEY,
    SOLAR_OS_SLEEP_RESULT_RTC,
    SOLAR_OS_SLEEP_RESULT_USB,
    SOLAR_OS_SLEEP_RESULT_REJECTED,
    /* Internal: BLE keyboard shutdown deferred the request; the main loop
     * retries it when the keyboard reports ready and completes it then. */
    SOLAR_OS_SLEEP_RESULT_DEFERRED,
} solar_os_sleep_result_t;

static inline bool solar_os_sleep_duration_valid(uint32_t duration_ms)
{
    return duration_ms > 0U && duration_ms <= SOLAR_OS_SLEEP_MS_MAX;
}

/* The call-time gate: USB-Serial/JTAG cannot survive light sleep. */
static inline bool solar_os_sleep_usb_gate(bool usb_host_connected)
{
    return !usb_host_connected;
}

/* One timer enable is shared with the schedule wake, so pick the earlier. */
static inline uint64_t solar_os_sleep_timer_deadline_us(uint64_t app_wake_us,
                                                        bool has_schedule_wake,
                                                        uint64_t schedule_wake_us)
{
    if (app_wake_us == 0U) {
        return has_schedule_wake ? schedule_wake_us : 0U;
    }
    if (has_schedule_wake && schedule_wake_us < app_wake_us) {
        return schedule_wake_us;
    }
    return app_wake_us;
}

static inline bool solar_os_sleep_ext1_has_gpio(uint64_t ext1_status, int gpio)
{
    return gpio >= 0 && gpio < 64 && (ext1_status & (1ULL << gpio)) != 0U;
}

static inline const char *solar_os_sleep_result_name(solar_os_sleep_result_t result)
{
    switch (result) {
    case SOLAR_OS_SLEEP_RESULT_TIMER:
        return "timer";
    case SOLAR_OS_SLEEP_RESULT_EXT1:
        return "ext1";
    case SOLAR_OS_SLEEP_RESULT_KEY:
        return "key";
    case SOLAR_OS_SLEEP_RESULT_RTC:
        return "rtc";
    case SOLAR_OS_SLEEP_RESULT_USB:
        return "usb";
    case SOLAR_OS_SLEEP_RESULT_REJECTED:
    case SOLAR_OS_SLEEP_RESULT_NONE:
    case SOLAR_OS_SLEEP_RESULT_DEFERRED:
    default:
        return "rejected";
    }
}
