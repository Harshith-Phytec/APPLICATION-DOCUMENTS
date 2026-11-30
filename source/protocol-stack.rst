Wi-SUN communication stack by layer
===================================

Wi-SUN FAN combines link, IP, routing and admission mechanisms. The following is a functional architecture, not a claim that every vendor firmware splits its tasks into identical software modules.

.. list-table::
   :header-rows: 1

   * - Layer / mechanism
     - Key protocol elements
     - Responsibility
   * - Application / transport
     - UDP, TCP or application-specific service
     - Measurements, commands, business messages and end-to-end ports.
   * - Network / routing
     - IPv6, ICMPv6, RPL
     - Addressing, hop-limit handling, upward and downward routes.
   * - Adaptation
     - 6LoWPAN
     - IPv6 header compression and fragmentation/reassembly on constrained links.
   * - Security / admission
     - 802.1X, EAP-TLS, certificates, network key management
     - Authorise network membership and protect Wi-SUN traffic.
   * - MAC / scheduling
     - IEEE 802.15.4 MAC, frequency-hopping mechanisms
     - Addressing, channel access, schedules, per-hop delivery.
   * - PHY / RF
     - IEEE 802.15.4 SUN PHY modes
     - Bits on the air: channels, modulation, data rate and receiver operation.

Packet encapsulation
--------------------

An example upstream stack path is [application sample] → [UDP payload] → [IPv6 datagram] → [6LoWPAN adapted payload] → [IEEE 802.15.4 MAC frame] → [PHY transmission]. At an intermediate router, the frame is decoded and link-layer processing is repeated for its outgoing hop. At the Border Router, the IPv6 packet is routed toward its backhaul destination.

Addressing and size constraints
-------------------------------

A Wi-SUN router or endpoint requires usable IPv6 addressing and an end-to-end route. IPv6 packet size is not equivalent to MAC payload size: link-layer overhead, security fields and finite physical frame size may require 6LoWPAN compression and fragmentation. Avoid assuming that large application messages fit into a single RF frame or that raw sensor bytes are already IP packets.

Network control traffic
-----------------------

PAN advertisements/configuration messages support network discovery and parameter distribution. Authentication exchanges admit a device. RPL DIO/DAO-class exchanges, as implemented by the relevant FAN stack, help build routes. These are control messages, distinct from a meter’s energy-consumption telemetry.

.. warning::

   Never treat an unencrypted application payload as automatically protected end to end solely because Wi-SUN supplies link-layer security. Sensitive application traffic may need an additional end-to-end security mechanism.

