.. START:section:1:0

Channel plans and regional parameters
=====================================

.. END:section:1:0

.. START:main_content:1:0

A Wi-SUN deployment must choose a supported operating PHY and region-specific channel plan
before forming a network. A plan determines the starting frequency, channel spacing, count
of usable channels and any restrictions. Some implementations expose a regulatory domain,
operating class or channel-plan identifier; newer profiles may identify plans differently.

Calculating a channel centre frequency
--------------------------------------

For a regular equally spaced channel plan, an illustrative channel-centre relationship is:

.. math::

   f(n) = f_0 + n \times \Delta f

The first channel centre is f₀, Δf is the channel spacing and n is a zero-based index. In
the example below, 200 kHz equals 0.2 MHz. Five spacings above 920.0 MHz gives 921.0 MHz.

.. list-table:: Worked example for a regularly spaced plan
   :header-rows: 1
   :widths: 64 36

   * - Example input (illustrative only)
     - Value
   * - First channel centre
     - 920.0 MHz
   * - Channel spacing
     - 200 kHz
   * - Index
     - 5
   * - Calculated center
     - 921.0 MHz

Configuration compatibility
---------------------------

- Regulatory domain / country profile and its current permitted frequency allocation.

- PHY mode and modulation, such as the selected SUN-FSK or another supported Wi-SUN PHY mode.

- Channel plan or operating class, allowed channel mask, and channel count.

- Supported unicast dwell settings and compatible network broadcast timing. Each sender tracks the receive schedule advertised by its neighbour.

- Network identity and security settings needed for legitimate network participation.

.. warning::

   Do not use the example 920 MHz values as a deployable India-region plan. Confirm current
   national rules and approved radio-module configurations. Sub-GHz permissions vary by
   region and may require equipment approval or licensing.

Allowed and excluded channels
-----------------------------

An allowed-channel set determines which frequencies a schedule can use. Exclusion masks can
remove specific channels, for example after interference testing, but must not contradict
the product profile or local regulations. Some SDK APIs use “1 = allowed” and others use “1
= excluded”; always check the API definition.

.. END:main_content:1:0
