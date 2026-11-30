.. START:section:0:0
The path of a meter reading
===========================

.. END:section:0:0

.. START:main_content:0:0
A field meter sends a User Datagram Protocol (UDP) datagram to a collector beyond the mesh. In this
example, a full-function Wi-SUN router relays the reading to the border
router, which connects the Field Area Network (FAN) to the collector's IPv6
network. The collector identifies the meter by its IPv6 source address.

.. figure:: _images/packet-path.png
   :width: 100%
   :alt: Meter to relay to border router over two Wi-SUN radio hops, then to the collector over an IPv6 backhaul.

   A two-hop uplink. Each arrow represents a separate link.

Follow the first transmission
-----------------------------

The meter gives UDP the reading and the collector's port. IPv6 supplies the
source and destination addresses. The meter selects the relay as its next hop.
6LoWPAN (IPv6 over Low-Power Wireless Personal Area Networks) encodes the
packet for radio transmission. The medium access control (MAC) layer addresses this
frame to the relay.

At the relay, IPv6 forwarding selects the next hop toward the border router.
The relay sends a new link-layer frame. On the backhaul, the border router
forwards the packet using the framing of its upstream interface. The
collector's UDP socket receives the original reading.

What changes along the way?
---------------------------

.. list-table::
   :header-rows: 1
   :widths: 34 66

   * - Item
     - What to expect on this route
   * - Reading and UDP ports
     - The same application bytes and ports reach the collector.
   * - IPv6 endpoints
     - The original source is the meter and the final destination is the collector. A router can add an outer header for tunnelling.
   * - Hop limit
     - A forwarding router decrements the hop limit of the IPv6 header it forwards.
   * - MAC addresses
     - On each radio transmission, they identify the sending interface and its immediate receiver.

For the forwarding roles used in this example, see the
`Wi-SUN router guide <https://docs.silabs.com/wisun/2.11.2/wisun-router-ffn/>`_.

.. END:main_content:0:0
