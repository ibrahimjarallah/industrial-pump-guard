#include "pump_guard.h"

#include <stddef.h>

pump_guard_state_t pump_guard_evaluate(const pump_guard_input_t *input)
{
    if (input == NULL)
    {
        return PUMP_GUARD_STATE_FAULT;
    }

    if (!input->sensors_valid || input->over_temperature)
    {
        return PUMP_GUARD_STATE_FAULT;
    }

    if (input->run_requested)
    {
        return PUMP_GUARD_STATE_RUNNING;
    }

    return PUMP_GUARD_STATE_STOPPED;
}
