.. START:section:1:0

PHY Standards, Profiles and Frequency Planning
==============================================

.. END:section:1:0

.. START:main_content:1:0

Standards relationship
----------------------

IEEE 802.15.4 defines a family of low-rate wireless PHY/MAC mechanisms; the SUN PHY
additions were historically introduced through IEEE 802.15.4g and are included in later
consolidated editions. The Wi-SUN Alliance FAN profile narrows this broad set into
interoperable operating profiles. A compliant chip implementation is not identical to a
certified Wi-SUN FAN product.

The applicable region constrains frequencies, channel bandwidth, radiated power,
duty-cycle or channel-access requirements, and other legal limits. A country-specific
profile should be selected from the vendor-supported certified configuration rather than
by copying numbers from an unrelated region.

Radio channel parameters
------------------------

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Parameter
     - Description / engineering use
   * - Regulatory domain
     - Country/region-specific permitted spectrum and conditions.
   * - Channel plan
     - Center-frequency formula or channel enumeration defined by profile.
   * - Operating mode / PHY mode ID
     - Identifies modulation and associated PHY parameters.
   * - Channel spacing
     - Frequency separation between adjacent channel centers.
   * - Data rate
     - Raw PHY bit throughput, not useful application throughput.
   * - TX output power
     - Power delivered by the radio; antenna gains/losses affect radiated power.
   * - Allowed-channel mask
     - Enabled channel set after regional and application restrictions.

Channel center frequency: illustrative calculation
--------------------------------------------------

For a regularly spaced channel plan, the center frequency of channel *n* is given by

*f(n)* = *f*\ :sub:`0` + *n* × Δf

With a starting frequency of 902.2 MHz and spacing of 0.2 MHz, channel 5 is at 902.2 + 5 × 0.2 = **903.2 MHz**. These values illustrate the calculation. Select the operating channel plan for the deployment region and profile.

FAN PHY compatibility
---------------------

A practical network needs common and compatible base operating settings. FAN 1.0
implementations commonly use SUN-FSK; FAN 1.1 defines additional capabilities, including
high-performance OFDM and PHY mode switching where implemented and supported. Silicon Labs
reports that some FG28 FAN 1.1 products support FSK only, while some FG25 configurations
support both FSK and OFDM.

.. warning::

   Do not flash a foreign regional profile or transmit on a test channel without checking
   local spectrum regulations, certification restrictions, hardware limits and the applicable
   channel-access rules.

.. note::

   Frequency hopping determines when and where the MAC exchanges frames; the PHY must tune to
   the requested frequency and apply the configured waveform. Hopping details belong to the
   MAC/network scheduler, not to a separate modulation scheme.

.. END:main_content:1:0
