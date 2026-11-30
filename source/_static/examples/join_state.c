#include <stdint.h>
#include <stdio.h>

typedef enum {
    JOIN_DISCONNECTED,
    JOIN_DISCOVERY,
    JOIN_AUTHENTICATE,
    JOIN_PAN_CONFIG,
    JOIN_ROUTING,
    JOIN_OPERATIONAL,
    JOIN_FAILED
} join_state_t;

static join_state_t last_state = JOIN_DISCONNECTED;

static const char *name(join_state_t s)
{
    switch (s) {
    case JOIN_DISCOVERY:     return "Discovery";
    case JOIN_AUTHENTICATE:  return "Authenticate";
    case JOIN_PAN_CONFIG:    return "PAN configuration";
    case JOIN_ROUTING:       return "Routing";
    case JOIN_OPERATIONAL:   return "Operational";
    case JOIN_FAILED:        return "Failed";
    default:                 return "Disconnected";
    }
}

void app_join_state_changed(join_state_t state,
                            uint32_t uptime_ms)
{
    if (state != last_state) {
        printf("[%lu ms] join: %s -> %s\n",
               (unsigned long)uptime_ms,
               name(last_state), name(state));
        last_state = state;
    }
}
