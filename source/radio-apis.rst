.. START:section:9:0

SDK-Specific Radio APIs and Lab Testing
=======================================

.. END:section:9:0

.. START:main_content:9:0

Silicon Labs RAIL — Relevant API Concepts
-----------------------------------------

For a standalone radio experiment on supported EFR32 hardware, Silicon Labs RAIL provides
radio-level transmit and receive APIs. Depending on the SDK release, APIs and types may
have different names. RAIL direct-radio testing is different from running a complete
Wi-SUN FAN stack.

.. code-block:: c

   /* RAIL 2.x-style API references — illustrative only.
      Requires a real RAIL_Handle_t and Radio Configurator setup. */

   /* Populate the FIFO before starting a transmission. */
   RAIL_SetTxFifo(railHandle, txBuffer, txLength, txFifoSize);
   RAIL_StartTx(railHandle, channel,
                RAIL_TX_OPTIONS_DEFAULT, NULL);

   /* Receive on a configured channel. */
   RAIL_StartRx(railHandle, channel, NULL);

   /* Handle TX/RX events in the registered RAIL callback. */

Before adapting this code: confirm the installed RAIL major version; generate a supported
radio configuration for the target chip; initialise the RAIL handle; set up buffers, event
callbacks and scheduler options; and check return status. The code deliberately omits
those board-specific steps and should not be pasted into a project unchanged.

.. warning::

   RAIL PHY experimentation does not replace Wi-SUN FAN packet formatting, joining, key
   management, channel hopping, IPv6 or RPL. For an operational Wi-SUN mesh, use the complete
   vendor FAN stack.

.. raw:: latex

   \clearpage

Example: Basic Receiver Quality Log
-----------------------------------

.. code-block:: c

   #include <stdio.h>
   #include <stdint.h>

   void log_rx_quality(int16_t rssi_dbm, uint32_t crc_errors,
                       uint32_t packets_ok)
   {
       printf("RX RSSI=%d dBm, good=%lu, CRC errors=%lu\n",
              (int)rssi_dbm, (unsigned long)packets_ok,
              (unsigned long)crc_errors);
   }

Log RSSI together with packet count, CRC failures, active PHY mode, channel and traffic
conditions. RSSI by itself is not a full measure of link quality. PHY success must also be
confirmed with packet delivery statistics and application-level observations.

Recommended Lab Verification Sequence
-------------------------------------

- Verify the exact EFR32 device, board, region, Wi-SUN FAN version and SDK release.
- Configure a vendor-supported PHY mode and permitted channels.
- Confirm the selected transmit power against board and regional constraints.
- Run a controlled radio TX/RX test on two boards and record the PHY mode.
- Record RSSI, received packet counts and CRC errors over repeated trials.
- Switch to the complete Wi-SUN stack and verify joining, IPv6 reachability and end-to-end transfer.

Code References
---------------

- `Silicon Labs RAIL Packet TX <https://docs.silabs.com/rail/2.14/rail-api/packet-tx>`__
- `Silicon Labs RAIL Receive <https://docs.silabs.com/rail/2.14/rail-api/receive>`__
- `Silicon Labs RAIL Data Management <https://docs.silabs.com/rail/3.1.0/rail-api/data-management>`__

.. note::

   RAIL API documentation links above cover different SDK versions. Select a single installed
   SDK version and use only its matching headers and API references.

.. END:main_content:9:0
