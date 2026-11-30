.. START:section:5:0

Link Budget, Sensitivity and RF Quality
=======================================

.. END:section:5:0

.. START:main_content:5:0

Power levels and receiver sensitivity
-------------------------------------

Transmit power is commonly specified in dBm, referenced to 1 mW: P(dBm) = 10 × log10(PmW).
Receiver sensitivity is the minimum signal level required for a specified decoding
performance under stated test conditions. Sensitivity is not a fixed number across all
data rates, modes, noise environments or packet sizes.

Illustrative link budget
------------------------

To estimate received power, start with transmit power in dBm. Add the antenna gains in dBi at each end and subtract both cable losses and the path loss in dB.

For +14 dBm transmit power, +2 dBi at each antenna, 1 dB of cable loss at each end, and 110 dB of path loss, the received power is

**14 + 2 − 1 − 110 + 2 − 1 = −94 dBm.**

With a tested sensitivity of −108 dBm for the selected mode, the idealized link margin is **−94 − (−108) = 14 dB**. Validate range and fade margin in the field, accounting for antenna mounting, fading, obstacles, interference, front-end losses and regulatory EIRP limits.

RSSI, noise floor and SNR
-------------------------

.. list-table::
   :header-rows: 1
   :widths: 22 38 40

   * - Measurement
     - What it means
     - Important caveat
   * - RSSI
     - Estimated total received power over radio measurement interval
     - May include interference/noise; not a packet-quality guarantee
   * - Noise floor
     - Background power present in receive bandwidth
     - Varies with bandwidth and location
   * - SNR
     - Signal strength relative to noise strength
     - Threshold depends on selected PHY mode
   * - CRC / packet error rate
     - Fraction of frames failing integrity or reception tests
     - Use repeated samples at representative traffic loads
   * - LQI / link metrics
     - Vendor- or stack-specific link quality indicator
     - Do not assume a universal numeric mapping

Noise and bandwidth
-------------------

At room temperature, estimate receiver noise power in dBm by adding the bandwidth term and receiver noise figure to the thermal noise density. For a bandwidth of 200 kHz and a noise figure of 6 dB, the calculation gives

−174 + 10 log\ :sub:`10`\ (200,000) + 6 ≈ **−115 dBm**.

The −174 dBm/Hz term is the approximate room-temperature thermal noise density. Use bandwidth in hertz. This estimate increases with bandwidth. Measure the site noise floor to account for local conditions.

.. note::

   Useful RF verification combines RSSI, noise conditions, packet delivery statistics, retry
   counts and link margins. A strong RSSI alone does not prove reliable communication.

.. END:main_content:5:0
