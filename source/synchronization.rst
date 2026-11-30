.. START:section:4:0

MAC information elements and synchronization
============================================

.. END:section:4:0

.. START:main_content:4:0

Wi-SUN FAN MAC frames can carry Information Elements (IEs) describing hopping schedules and
timing. Fields commonly discussed in implementation documentation include Unicast Timing and
Frame Type (UTT), Unicast Schedule (US), Broadcast Timing (BT) and Broadcast Schedule (BS)
information. The exact encodings, presence conditions and version behaviour are specified by
the applicable standard.

.. list-table:: Schedule and timing information elements
   :header-rows: 1
   :widths: 35 65

   * - IE / concept
     - Why engineers care
   * - UTT / unicast timing
     - Helps a neighbour infer receiver timing for an appropriate frame exchange.
   * - US / unicast schedule
     - Conveys channel-hopping parameters relevant to a neighbour’s unicast reception.
   * - BT / broadcast timing
     - Conveys timing information for broadcast operations.
   * - BS / broadcast schedule
     - Conveys broadcast schedule parameters, including applicable channel information.

Updating neighbour state
------------------------

#. The receiver validates the PHY/MAC frame according to stack rules.

#. The MAC decodes supported schedule/timing information elements.

#. The stack updates the matching neighbour state and estimates timing relative to its local clock.

#. When transmitting later, it computes a usable channel for the neighbour and initiates the MAC send.

#. When repeated transmissions fail, the stack may refresh state, retry or report a link failure to higher layers.

Timing error and clock drift
----------------------------

Even accurate oscillators drift, and time measurements have error. If a nominal 20 ppm clock
were compared with an ideal reference, the absolute timing drift would be about 20
microseconds per second (0.02 ms/s). The relative drift of two devices may be larger. This
arithmetic illustrates why neighbour synchronization cannot be assumed permanently accurate.

.. note::

   Timing values in diagnostics may be represented in ticks, microseconds or milliseconds;
   always check unit definitions and timestamp reference points.

FAN versions and vendor differences
-----------------------------------

FAN 1.0 and FAN 1.1 systems can differ in radio options and supported exchange modes. TI and
Silicon Labs implement compatible behaviours through different configuration structures,
logs and APIs. Treat one vendor’s API name or channel-mask polarity as vendor-specific until
verified for the installed SDK.

.. END:main_content:4:0
