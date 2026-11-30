.. START:section:4:0
RPL and the return path
=======================

.. END:section:4:0

.. START:main_content:4:0
Wi-SUN mesh routers use the Routing Protocol for Low-Power and Lossy
Networks (RPL). The border router acts as the root in the example network.
Routers organise their paths toward that root in a destination-oriented
directed acyclic graph (DODAG).

How a router finds a parent
---------------------------

A DODAG Information Object (DIO) advertises information about the graph,
including the sender's rank. Rank expresses a node's position relative to
the root. A router chooses an eligible parent according to its objective
function and metrics. Moving toward a preferred parent takes traffic toward
a lower rank. Rank alone does not give a distance in metres or an exact
hop count.

A Destination Advertisement Object (DAO) supplies reachability information
for downward traffic. In non-storing mode, the root uses the advertised
parent relationships to construct a source route toward a descendant.
A recent parent change can leave the upward path usable while the downward
information is still being refreshed.

Trace the collector's reply
---------------------------

1. The collector sends the reply to the meter's routable address. Its host
   or upstream gateway needs a route covering the mesh prefix through the
   border router.
2. The border router looks up the meter in its downward routing information.
   For the example topology, the path goes through the relay to the meter.
3. The relay forwards the packet to the meter. The meter delivers it to the
   UDP port used for the exchange.

If the reading arrives at the collector, start the return-path check there.
Confirm that a reply leaves with the expected destination and port. Then
check whether the border router receives it on the backhaul. If it does,
inspect the meter's downward route and its last refresh. These observations
distinguish an upstream routing problem from stale state inside the mesh.

For rank, parent selection and downward routing, see
`RFC 6550 <https://www.rfc-editor.org/rfc/rfc6550.html>`_.

.. END:main_content:4:0
