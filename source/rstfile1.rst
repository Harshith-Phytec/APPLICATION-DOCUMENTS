RF Communication Fundamentals
=============================

Radio-frequency (RF) communication transports information by radiating an electromagnetic signal from a transmitting antenna and detecting it at a receiving antenna. In Wi-SUN Field Area Networks (FAN), neighbouring devices communicate over a radio link; multi-hop forwarding may then carry a packet through additional neighbours.

Signal chain: from bits to radio waves
--------------------------------------

#. Application packet passes to the protocol stack and is packaged into radio frames.
#. Baseband processing creates symbols and applies the selected PHY modulation and coding.
#. An RF transceiver converts the signal to the selected channel frequency and amplifies it.
#. An antenna radiates electromagnetic energy; the propagation path attenuates and distorts it.
#. The receiver antenna, filters and receiver chain recover the waveform; the modem demodulates symbols and checks frames.

Frequency, wavelength and propagation
-------------------------------------

Frequency (f) is the number of cycles each second, measured in hertz (Hz); 1 MHz = 1,000,000 Hz. Wavelength (λ) is the physical distance per RF cycle. In free space, λ = c / f, where c ≈ 3 × 10⁸ m/s.

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Example frequency
     - Free-space wavelength
     - Engineering meaning
   * - 868 MHz
     - ≈ 0.346 m
     - A quarter wavelength is ≈ 8.6 cm
   * - 915 MHz
     - ≈ 0.328 m
     - A quarter wavelength is ≈ 8.2 cm

Antenna physical length is not always exactly λ/4: feed design, dielectric material, matching network and enclosure strongly affect actual geometry. Antenna selection must use manufacturer specifications and measurement.

What makes a link work?
-----------------------

A receiver must obtain enough wanted signal power relative to noise and interference to demodulate the chosen PHY mode at an acceptable packet-error rate. Frequency alone does not determine range. Link margin, antenna position, obstructions, fading, channel occupancy and modem settings are major factors.

.. note::

   Wi-SUN generally uses regional sub-GHz SUN PHY configurations; supported bands, channel sets, modulation and data rates depend on FAN profile, hardware and country.
