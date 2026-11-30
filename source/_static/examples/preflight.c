#include <stdbool.h>
#include <stdint.h>

typedef struct {
    const char *network_name;
    uint16_t channel_count;
    bool has_trust_anchor;
    bool has_device_certificate;
    bool has_private_key_reference;
} commission_settings_t;

/* This validates completeness only, not legal RF settings. */
bool commission_preflight(const commission_settings_t *s)
{
    return s && s->network_name && s->network_name[0] &&
           s->channel_count > 0 && s->has_trust_anchor &&
           s->has_device_certificate &&
           s->has_private_key_reference;
}
