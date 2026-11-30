.. START:section:6:0

Lab validation and references
=============================

.. END:section:6:0

.. START:main_content:6:0

From a meter to the Border Router
---------------------------------

Suppose an energy meter sends a reading over UART to a Wi-SUN-connected EFR32FG28 node. The
application passes the data to the Wi-SUN networking stack. The stack performs IPv6/6LoWPAN
and MAC processing, determines a next-hop neighbour and transmits according to the approved
radio configuration. An intermediate router may receive the frame, verify it and build a new
per-hop MAC transmission towards the Border Router. The Border Router then forwards IP
traffic over the backhaul to the intended server.

.. code-block:: text

   Energy Meter --UART--> FG28 Application
           -> IPv6 / 6LoWPAN / routing
           -> MAC frame + security + channel schedule
           -> PHY RF hop -> Router FFN (per-hop ACK)
           -> new MAC frame / RF hop -> Border Router
           -> IPv6 backhaul -> HES / application server

Lab checklist
-------------

- Confirm FAN revision, stack version, hardware region and permitted PHY mode.
- Capture TX, RX, CRC, ACK/no-ACK, CCA and retry statistics per neighbour.
- Verify expected PAN identity, neighbour EUI-64s and channel schedule.
- Test one-hop operation before adding multi-hop routers.
- Measure success rate over multiple intervals rather than one packet.
- Compare a MAC ACK with IPv6/application-level confirmation.
- Test recovery after a neighbour/router power cycle or blocked RF path.

Notes for Silicon Labs FG28 development
---------------------------------------

The Silicon Labs Wi-SUN Stack API is intended for a full FAN application; RAIL is a
lower-level radio abstraction useful for controlled PHY/MAC experimentation. Do not assume
RAIL raw transmission is a substitute for authenticated Wi-SUN FAN traffic. Check the exact
Simplicity SDK and Wi-SUN component version to identify supported diagnostics and APIs.

.. warning::

   Do not transmit custom raw MAC frames on a live utility network. Perform packet-format
   experiments only in an authorised lab with suitable RF settings and test network
   credentials.

Technical references
--------------------

- `Texas Instruments, Wi-SUN FAN MAC and Frequency Hopping <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/8.33.00.16/exports/docs/ti_wisunfan/html/wisun-stack/MAC.html>`__
- `Silicon Labs, Wi-SUN security concepts <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`__
- `Silicon Labs, Wi-SUN Configurator <https://docs.silabs.com/wisun/latest/wisun-configurator/>`__
- IEEE 802.15.4 wireless MAC/PHY family and Wi-SUN Alliance FAN specifications (refer to
  licensed applicable revisions).
- `Silicon Labs, Wi-SUN Stack API <https://docs.silabs.com/wisun/latest/wisun-stack-api/>`__

Next document: Wi-SUN Frequency Hopping and Channel Management.

.. END:main_content:6:0
