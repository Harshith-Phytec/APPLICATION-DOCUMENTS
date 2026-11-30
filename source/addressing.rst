.. START:section:1:0
IPv6 addresses and reachability
===============================

.. END:section:1:0

.. START:main_content:1:0
An IPv6 address has 128 bits. In the example prefix
``2001:db8:42:1::/64``, the first 64 bits identify the mesh subnet. The meter's
address, ``2001:db8:42:1::21``, and the border router's mesh address,
``2001:db8:42:1::1``, share that prefix. They can still be several radio
hops apart. The collector, ``2001:db8:42:2::10``, is on a different subnet.
All addresses under ``2001:db8::/32`` in this guide are documentation examples.

Choose the destination by scope
-------------------------------

.. list-table::
   :header-rows: 1
   :widths: 35 65

   * - Destination
     - Appropriate use
   * - Link-local unicast, e.g. ``fe80::12``
     - Reach a neighbour on its link. Specify the outgoing interface when the host needs a scope identifier.
   * - Routable unicast, e.g. the collector address
     - Reach one endpoint across routers. Both directions need a usable route for a request and reply.
   * - Link-local multicast, e.g. ``ff02::2``
     - Address all IPv6 routers on the local link. The scope limits how far the group message travels.

Read an address before testing it
---------------------------------

Expand ``2001:db8:42:1::21`` to
``2001:0db8:0042:0001:0000:0000:0000:0021``. The double colon replaces
consecutive zero groups in the written address. This spelling change saves
characters on screen. The radio encoding of an address follows separate
6LoWPAN rules.

At commissioning, read the assigned address and prefix from the node's
stack. If the deployment uses DHCPv6, compare the lease with the prefix
configured at the border router. A link-local address alone is insufficient
evidence that the node can exchange traffic with an upstream collector.

For scope and prefix notation, see
`RFC 4291 <https://www.rfc-editor.org/rfc/rfc4291.html>`_.
The example address block is defined in
`RFC 3849 <https://www.rfc-editor.org/rfc/rfc3849.html>`_.

.. END:main_content:1:0
