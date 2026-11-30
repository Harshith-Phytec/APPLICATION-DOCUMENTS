.. START:section:4:0

MAC security and receive processing
===================================

.. END:section:4:0

.. START:main_content:4:0

How a received frame is handled
-------------------------------

#. PHY reports a received packet together with radio metadata such as channel and RSSI.
#. MAC verifies basic frame structure and frame-check results, then parses control/address
   fields.
#. The device decides whether the frame is addressed to it or is an eligible
   broadcast/multicast-related exchange.
#. If MAC security is enabled, the stack checks the security level, key information,
   counters and integrity as applicable.
#. The stack interprets relevant information elements, updates neighbour/schedule state as
   permitted and delivers the accepted payload upward.
#. If the message is an IPv6 datagram for another destination, routing and adaptation layers
   determine the next outbound frame.

What engineers should measure
-----------------------------

.. list-table::
   :header-rows: 1
   :widths: 35 65

   * - Counter or log
     - Why it helps
   * - RX frames / CRC failures
     - Separates received RF frames from corrupted frames.
   * - Security errors / replay failures
     - Indicates key/counter/credential mismatch or suspicious traffic.
   * - CCA busy / access failures
     - Shows congestion or competing transmissions.
   * - TX retries / no-ACK
     - Indicates local link delivery problems.
   * - Neighbour/schedule age
     - Helps detect stale receive timing or disappeared neighbours.
   * - Queue drops
     - Shows traffic overload beyond direct RF loss.

Link security context
---------------------

Wi-SUN FAN authentication uses IEEE 802.1X concepts and EAP-TLS during secure network
admission. After key establishment, link-layer security protects eligible frames using the
profile’s specified AES-CCM* mechanisms and managed keys. This is distinct from TLS/DTLS or
application-layer security above IP.

.. warning::

   Never copy production private keys, certificates, group keys or full unredacted packet
   captures into shared troubleshooting reports. Secure handling and sanitised test
   credentials are essential.

Troubleshooting order
---------------------

Start with PHY settings and RF reception, then verify channel/schedule compatibility, MAC
addressing and acknowledgement, security/counters, neighbour status, RPL routes, IPv6
forwarding and finally application acknowledgements. This ordering avoids misdiagnosing an
RF issue as a cloud problem.

.. END:main_content:4:0
