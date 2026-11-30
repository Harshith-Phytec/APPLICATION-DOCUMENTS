.. START:section:8:0

Practical Code Examples — PHY Integration
=========================================

.. END:section:8:0

.. START:main_content:8:0

The examples below show how a firmware application can validate PHY settings and interact
with a radio abstraction. They are educational C examples, not a drop-in certified Wi-SUN
FAN stack. Actual radio channel plans, packet formatting, frequency hopping and security
are controlled by the configured Wi-SUN stack and vendor SDK.

Example: Validate PHY Parameters in C
-------------------------------------

.. code-block:: c

   #include <stdbool.h>
   #include <stdint.h>

   typedef struct {
       uint32_t center_frequency_hz;
       uint32_t channel_spacing_hz;
       uint32_t symbol_or_bit_rate;
       int8_t tx_power_dbm;
       uint16_t channel_count;
   } phy_config_t;

   /* Limits here are illustrative lab policy, NOT Wi-SUN limits. */
   bool validate_lab_phy(const phy_config_t *cfg)
   {
       if (cfg == 0) return false;
       if (cfg->center_frequency_hz == 0) return false;
       if (cfg->channel_spacing_hz == 0) return false;
       if (cfg->symbol_or_bit_rate == 0) return false;
       if (cfg->channel_count == 0) return false;
       if (cfg->tx_power_dbm > 10) return false; /* example */
       return true;
   }

How it works: the structure carries candidate radio parameters. The validation function
rejects missing values and enforces an example power-policy limit. The function does not
verify regional channel legality, PHY operating mode, antenna gain or actual radio
support; those checks must come from the product's approved configuration.

.. warning::

   The 10 dBm threshold is only an example software policy and must not be treated as a
   regulatory limit. Use a region-approved Wi-SUN PHY configuration rather than selecting
   arbitrary frequencies and powers.

.. raw:: latex

   \clearpage

Example: Radio Transmit/Receive Workflow
----------------------------------------

.. code-block:: c

   /* SDK-neutral pseudocode: replace radio_* calls using
      the selected EFR32/FG28 radio SDK or Wi-SUN stack API. */
   void radio_application(void)
   {
       if (!radio_init(approved_phy_profile)) return;
       radio_register_rx_callback(on_frame_received);
       radio_start_receive();

       while (1) {
           if (application_has_message()) {
               uint8_t message[128];
               size_t len = application_get_message(message,
                                                    sizeof(message));
               if (len != 0) {
                   wisun_stack_send_ipv6(message, len);
               }
           }
           process_network_events();
       }
   }

In a real FAN application, use the vendor Wi-SUN networking API to send an IP packet. Do
not inject arbitrary raw radio bytes into an active FAN network: the stack is responsible
for MAC framing, hopping schedules, network addressing, routing and security.

.. note::

   The function names in this workflow are intentionally abstract. They describe tasks but
   are not actual SDK API names.

.. END:main_content:8:0
