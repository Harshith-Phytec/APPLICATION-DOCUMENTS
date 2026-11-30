#include <stdio.h>
#include <stdint.h>

typedef enum {
  JOIN_SELECT_PAN, JOIN_AUTHENTICATE, JOIN_PAN_CONFIG,
  JOIN_ROUTING, JOIN_OPERATIONAL, JOIN_FAILED
} join_state_t;

const char *join_state_name(join_state_t s) {
  switch (s) {
    case JOIN_SELECT_PAN: return "Select PAN";
    case JOIN_AUTHENTICATE: return "Authenticate";
    case JOIN_PAN_CONFIG: return "Acquire PAN Config";
    case JOIN_ROUTING: return "Configure Routing";
    case JOIN_OPERATIONAL: return "Operational";
    default: return "Failed/Unknown";
  }
}

void on_join_state(join_state_t state, uint32_t elapsed_ms) {
  printf("join=%s elapsed=%lu ms\n", join_state_name(state),
         (unsigned long)elapsed_ms);
}

int main(void) {
  on_join_state(JOIN_SELECT_PAN, 0);
  on_join_state(JOIN_AUTHENTICATE, 4200);
  on_join_state(JOIN_PAN_CONFIG, 9800);
  on_join_state(JOIN_ROUTING, 13600);
  on_join_state(JOIN_OPERATIONAL, 20500);
  return 0;
}
