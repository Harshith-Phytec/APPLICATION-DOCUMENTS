System architecture and terminology
===================================

Wi-SUN Field Area Network (FAN) is a standards-based, IPv6-capable wireless field network built on IEEE 802.15.4 SUN radio technology and related IEEE/IETF networking protocols. Devices join a Personal Area Network (PAN) coordinated by a Border Router (BR). Router-capable devices form a multi-hop mesh, while endpoints exchange application data with other reachable IP nodes.

A typical deployment consists of (1) sensor or meter application hardware, (2) Wi-SUN radio nodes, (3) a Wi-SUN mesh with one or more wireless hops, (4) a Border Router with an IP backhaul interface, and (5) an external Head-End System (HES), utility server or cloud application.

Key terms
---------

.. list-table::
   :header-rows: 1

   * - Term
     - Technical meaning
   * - PAN
     - Wi-SUN network identified by PAN configuration and network identity; not equivalent to the backhaul LAN.
   * - BR / Border Router
     - Root-side device bridging the Wi-SUN IPv6 network and external IP routing domain.
   * - FFN
     - Full Function Node: router-capable participant in FAN.
   * - LFN
     - Limited Function Node: low-duty-cycle endpoint introduced in FAN 1.1; not a transit router.
   * - Parent / neighbour
     - Parent is selected for upward routing; neighbour means any radio peer whose frames can be heard.
   * - RPL / DODAG
     - IPv6 routing protocol and its destination-oriented directed acyclic graph rooted at the BR.

.. warning::

   Do not equate “leaf node” with a universal FAN 1.0 device class. Explicit LFN support is a FAN 1.1 feature. A full-function router may still originate only its own application data.

