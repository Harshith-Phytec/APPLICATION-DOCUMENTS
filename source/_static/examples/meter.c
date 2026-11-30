#include <stdint.h>
#include <string.h>

/* Example: two 16-bit registers encode an IEEE-754 float.
   Confirm word/byte order and scaling with the meter manual. */
float regs_to_float(uint16_t reg_hi, uint16_t reg_lo)
{
    uint32_t bits = ((uint32_t)reg_hi << 16) | reg_lo;
    float result;
    memcpy(&result, &bits, sizeof result);
    return result;
}
