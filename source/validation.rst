.. START:section:6:0

Engineering tests and troubleshooting
=====================================

.. END:section:6:0

.. START:main_content:6:0

Lab verification checklist
--------------------------

- Record board, RF SoC, firmware/SDK version and selected FAN version.

- Record region, PHY mode, channel plan, channel mask and enabled channels.

- Confirm Border Router and node use compatible PAN and security settings.

- Measure joining time and neighbour reachability under a controlled test setup.

- Capture RSSI, packet successes/failures, retries and channel-related diagnostics when available.

- Repeat measurements across different RF conditions; validate full IPv6 application delivery.

Symptoms and checks
-------------------

.. list-table:: Troubleshooting by observed symptom
   :header-rows: 1
   :widths: 31 69

   * - Symptom
     - Likely technical checks
   * - Device never joins
     - Verify region/PHY, allowed channels, PAN discovery and authentication before changing hopping timing.
   * - Joins but packets fail
     - Inspect neighbour timing state, MAC retry outcomes, RSSI and packet error counts.
   * - High latency
     - Check broadcast/async airtime, channel occupancy, route hops and queueing.
   * - Works only near the border router
     - Review antenna losses, link budget, neighbours, route establishment and hidden-node effects.
   * - Partial interoperability
     - Verify FAN release, radio mode, channel-plan compatibility and security provisioning.

Following a smart meter reading
-------------------------------

A meter endpoint sends a usage reading to a nearby Wi-SUN router. The meter’s sender targets
the router’s receive channel using the router’s advertised hopping information. That router
then sends to its next-hop neighbour using the next neighbour’s schedule. Eventually the
packet reaches the Border Router and proceeds over the IP backhaul to the head-end system.
Each RF hop is a separate MAC exchange; there is no single radio channel that carries the
packet for the entire multi-hop route.

.. figure:: _images/meter-path.png
   :width: 100%
   :alt: Meter to router to border router by radio, then to the head-end by IP backhaul.

   Each wireless hop uses the next receiver’s schedule. The border router forwards the reading over the IP backhaul.

.. note::

   For EFR32FG28 development, start with the Silicon Labs Wi-SUN stack configuration and
   diagnostics APIs. Use standalone RAIL experiments only when explicitly testing the PHY
   outside a joined FAN network.

References
----------

- `Wi-SUN Alliance, FAQ and FAN profiles <https://wi-sun.org/faqs/>`__

- `Texas Instruments, Wi-SUN FAN MAC and Frequency Hopping <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/8.33.00.16/exports/docs/ti_wisunfan/html/wisun-stack/MAC.html>`__

- `Silicon Labs, Wi-SUN Stack API <https://docs.silabs.com/wisun/latest/wisun-stack-api/sl-wisun-api>`__

- `Silicon Labs, Wi-SUN Router (FFN) <https://docs.silabs.com/wisun/latest/wisun-router-ffn/>`__

- `TI, Frequency Hopping for Long-Range IoT Networks <https://www.ti.com/lit/wp/swry025/swry025.pdf>`__

.. END:main_content:6:0
