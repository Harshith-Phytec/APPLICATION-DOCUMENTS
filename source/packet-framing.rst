.. START:section:3:0

PHY Packet Structure and Framing
================================

.. END:section:3:0

.. START:main_content:3:0

High-level over-the-air structure
---------------------------------

For a conventional SUN-FSK exchange, a simplified PHY packet is shown below. The exact
field coding, lengths and optional functions depend on the selected PHY mode and standard
revision.

.. container:: signal-flow

   | SHR: PREAMBLE  +  START FRAME DELIMITER (SFD)
   | PHR: PHY HEADER  (e.g., length / mode-related controls)
   | PSDU: MAC FRAME  (MAC header + payload + FCS as applicable)

The preamble allows a receiver to detect and synchronize to the signal. The start-frame
delimiter marks the frame boundary. The PHY header supplies information needed to
interpret the payload, and the PSDU contains the MAC protocol data unit for MAC
processing.

Packet handling at the PHY–MAC boundary
---------------------------------------

.. list-table::
   :header-rows: 1
   :widths: 24 37 39

   * - Element
     - Purpose
     - What to verify
   * - SHR / preamble / SFD
     - Detect signal and align frame reception
     - Expected synchronization and SFD configuration
   * - PHR
     - Conveys PHY-specific payload interpretation
     - Header parsing and permitted PSDU size
   * - PSDU
     - Carries MAC frame bytes
     - Payload length and MAC interpretation
   * - FCS / CRC checks
     - Protect frame integrity at the applicable layer
     - Hardware/software CRC result and rejection counters
   * - Optional whitening/FEC
     - Controls spectral/statistical properties or error protection
     - Whether required/available for exact mode

An important distinction: PHY header versus MAC header
------------------------------------------------------

The PHY header is not the IEEE 802.15.4 MAC frame control field. MAC addresses, frame
type, security-related frame fields and related sequencing are processed by the MAC,
though the radio may accelerate portions of this work in hardware.

Illustrative size and airtime calculation
-----------------------------------------

At an uncoded 50 kbit/s, 100 bytes of data and 20 bytes of overhead give a nominal serialization time of

**(100 + 20) × 8 / 50,000 = 0.0192 s = 19.2 ms.**

Preamble length, framing and PHY coding determine the actual time on air. Channel access, inter-frame timing and retries also affect the total time to deliver the data.

.. note::

   Frame formats and limits must be taken from the exact selected PHY profile. Do not mix the
   common legacy 127-byte 802.15.4 frame assumption with SUN PHY configurations that support
   different framing limits.

.. END:main_content:3:0
