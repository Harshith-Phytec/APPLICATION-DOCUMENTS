Network formation: commissioning sequence
=========================================

The exact state names, API callbacks and packet captures depend on the chosen stack. The following sequence is a simplified architecture-level model that maps well to documented FAN implementations.

1. BR boots, configures regional PHY/channel parameters, PAN identity, credentials, backhaul and routing services.

2. An FFN or LFN scans available channels and discovers candidate PANs through advertisement/solicitation exchanges.

3. The node evaluates compatible PAN/profile parameters and selects a suitable network.

4. The node performs authenticated admission using the configured security framework and trust anchors.

5. The node acquires current PAN configuration (timing, channel and operational information).

6. The FFN establishes IPv6/routing state, discovers prospective parents and selects suitable upstream connectivity. An LFN attaches through its compatible parent.

7. The application becomes operational only after link, security, IP addressing and routing prerequisites are satisfied.

Join state versus device usability
----------------------------------

.. list-table::
   :header-rows: 1

   * - Observed state
     - Technical implication
     - Follow-up check
   * - Radio scan succeeds
     - At least some RF advertisements heard
     - PAN name, mode, channel/profile
   * - Authentication succeeds
     - Device identity accepted
     - Trust chain and current keys
   * - Configuration acquired
     - Network operation parameters received
     - Clock/schedule and FAN profile
   * - Parent selected / route formed
     - Upstream forwarding possible in principle
     - IPv6 addresses, RPL route, ping/UDP
   * - Operational / connected
     - Stack reports joined
     - End-to-end app packet and reverse path

RPL routing and IPv6 prefix
---------------------------

In a RPL topology, the BR acts as DODAG root. Routers form upward paths towards that root and advertise routing state. A node may choose a preferred parent based on supported link and path metrics. Downstream reachability requires adequate route information, including registration/DAO-related behaviour where applicable. The BR must also have valid routing between Wi-SUN addresses and its external IPv6 network.

.. note::

   A node displaying “Connected” in a vendor CLI does not prove the cloud application is reachable. Separate tests into RF, PAN admission, IPv6, backhaul and application levels.

.. warning::

   Replacing BR certificates/keys or changing the PAN channel plan can disconnect an installed network. Plan maintenance, backups and staged rollout procedures.

