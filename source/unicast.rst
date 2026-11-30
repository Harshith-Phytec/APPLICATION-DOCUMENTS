.. START:section:2:0

Unicast frequency hopping
=========================

.. END:section:2:0

.. START:main_content:2:0

For unicast traffic, the receiver follows its configured channel-hopping schedule. The
transmitter obtains timing and schedule-related information from neighbour exchanges and
chooses the channel expected to be active at the time of its transmission. Sender and
receiver do not need to hop in lockstep permanently; the sender targets the recipient’s
schedule.

A receiver’s listening schedule
-------------------------------

.. list-table:: Illustrative unicast exchange
   :header-rows: 1
   :widths: 15 28 57

   * - Time slot
     - Receiver B listens on
     - Sender A action
   * - t0
     - Channel 3
     - Learns B’s schedule and timing
   * - t1
     - Channel 7
     - Schedules a frame for B
   * - t2
     - Channel 1
     - Transmits on B’s predicted listening channel
   * - t3
     - Channel 5
     - Checks the link result. The stack handles retries.

The numbers above illustrate only the concept. A real FAN channel function can produce a
different sequence; the firmware stack maintains schedule state and performs channel
selection.

Steps in a unicast exchange
---------------------------

#. A node learns its neighbour’s supported channel plan and unicast timing information through FAN MAC information elements.

#. The stack maintains neighbour-specific timing estimates; these need ongoing updates as radios drift.

#. When a packet must be sent, the MAC determines the intended neighbour’s listening frequency at the chosen transmit time.

#. The radio switches to that frequency and performs required channel-access and transmission steps.

#. The sender checks the MAC result, including acknowledgement where requested, and may retry subject to stack rules.

Timing and delivery constraints
-------------------------------

- Actual throughput is lower than nominal PHY bit rate because airtime includes headers, hopping, turnaround, contention, security and retransmissions.

- Clock drift or stale timing information can increase failed transmissions, latency and retries.

- A successful RF frame acknowledgement does not demonstrate successful end-to-end application delivery.

.. note::

   Receiver-directed channel hopping is the key mental model. Avoid drawing every mesh node
   as permanently synchronized to one single unicast channel sequence.

.. END:main_content:2:0
