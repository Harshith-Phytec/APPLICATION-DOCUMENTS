.. START:section:0:0

MAC architecture and responsibilities
=====================================

.. END:section:0:0

.. START:main_content:0:0

The PHY turns digital symbols into RF transmissions and receives RF energy as bits. The MAC
sits above the PHY and creates wireless frames, applies link addressing, coordinates channel
access and manages selected reliability and security functions. It is a hop-by-hop service,
not the complete end-to-end network.

.. list-table::
   :header-rows: 1
   :widths: 31 69

   * - Stack level
     - Responsibilities
   * - Application / UDP or TCP
     - Generates application messages and transport data.
   * - IPv6 / 6LoWPAN
     - IP addressing, header compression and adaptation to constrained links.
   * - RPL routing
     - Selects IP-level paths and parent/router relationships.
   * - IEEE 802.15.4 MAC + FAN functions
     - Frames, addresses, information elements, hopping coordination, channel access, ACK/retry and link security.
   * - IEEE 802.15.4g SUN PHY
     - Modulation, radio channel and PHY packet TX/RX.

MAC versus routing
------------------

Assume a sensor sends an IPv6 datagram to the Border Router through two router nodes. The IP
destination remains the Border Router, but each transmitted MAC frame is addressed to the
immediate next-hop neighbour. At every hop the receiving node checks the frame, passes the
payload upward, selects the next hop and builds a new outgoing link-layer frame.

.. warning::

   Do not mistake a MAC acknowledgement from the next-hop radio for confirmation that the
   IPv6 packet reached the Border Router, head-end system or cloud application.

MAC terminology
---------------

.. list-table::
   :header-rows: 1
   :widths: 18 82

   * - Term
     - Meaning
   * - PAN
     - Personal Area Network: a radio network identified by a PAN identifier and FAN configuration.
   * - EUI-64
     - 64-bit extended link-layer identifier. The addressing representation depends on the profile.
   * - PSDU
     - PHY service data unit: the bytes carried by a PHY transmission (often the MAC frame).
   * - MPDU
     - MAC protocol data unit, including MAC header, payload and trailer.
   * - IE
     - Information Element, an extensible MAC field used to carry control or schedule details.
   * - FCS
     - Frame Check Sequence: CRC used for corruption detection.
   * - CCA
     - Clear Channel Assessment: assessment before certain transmissions.

.. END:main_content:0:0
