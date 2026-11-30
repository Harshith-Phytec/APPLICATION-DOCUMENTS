Full Function Nodes (FFNs): mesh routing devices
================================================

An FFN is a full participant in the Wi-SUN FAN mesh. It can originate IPv6 traffic, receive packets addressed to itself and forward IPv6 traffic for other nodes. It participates in neighbour discovery, channel scheduling, authentication and routing formation. A router-capable node may be a dedicated repeater/router or a meter/controller running a full-function Wi-SUN stack.

FFN functions
-------------

* Maintain radio neighbour/link state and channel-hopping schedule information used to exchange frames.

* Choose candidate routing parents according to routing metrics, objective function and network state.

* Forward IPv6 packets across successive radio hops; the next hop can change as route information changes.

* Advertise or relay information needed for PAN discovery and network operation, as supported by the profile.

* When FAN 1.1 LFN parenting is enabled and supported, serve as a parent/attachment point for LFNs.

Parent, neighbour, child and next hop
-------------------------------------

A neighbour is a device within direct RF reception range. A preferred parent is a suitable neighbour selected for upward RPL routing toward the BR. A child is a node that uses a router for attachment/routing. A next hop is the immediate forwarding target for one packet, which may not be the same neighbour for every destination or at every moment.

.. list-table::
   :header-rows: 1

   * - Concept
     - Example
     - Why it matters
   * - Neighbour
     - Node A can decode frames sent by B.
     - RF adjacency alone does not prove IP routing.
   * - Preferred parent
     - A sends upstream traffic through B.
     - Parent failure can trigger re-selection.
   * - RPL rank
     - A relative position in the routing topology.
     - Helps prevent loops; not a physical distance.
   * - Link metric
     - ETX or implementation-supported quality value.
     - Signal strength alone may not predict delivery.
   * - Downstream route
     - BR must reach an endpoint through one/more FFNs.
     - Reverse path requires route state, not just an uplink.

Multi-hop forwarding worked example
-----------------------------------

Suppose Meter A sends an IPv6 UDP sample via Router B and Router C to the BR. Each RF hop has its own transmitter, receiver, channel timing and link-layer acknowledgement/retry behaviour where configured. The router receives a valid MAC frame, recovers the network-layer packet, applies forwarding rules and builds a new link-layer transmission for the next hop. The original application payload remains logically end-to-end, while hop-local MAC headers and link protection are handled on each link.

.. warning::

   Do not infer a healthy route from RSSI alone. Check join state, ETX/link retries, RPL parent selection, route updates and end-to-end packet success.

