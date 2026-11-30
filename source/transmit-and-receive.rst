.. START:section:4:0

Inside the Transmitter and Receiver
===================================

.. END:section:4:0

.. START:main_content:4:0

Transmit chain: from bytes to RF waveform
-----------------------------------------

#. MAC supplies the frame bytes and a request to transmit using the channel and PHY parameters selected by the stack.
#. Radio/driver constructs PHY framing: synchronization fields, PHY header and required coding/whitening/CRC operations as configured.
#. Digital baseband converts frame bits into the selected symbol stream and waveform (for example, 2-FSK or supported OFDM).
#. The RF synthesizer/mixer places the waveform onto the target carrier frequency; filtering and the power amplifier drive the RF output.
#. The antenna converts RF electrical energy into an electromagnetic wave; the MAC/driver receives transmission completion or failure status.

Receive chain: RF to validated frame
------------------------------------

#. The antenna and front-end receive RF energy; amplification and filtering condition the signal.
#. The receiver downconverts and samples the signal, estimates timing/frequency alignment, and detects the preamble/SFD.
#. The demodulator recovers symbol or bit decisions and processes required coding, dewhitening and PHY header interpretation.
#. The radio checks packet length and applicable integrity fields; invalid frames can be rejected or flagged.
#. The MAC receives successfully decoded data and metadata such as channel, RSSI or quality indications, when supported.

.. container:: signal-flow

   | MAC FRAME  →  PHY FRAMING / CODING
   | MODULATOR  →  SYNTHESIZER  →  PA  →  ANTENNA
   | AIR / RADIO CHANNEL
   | ANTENNA  →  LNA / FILTER  →  DEMODULATOR
   | SYNC + CRC VALIDATION  →  MAC FRAME

Hardware and firmware responsibilities
--------------------------------------

Hardware commonly accelerates modulation, filtering, framing, packet timing and CRC. The
vendor radio driver configures registers and exposes APIs; the Wi-SUN stack controls
network-compatible modes, send scheduling and received-frame handling. Software ownership
of each function is chipset- and SDK-dependent.

.. warning::

   Avoid manually altering radio registers while a certified Wi-SUN stack is running. A
   seemingly small deviation change can break interoperability or violate spectral
   requirements.

.. END:main_content:4:0
