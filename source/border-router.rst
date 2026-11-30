Border Router: responsibilities and internal interfaces
=======================================================

A Wi-SUN Border Router anchors the PAN, advertises PAN parameters, participates in secure commissioning and acts as the routing boundary between the Wi-SUN wireless interface and a backhaul IPv6 network. In RPL-based FAN architectures, the BR is the root of the routing topology. The BR is not itself an HES, billing system or MQTT broker.

Functional blocks
-----------------

.. list-table::
   :header-rows: 1

   * - Block
     - Responsibilities / engineering checks
   * - Wi-SUN PHY + MAC
     - Regional channel plan, PHY operating mode, frequency hopping, per-neighbour radio reception and MAC frame exchange.
   * - PAN management
     - PAN identity/name, discovery advertisements, network configuration and allowed compatibility profile.
   * - Security and admission
     - Trust anchors, certificates, 802.1X/EAP-TLS-related authentication and distribution/management of network keys.
   * - IPv6 + 6LoWPAN
     - 6LoWPAN adaptation at radio links, IPv6 addresses/prefixes, packet compression and MTU constraints.
   * - RPL routing
     - Topology root, DODAG information, route state for downstream reachability and IPv6 forwarding.
   * - Backhaul interface
     - Ethernet, cellular or another IP link; upstream route, firewall and application network reachability.
   * - Management / logging
     - Node join state, neighbours, routing statistics, configuration, security events and diagnostics.

Architecture: data plane and control plane
------------------------------------------

Data plane: application payload → IPv6 packet → 6LoWPAN adaptation → IEEE 802.15.4 MAC frame → RF hop(s) → BR → routed IPv6 backhaul → application service. Control plane: discovery advertisements, authentication, PAN configuration, RPL routing exchanges and MAC scheduling information establish and maintain the path.

BR host and radio co-processor
------------------------------

Many implementations separate Linux/IP management on an MPU or host from a sub-GHz radio processor. A host daemon manages the PAN, network state and IPv6 routing, while a radio co-processor handles time-sensitive RF/MAC functions. The precise host-to-radio transport (for example UART/SPI), command protocol and ownership of stack layers are vendor-specific, not a Wi-SUN universal interface.

.. note::

   For a Linux BR, capture both host-side IP routes/neighbour state and radio-side join/link statistics. A healthy Ethernet connection alone does not demonstrate a functioning PAN.

.. warning::

   Do not connect a Wi-SUN PAN directly to a public network without reviewing IPv6 routing policy, firewall controls, device authentication and application-layer authorisation.

