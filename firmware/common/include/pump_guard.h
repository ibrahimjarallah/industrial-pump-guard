#ifndef PUMP_GUARD_H
#define PUMP_GUARD_H

#include <stdbool.h>

typedef enum
{
    PUMP_GUARD_STATE_STOPPED = 0,
    PUMP_GUARD_STATE_RUNNING,
    PUMP_GUARD_STATE_FAULT
} pump_guard_state_t;

typedef struct
{
    bool sensors_valid;
    bool over_temperature;
    bool run_requested;
} pump_guard_input_t;

/* Evaluate a pump-monitoring state without accessing hardware. */
pump_guard_state_t pump_guard_evaluate(const pump_guard_input_t *input);

#endif /* PUMP_GUARD_H */
