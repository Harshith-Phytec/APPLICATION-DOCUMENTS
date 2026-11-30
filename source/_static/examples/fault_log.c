#include <stdint.h>
#include <stdio.h>

typedef enum {
  ST_DISCONNECTED, ST_DISCOVERY, ST_AUTH,
  ST_PAN_CONFIG, ST_ROUTING, ST_OPERATIONAL, ST_FAILED
} stage_t;

static stage_t current = ST_DISCONNECTED;

static const char *stage_name(stage_t s) {
  switch (s) {
    case ST_DISCOVERY: return "discovery";
    case ST_AUTH: return "authentication";
    case ST_PAN_CONFIG: return "pan_configuration";
    case ST_ROUTING: return "routing";
    case ST_OPERATIONAL: return "operational";
    case ST_FAILED: return "failed";
    default: return "disconnected";
  }
}

void log_join_event(stage_t next, uint32_t uptime_ms,
                    int error_code) {
  if (next == current && error_code == 0) return;
  printf("t_ms=%lu old=%s new=%s err=%d\n",
      (unsigned long)uptime_ms, stage_name(current),
      stage_name(next), error_code);
  current = next;
}
