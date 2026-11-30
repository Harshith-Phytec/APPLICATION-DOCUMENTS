.. START:section:5:0

Practical C examples and validation
===================================

.. END:section:5:0

.. START:main_content:5:0

The two C utilities check a channel index and test membership in an allowed-channel mask.
The Wi-SUN stack handles the hopping sequence, secure joining and MAC scheduling. An
approved regional profile supplies the operating limits.

Channel index to frequency
--------------------------

.. code-block:: c

   #include <stdint.h>
   #include <stdbool.h>

   typedef struct {
       uint32_t first_khz;
       uint32_t spacing_khz;
       uint16_t channel_count;
   } channel_plan_t;

   bool channel_center_khz(const channel_plan_t *p,
                           uint16_t ch, uint32_t *freq_khz)
   {
       if (!p || !freq_khz || !p->spacing_khz ||
           ch >= p->channel_count) return false;
       uint64_t f = (uint64_t)p->first_khz +
                    (uint64_t)ch * p->spacing_khz;
       if (f > UINT32_MAX) return false;
       *freq_khz = (uint32_t)f;
       return true;
   }

This calculation checks channel-index bounds and avoids 32-bit arithmetic overflow. In a
real device, the values should come from an approved regional profile; do not derive
transmit permission from this function.

Checking an allowed-channel mask
--------------------------------

.. code-block:: c

   /* Example convention: a set bit marks an allowed channel. */
   #include <stdbool.h>
   #include <stdint.h>

   bool channel_allowed(const uint8_t *mask,
                        uint16_t channel, uint16_t count)
   {
       if (!mask || channel >= count) return false;
       return (mask[channel / 8] &
               (uint8_t)(1u << (channel % 8))) != 0;
   }

The caller must supply one byte of mask storage for every eight channels, plus one more byte
for any remaining channels. Channel 0 uses the least significant bit of the first byte.

.. warning::

   Some Wi-SUN APIs use inverted mask semantics. These C functions are not substitutes for
   the manufacturer’s validated radio stack and must not be used to drive an RF transmitter
   directly.

.. END:main_content:5:0
