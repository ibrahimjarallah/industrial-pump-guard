#include "pump_guard.h"

#include <stddef.h>
#include <stdio.h>

static unsigned int tests_run = 0U;
static unsigned int tests_failed = 0U;

static void check_state(const char *test_name,
                        const pump_guard_input_t *input,
                        pump_guard_state_t expected)
{
    const pump_guard_state_t actual = pump_guard_evaluate(input);
    tests_run++;

    if (actual != expected)
    {
        tests_failed++;
        (void)printf("FAIL: %s (expected %d, got %d)\n",
                     test_name,
                     (int)expected,
                     (int)actual);
    }
    else
    {
        (void)printf("PASS: %s\n", test_name);
    }
}

int main(void)
{
    const pump_guard_input_t stopped_input = {
        .sensors_valid = true,
        .over_temperature = false,
        .run_requested = false
    };
    const pump_guard_input_t running_input = {
        .sensors_valid = true,
        .over_temperature = false,
        .run_requested = true
    };
    const pump_guard_input_t invalid_sensor_input = {
        .sensors_valid = false,
        .over_temperature = false,
        .run_requested = true
    };
    const pump_guard_input_t over_temperature_input = {
        .sensors_valid = true,
        .over_temperature = true,
        .run_requested = true
    };

    check_state("valid sensors + no run request => STOPPED",
                &stopped_input,
                PUMP_GUARD_STATE_STOPPED);
    check_state("valid sensors + run request => RUNNING",
                &running_input,
                PUMP_GUARD_STATE_RUNNING);
    check_state("invalid sensor data => FAULT",
                &invalid_sensor_input,
                PUMP_GUARD_STATE_FAULT);
    check_state("over-temperature => FAULT",
                &over_temperature_input,
                PUMP_GUARD_STATE_FAULT);
    check_state("null input => FAULT",
                NULL,
                PUMP_GUARD_STATE_FAULT);

    (void)printf("\nTests run: %u | Failed: %u\n", tests_run, tests_failed);
    return (tests_failed == 0U) ? 0 : 1;
}
