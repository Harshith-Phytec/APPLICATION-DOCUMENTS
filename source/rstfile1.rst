.. START:section:0:0

Introduction and learning objectives
====================================

.. END:section:0:0

.. START:main_content:0:0

Frequency hopping changes the RF channel used for communication over time. In Wi-SUN Field
Area Network (FAN), a device generally follows its own receive schedule, while peer devices
learn enough timing and channel information to reach it. This approach supports operation
across multiple eligible channels and avoids relying on a single continuously occupied
channel.

Routing selects the next neighbour for an IPv6 packet. Frequency hopping determines when and
on which channel that neighbour can receive the MAC frame.

This guide covers architecture and engineering practice. Certification procedures and SDK
implementation details are covered by their respective manuals.

Why frequency hopping matters
-----------------------------

- Channel diversity: communication can be distributed over several permitted frequencies instead of depending on one channel.

- Coexistence: a narrowband interferer may affect only part of the permitted channel set; network performance still requires measurement.

- Neighbour-directed transmission: a sender can select the expected receive channel of its intended neighbour.

- Network-wide scheduling: broadcast traffic uses an advertised shared schedule, while unicast reception can use per-device schedules.

Terminology
-----------

.. list-table:: Wi-SUN channel and timing terminology
   :header-rows: 1
   :widths: 24 76

   * - Term
     - Practical meaning
   * - Channel
     - A numbered radio frequency position within a supported channel plan.
   * - Channel plan
     - Mapping between channel numbers, frequencies and spacing for a specified region/PHY.
   * - Dwell interval
     - Time the receiver remains on one channel before the next hop; exact rules depend on configuration.
   * - Unicast schedule
     - Receiver-specific channel/timing behaviour used when addressing a particular neighbour.
   * - Broadcast schedule
     - Commonly advertised timing/channel behaviour used to receive group traffic.
   * - Excluded channels
     - Channels removed from eligible transmission/reception schedules according to permitted configuration.
   * - Async frame
     - Network-discovery/control frame sent without relying on an established neighbour receive schedule.

.. note::

   The following descriptions are focused on Wi-SUN FAN. Exact hopping functions, allowed
   values and information-element encodings depend on FAN version, selected PHY and vendor
   implementation.

.. END:main_content:0:0
