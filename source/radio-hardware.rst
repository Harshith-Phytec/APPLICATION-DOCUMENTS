Transmit Power, Antennas and Radio Hardware
===========================================

Understanding dB and dBm
------------------------

The decibel (dB) represents a power ratio: 10 log10(P2/P1). dBm expresses power relative to 1 milliwatt: P(dBm) = 10 log10(PmW). Common checkpoints: 0 dBm = 1 mW; 10 dBm = 10 mW; 20 dBm = 100 mW. A 3 dB change is approximately a factor of two in power.

Conducted power versus EIRP
---------------------------

Conducted transmit power is measured at the radio or antenna connector. Effective isotropic radiated power (EIRP) includes antenna gain and feeder loss: EIRP(dBm) = conducted power(dBm) + antenna gain(dBi) − cable/connector loss(dB). For example, 14 dBm + 2 dBi − 1 dB = 15 dBm EIRP; this is an arithmetic illustration only.

Antenna engineering checklist
-----------------------------

* Select an antenna matched to the actual RF band and the PCB/enclosure ground arrangement.
* Check impedance matching (commonly 50 Ω), return loss/S11, connector and cable losses.
* Consider antenna polarization and orientation at both transmitter and receiver.
* Maintain clearance from metal surfaces, battery packs, motors and noisy electronics.
* Use the vendor reference design for RF traces, ground stitching, matching components and RF test access.

Receiver parameters
-------------------

Receiver sensitivity is the minimum input signal level at which a specified receiver meets its documented performance criterion, often a packet-error-rate or bit-error-rate target. Sensitivity changes with PHY mode, data rate and test conditions. Selectivity describes rejection of signals in nearby channels; blocking refers to tolerance of strong unwanted signals.

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Parameter
     - Why engineers measure it
   * - Output power
     - Ensures transmit behavior and compliance
   * - Receiver sensitivity
     - Defines weak-signal reception capability
   * - Frequency error
     - Confirms oscillator accuracy and receiver tolerance
   * - S11 / return loss
     - Evaluates antenna match
   * - Adjacent-channel selectivity
     - Evaluates nearby-channel interference resilience

.. warning::

   Do not transmit into an improperly connected antenna port or use unapproved high-power RF settings. Follow the radio board documentation, RF laboratory safety procedures and regional limits.
