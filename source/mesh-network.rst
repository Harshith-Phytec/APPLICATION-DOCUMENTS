Wi-SUN RF Behaviour in a Mesh Network
=====================================

Neighbour links and frequency hopping
-------------------------------------

In a Wi-SUN FAN mesh, each radio hop connects two neighbours. The MAC and PHY coordinate frames and channel usage according to the configured profile. Frequency hopping changes RF channels over time to manage shared spectrum and reduce dependence on any one channel. Synchronization, unicast schedules and broadcast schedules affect when a neighbour can receive a transmission.

Hopping does not eliminate interference and does not automatically solve poor antennas or coverage holes. Two neighbours must agree on supported PHY/channel configuration and obtain the information needed to communicate at appropriate times.

Why RF conditions affect multi-hop performance
----------------------------------------------

A packet crossing three radio hops is transmitted separately over each hop. Each hop introduces airtime, possible contention, acknowledgement timing and retransmission risk. If a link deteriorates, routing may select a different parent or route where alternative links exist. More hops can improve coverage but often reduce application-level capacity and increase latency.

Illustrative meter-to-server path
---------------------------------

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Stage
     - Action
   * - Smart meter / field node
     - Creates a measurement and prepares data for network transfer
   * - RF hop A
     - Wi-SUN frame transmitted to an available neighbour
   * - Intermediate router
     - Receives and forwards toward the Border Router as required
   * - RF hop B
     - Next wireless frame delivered over an independently evaluated link
   * - Border Router
     - Provides IP connectivity between the FAN mesh and backhaul
   * - Application / HES
     - Receives and interprets application data

Planning and test strategy
--------------------------

* Bench: establish a one-hop link first, record chosen PHY and radio settings.
* Field: measure around walls, vegetation, corners, power equipment and other known obstacles.
* Mesh: add intermediate routers and test convergence after a node or route becomes unavailable.
* Capacity: observe reporting intervals, packet size, retry rates and contention in a representative node population.
* Recovery: verify restoration after interference, power interruption and backhaul loss.

.. note::

   Document 07 of this series covers hopping schedules and channel management in detail. This document introduces only the RF fundamentals needed to understand those mechanisms.
