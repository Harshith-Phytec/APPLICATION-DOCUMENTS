.. START:section:2:0

Channel access, acknowledgements and retries
============================================

.. END:section:2:0

.. START:main_content:2:0

Unslotted CSMA-CA principles
----------------------------

For common unicast and broadcast Wi-SUN FAN exchanges, an IEEE 802.15.4-derived unslotted
carrier-sense multiple access with collision avoidance (CSMA-CA) procedure is used as
applicable to the selected exchange. The radio generally chooses a backoff, checks whether
the channel is clear, and transmits when the procedure permits. Exact behaviour differs for
scheduled/EDFE exchanges and vendor implementation.

#. Obtain the receiving neighbour’s channel information from MAC/hopping state.
#. Prepare the frame including addressing, required IEs and link security.
#. Wait for the configured transmission opportunity and perform contention/CCA as
   applicable.
#. Transmit the PHY packet on the selected channel.
#. If acknowledgement was requested, wait for the expected ACK within the configured timing.
#. On failure, apply the stack’s retry/backoff policy or report failure to higher layers.

A successful exchange and a retry
---------------------------------

.. code-block:: text

   Node A                          Node B
     | --- Data frame, ACK request --> |
     | <--------- MAC ACK ------------ |
     |                                 |
     | --- Data frame ---------------X | (collision/loss)
     |      ACK timeout; retry         |
     | --- Retry data frame ---------> |
     | <--------- MAC ACK ------------ |

The ACK is for the immediate wireless hop. MAC retries are bounded; they do not guarantee
delivery. End-to-end transport retries, when present, are separate from local MAC retry
mechanisms.

Common outcomes
---------------

.. list-table::
   :header-rows: 1
   :widths: 21 36 43

   * - Observation
     - Possible cause
     - First check
   * - CCA busy often
     - Congestion or interference
     - Channel occupancy, adjacent radios, hopping schedule
   * - CRC errors
     - Low SNR, interference or incorrect PHY
     - RSSI/SNR with error rate; PHY compatibility
   * - ACK missing
     - Peer unavailable, wrong receive channel or packet lost
     - Peer schedule, ACK request, neighbours, retry counts
   * - Retries high
     - Weak link, contention or hopping mismatch
     - Per-neighbour retries, power/antenna, allowed channels

.. warning::

   Do not manually change retry parameters or disable CCA/ACK in a production FAN network
   unless the selected stack, certification rules and regional requirements explicitly
   permit the configuration.

.. END:main_content:2:0
