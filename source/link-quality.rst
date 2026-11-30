RSSI, Noise, SNR and Link Quality
=================================

RSSI is a power indicator—not packet quality
--------------------------------------------

Received Signal Strength Indicator (RSSI) estimates the power seen at the receiver during a measurement interval. It is often shown in dBm, though some APIs expose a coded raw value. More-negative readings generally indicate less received power, but RSSI reporting is vendor- and measurement-dependent. RSSI alone does not indicate whether the wanted packet can be decoded.

Noise floor, interference and SNR
---------------------------------

Thermal noise power in a bandwidth B (Hz) at about room temperature is N ≈ −174 dBm/Hz + 10 log10(B). Actual receiver noise also depends on noise figure; the observed noise floor can rise due to interference. Signal-to-noise ratio (SNR) in dB is approximately signal power minus noise power, if both are measured consistently in the same bandwidth.

Illustrative arithmetic: a wanted signal at −85 dBm and a noise power at −105 dBm give an SNR of about 20 dB. The required SNR depends on modulation, coding, receiver design and target error rate; 20 dB is not a universal Wi-SUN threshold.

Link Quality Indicator (LQI) and packet statistics
--------------------------------------------------

Some IEEE 802.15.4-based implementations expose LQI or equivalent vendor-specific link metrics. LQI scales and interpretation are not guaranteed to match across SDKs. Packet delivery ratio, CRC failures, retry counts, missed acknowledgements, neighbour aging and route changes provide additional diagnostic evidence.

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Metric
     - How to interpret it
   * - RSSI
     - Relative received power under defined sampling conditions
   * - SNR / noise estimate
     - Wanted signal relative to background noise
   * - LQI / quality metric
     - Vendor-dependent indication of received link quality
   * - Packet delivery ratio
     - Fraction of packets reaching the selected measurement point
   * - Retries / CRC errors
     - Indications of channel or frame reception difficulties

A practical RF debugging sequence
---------------------------------

#. Confirm the same region, PHY mode, channel plan and network settings.
#. Inspect antenna attachment, RF matching, orientation, supply voltage and oscillator configuration.
#. Record received power and quality metrics while attempting repeated transmissions.
#. Count missing frames, retries and CRC errors; repeat across channels and positions.
#. Compare one-hop radio performance with end-to-end IP results to isolate routing issues.

.. warning::

   Do not diagnose all communication failures as weak RSSI. Authentication failure, wrong hopping schedules, routing problems or mismatched PHY settings can cause packet loss even when signal levels look strong.
