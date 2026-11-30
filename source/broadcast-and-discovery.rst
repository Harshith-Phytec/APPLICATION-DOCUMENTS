.. START:section:3:0

Broadcast and asynchronous communication
========================================

.. END:section:3:0

.. START:main_content:3:0

The broadcast schedule
----------------------

A Border Router or network coordinator distributes broadcast-schedule parameters through the
network. Devices can use the common broadcast schedule to receive network-wide information.
Broadcast interval, broadcast dwell and channel sequence must be interpreted according to
the implementation and profile.

Broadcast traffic is not identical to IPv6 multicast: broadcast is a link-layer delivery
concept, while multicast is an IP-layer destination model. An IP multicast packet can
require special adaptation and forwarding behaviour across a Wi-SUN mesh.

Three types of wireless traffic
-------------------------------

.. list-table:: Channel selection by traffic type
   :header-rows: 1
   :widths: 21 44 35

   * - Traffic
     - How destination channel is reached
     - Typical purpose
   * - Unicast
     - Predicted from recipient’s advertised unicast schedule
     - Neighbour-specific MAC data exchange
   * - Broadcast
     - Shared advertised broadcast schedule
     - Network-wide link-layer information
   * - Asynchronous
     - May be sent across eligible channels without prior neighbour schedule
     - Discovery and PAN control traffic

Asynchronous frames and discovery
---------------------------------

Some network control frames must be discoverable before the sender knows the listener’s
schedule. FAN uses asynchronous transmission mechanisms for this purpose; the sender can
transmit suitable discovery frames over the eligible channel set. Because this occupies
airtime, such traffic can affect latency and overall capacity.

Broadcast interval and dwell
----------------------------

A broadcast interval controls how frequently broadcast opportunities repeat; a broadcast
dwell interval controls the listening duration within such an opportunity. These are
different values and should not be interchanged. Real timing is governed by the configured
FAN stack, supported channel function and regulatory conditions.

.. warning::

   Changing broadcast timing or channel masks on one node without coordinating network
   configuration can prevent successful network discovery or reception. Test proposed
   changes on an isolated network first.

.. END:main_content:3:0
