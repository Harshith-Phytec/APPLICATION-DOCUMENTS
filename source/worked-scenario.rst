.. START:section:7:0

Worked Engineering Scenario and References
==========================================

.. END:section:7:0

.. START:main_content:7:0

Example: selecting a base PHY for meter communications
------------------------------------------------------

A utility plans to connect electricity meters over a Wi-SUN FAN mesh. The engineer selects
radio hardware, identifies the legal operating band and certified profile for the
deployment region, and chooses a mutually supported robust base FSK operating mode. Border
Router and field nodes are configured consistently before commissioning.

During verification, a nearby meter exchanges frames reliably, but a meter behind concrete
walls exhibits retries and intermittent reception. The team records RSSI, noise and packet
error rate, inspects antenna placement and link margin, and checks whether a
router-capable node provides a better path. Simply increasing TX power is not an
acceptable first response because of regulatory, battery and interference considerations.

What the PHY does—and does not do
---------------------------------

.. list-table::
   :header-rows: 1
   :widths: 50 50

   * - PHY is responsible for
     - PHY is not responsible for
   * - Frequency tuning and physical modulation
     - RPL routing or IPv6 address allocation
   * - Packet synchronization and framing
     - User authentication / certificate policy
   * - RF receive/transmit signal processing
     - Application telemetry schema
   * - Radio-quality measurements and packet decode results
     - Choosing cloud/database architecture

Key takeaways
-------------

- IEEE 802.15.4 SUN PHY provides the radio foundation; Wi-SUN FAN profiles determine interoperable supported combinations.
- FSK and optional OFDM have different robustness, rate and hardware constraints.
- A PHY PPDU surrounds a MAC frame with synchronization and PHY-specific framing.
- Receiver sensitivity, link margin, PER, interference and regulation all matter to practical links.
- The exact supported mode set must be validated for the FAN version, chipset, SDK and region.

Primary references and further reading
--------------------------------------

- `Wi-SUN Alliance — FAQ and technical overview <https://wi-sun.org/faqs/>`__
- `TI — Wi-SUN FAN stack overview (SWRA714) <https://www.ti.com/document-viewer/lit/html/SWRA714>`__
- `TI — FAN PHY and data-rate guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-stack/PHY.html>`__
- `Silicon Labs — Wi-SUN technology and supported devices <https://www.silabs.com/wireless/wi-sun>`__
- `Silicon Labs — SUN PHY configuration using RAIL <https://docs.silabs.com/rail/3.0.4/using-rail-for-802-15-4-applications-with-efr32/02-configure-802-15-4-phys-in-rail>`__
- `Silicon Labs — Wi-SUN mode switching <https://docs.silabs.com/wisun/latest/wisun-mode-switch/>`__

.. seealso::

   Document 06 — Wi-SUN MAC Layer and Wireless Frame Communication: channel access, MAC frame
   fields, acknowledgments and retransmissions.

.. END:main_content:7:0
