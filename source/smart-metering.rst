Smart energy metering reference architecture
============================================

Scenario: utility meters are distributed across a campus. Meter-side Wi-SUN devices provide IPv6 connectivity, infrastructure FFNs relay traffic and an IP-connected Border Router reaches a Head-End System (HES). The following is a reference design, not a claim that a specific meter model or SDK implements all listed interfaces.

Logical blocks and ownership
----------------------------

.. list-table::
   :header-rows: 1

   * - Block
     - Data handled
     - Engineering interface
   * - Meter / sensor
     - Voltage, current, energy, status or alarms
     - UART / RS-485 / application-dependent protocol
   * - Meter application MCU
     - Poll/parse readings; create telemetry payload
     - Host API into Wi-SUN stack or network co-processor
   * - Wi-SUN FFN or LFN
     - IPv6 endpoint and radio access
     - PHY/MAC/security/IPv6 stack; LFN requires FAN 1.1 parenting
   * - Intermediate FFN
     - Forwards IPv6 packets toward parent / BR
     - Sub-GHz radio and mesh-routing state
   * - Border Router
     - IPv6 mesh-to-backhaul routing and admission
     - Wi-SUN PAN interface + Ethernet/cellular/IP
   * - HES / cloud / dashboard
     - Device records, storage, analytics, user access
     - Application server, authentication, TLS/HTTPS/MQTT as selected

Upstream telemetry walk-through
-------------------------------

1. An application polls an energy meter using its chosen local interface.

2. Firmware validates the reading and creates an application payload with device ID, timestamp and measurement values.

3. A transport protocol carries that message in IPv6 over the Wi-SUN link; 6LoWPAN/MAC/PHY transmit it to the next radio neighbour.

4. Each FFN router performs next-hop forwarding; packets may require multiple RF hops.

5. The BR routes the packet onto the IP backhaul.

6. The server validates the application protocol and records the measurement.

Downlink control walk-through
-----------------------------

An authorised application may send a command to a meter/controller IP endpoint. The BR needs downstream reachability, the selected route must remain available, and the endpoint must accept the application command. Transport success is not equal to physical switching success; the application should report execution status and, for safety-critical actions, provide protective interlocks and audit logs.

Example deployment diagram (logical)
------------------------------------

Meter / sensor → endpoint MCU + Wi-SUN radio → FFN-A → FFN-B → Border Router → Ethernet / LTE → HES / cloud

The endpoint MCU handles local control and application logging. The Border Router provides IPv6 routing at the security boundary.

.. warning::

   A meter-side UART or Modbus frame is NOT automatically a Wi-SUN MAC frame. The host application must encode the reading into a suitable network payload; the Wi-SUN stack handles the wireless link.

