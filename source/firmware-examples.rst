.. START:section:5:0

Firmware examples for frame inspection and statistics
=====================================================

.. END:section:5:0

.. START:main_content:5:0

The following examples are portable C teaching aids. They are not a Wi-SUN MAC
implementation and deliberately avoid constructing protected FAN frames. Use the chosen
vendor stack for live FAN MAC processing.

Read the IEEE 802.15.4 Frame Control Field
------------------------------------------

.. code-block:: c

   #include <stdint.h>
   #include <stdbool.h>
   #include <stddef.h>

   typedef struct {
       uint8_t frame_type;
       bool security_enabled;
       bool ack_request;
       bool ie_present;
       uint8_t dst_addr_mode;
       uint8_t src_addr_mode;
   } mac_fcf_info_t;

   /* FCF is 16-bit little-endian in the MAC frame. */
   bool parse_mac_fcf(const uint8_t *frame, size_t len,
                      mac_fcf_info_t *out)
   {
       if (!frame || !out || len < 2) return false;
       uint16_t fcf = (uint16_t)frame[0] |
                      ((uint16_t)frame[1] << 8);
       out->frame_type = (uint8_t)(fcf & 0x7u);
       out->security_enabled = (fcf & (1u << 3)) != 0;
       out->ack_request = (fcf & (1u << 5)) != 0;
       out->ie_present = (fcf & (1u << 9)) != 0;
       out->dst_addr_mode = (uint8_t)((fcf >> 10) & 3u);
       out->src_addr_mode = (uint8_t)((fcf >> 14) & 3u);
       return true;
   }

The code extracts selected FCF bits for inspection. It does not validate the whole frame
version, reserved values, address-field lengths, security header, IEs, FCS or whether a
frame is a permitted Wi-SUN FAN type.

Count local radio events
------------------------

.. code-block:: c

   typedef struct {
       uint32_t rx_ok, rx_crc_bad, tx_ok;
       uint32_t tx_no_ack, cca_busy, tx_retry;
   } mac_diag_t;

   static mac_diag_t g_mac_diag;
   void on_rx_ok(void)   { ++g_mac_diag.rx_ok; }
   void on_crc_error(void){ ++g_mac_diag.rx_crc_bad; }
   void on_no_ack(void)  { ++g_mac_diag.tx_no_ack; }
   void on_cca_busy(void){ ++g_mac_diag.cca_busy; }

.. note::

   The callbacks are placeholders to be connected to real SDK event handlers. A RAIL-only
   application reports radio events; a certified Wi-SUN stack may expose a different MAC
   diagnostic API and may not expose raw frames.

.. END:main_content:5:0
