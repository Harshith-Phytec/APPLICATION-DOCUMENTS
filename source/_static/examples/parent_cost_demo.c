#include <stdio.h>
#include <stdbool.h>

typedef struct {
    const char *name;
    float forward_delivery;
    float reverse_delivery;
    float parent_path_cost;
} candidate_t;

static float estimate_etx(float fwd, float rev)
{
    if (fwd <= 0.0f || rev <= 0.0f ||
        fwd > 1.0f || rev > 1.0f) return -1.0f;
    return 1.0f / (fwd * rev);
}

static float route_cost(candidate_t c)
{
    float etx = estimate_etx(c.forward_delivery,
                             c.reverse_delivery);
    return etx < 0.0f ? -1.0f : c.parent_path_cost + etx;
}

int main(void)
{
    candidate_t a = {"Router A", 0.90f, 0.90f, 2.10f};
    candidate_t b = {"Router B", 0.95f, 0.92f, 1.60f};
    const float hysteresis = 0.25f;  /* example only */
    float a_cost = route_cost(a);
    float b_cost = route_cost(b);
    bool switch_to_b = (b_cost >= 0.0f) &&
                       (a_cost - b_cost > hysteresis);
    printf("A=%.2f B=%.2f switch=%s\n", a_cost,
           b_cost, switch_to_b ? "yes" : "no");
    return 0;
}
