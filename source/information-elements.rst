.. START:section:3:0

Information elements and frequency hopping
==========================================

.. END:section:3:0

.. START:main_content:3:0

Wi-SUN nodes do not generally stay on a single fixed receive channel. Wi-SUN MAC carries
information needed for neighbour channel coordination. Unicast and broadcast transmissions
have distinct scheduling behaviour and related information elements; the detailed hopping
mechanism is covered in Document 07.

Unicast and broadcast coordination
----------------------------------

.. list-table::
   :header-rows: 1
   :widths: 25 75

   * - Concept
     - Engineering interpretation
   * - Unicast hopping
     - A sender schedules a frame using the intended neighbour’s receive channel sequence and timing information.
   * - Broadcast hopping
     - Network-wide broadcast delivery requires the applicable broadcast schedule and its timing alignment.
   * - Dwell interval
     - Time spent on a channel before switching, according to configured hopping parameters.
   * - Channel exclusions
     - Disallowed channels must be consistently represented for the supported regional plan.
   * - Timing accuracy
     - Clock drift and stale neighbour schedule data can create missed reception opportunities.

FAN management frame families
-----------------------------

A joining device uses FAN-specific discovery/configuration exchanges: PAN Advertisement
Solicit (PAS), PAN Advertisement (PA), PAN Configuration Solicit (PCS) and PAN Configuration
(PC). EAPOL messages participate in authentication. These frame families are not equivalent
to application data packets.

.. code-block:: text

   New node          Nearby FAN node          Border Router
      | --- PAS ----------> |                     |
      | <--- PA ----------- |                     |
      |   Security/authentication exchanges      |
      | --- PCS ----------> |                     |
      | <--- PC ----------- |                     |
      |    IPv6/RPL neighbour and routing setup  |
      | ====== Operational IP data =============> |

The diagram illustrates phases, not a guaranteed exact on-air message sequence, immediate
peer or number of retransmissions. Authentication and routing exchanges may traverse
different paths or nodes.

.. note::

   FAN 1.0 and FAN 1.1 differ in capabilities, operating modes and optional exchange
   mechanisms. Always state the target FAN version before interpreting MAC captures or
   tuning channel-access behaviour.

.. END:main_content:3:0
