.. START:section:0:0

PHY fundamentals
================

.. END:section:0:0

.. START:main_content:0:0

Learning outcomes
-----------------

- Explain the PHY–MAC boundary and distinguish a radio hop from IP communication.
- Identify typical SUN-FSK and SUN-OFDM characteristics without assuming universal support.
- Interpret a simplified over-the-air PHY packet, including synchronization and framing.
- Trace transmit and receive signal processing inside a radio transceiver.
- Estimate airtime, link margin, sensitivity and RF test requirements.

The PHY within the Wi-SUN stack
-------------------------------

.. container:: signal-flow

   | APPLICATION  →  UDP / IPv6 / RPL
   | 6LoWPAN ADAPTATION
   | IEEE 802.15.4 MAC  →  frames, access, acknowledgments
   | IEEE 802.15.4 SUN PHY  →  modulation, framing, detection
   | RF FRONT END  →  antenna / physical radio channel

The PHY is responsible for tuning the carrier, forming or detecting a waveform,
controlling transmit and receive operation, and reporting radio measurements or frame
results to the MAC. Routing, authentication policy, IPv6 addressing and application
semantics do not reside in the PHY.

.. admonition:: Scope

   The guide focuses on Wi-SUN FAN. A specific FAN version, certified profile, radio IC and
   regional band determine which PHY modes are actually available.

Core terms
----------

.. list-table::
   :header-rows: 1
   :widths: 25 75

   * - Term
     - Meaning
   * - PHY
     - Physical Layer: electrical/RF signal generation and reception.
   * - PPDU / PSDU
     - PHY Protocol Data Unit / PHY Service Data Unit (payload carried by the PHY).
   * - PHR / SHR
     - PHY Header / Synchronization Header.
   * - FSK / OFDM
     - Frequency Shift Keying / Orthogonal Frequency Division Multiplexing.
   * - RSSI / SNR
     - Received Signal Strength Indicator / Signal-to-Noise Ratio.

.. END:main_content:0:0
