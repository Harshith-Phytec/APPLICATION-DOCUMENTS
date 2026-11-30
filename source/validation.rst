.. START:section:5:0
Verify delivery and isolate faults
==================================

.. END:section:5:0

.. START:main_content:5:0
Use a joined node, a border router and an upstream Linux collector. Record
the node's routable address, the mesh prefix and the collector's UDP port.
For the example below, substitute the lab node's assigned address for the
documentation address. The echo test assumes the node accepts ICMPv6 Echo
Requests.

Check the path from the collector
---------------------------------

.. code-block:: text

   $ ip -6 route get 2001:db8:42:1::21
   $ ping -6 -c 3 2001:db8:42:1::21

Inspect the selected interface, next hop and source address in the route
lookup. They should agree with the route toward the mesh. An echo reply
confirms a round trip for ICMPv6 at that packet size. Check UDP separately
by sending a numbered 24-byte reading from the meter and logging its sequence
number, length and sender at the collector. Have the collector return the
sequence number to the meter's source port and verify receipt on the meter.

Interpret the first missing observation
---------------------------------------

.. list-table::
   :header-rows: 1
   :widths: 37 63

   * - Observation
     - Next check and reason
   * - Node has only a link-local address
     - Inspect join state and address assignment. The collector needs a routable source for its reply.
   * - Collector has no route to the mesh
     - Inspect the upstream route for the mesh prefix. Resolve this before interpreting radio statistics.
   * - Echo works, UDP reading is absent
     - Compare destination port and address with the collector's bound socket. Check receive policy and logs.
   * - Reading arrives, reply is absent
     - Match the reply at the collector and border router. If it enters the mesh, inspect the downward route.
   * - Small readings arrive, larger ones fail
     - Repeat with one payload size change at a time. Compare frame budgets, reassembly counters and any ICMPv6 Packet Too Big reports.

Record the evidence
-------------------

For each trial, log the payload size, sequence number, send time, parent,
collector receipt and reply receipt. Use the same endpoints for a small
baseline and a larger sample. On a repeating failure, the earliest missing
observation identifies the next interface or log to inspect. A Linux IP
capture shows the reconstructed IPv6 packet. Radio fragment offsets require
a link-layer trace that the stack or capture tool can decode.

.. END:main_content:5:0
