.. START:section:2:0

SUN Modulation and PHY Operating Modes
======================================

.. END:section:2:0

.. START:main_content:2:0

SUN-FSK (frequency shift keying)
--------------------------------

In binary 2-FSK, the transmitter represents symbols using two frequency states around the
carrier. A receiver estimates these frequency changes and maps them back to binary
decisions. Implementations also handle synchronization, coding/whitening settings and the
exact packet format required by the selected profile.

A simplified frequency-deviation picture is: logic 0 → carrier − Δf, logic 1 → carrier +
Δf. The actual sign mapping, deviation and spectral behaviour depend on the chosen PHY
mode. Gaussian pulse shaping and related settings may be applied by the radio
configuration.

SUN-OFDM (where supported)
--------------------------

Orthogonal Frequency Division Multiplexing divides information among many mutually
orthogonal subcarriers. Compared with a narrowband FSK waveform, an OFDM PHY can support
higher raw data rates and different robustness/throughput trade-offs, but it also places
additional demands on receiver processing and hardware capability. FAN 1.1
high-performance configurations may use OFDM and PHY mode switching.

.. list-table::
   :header-rows: 1
   :widths: 27 36 37

   * - Feature
     - SUN-FSK
     - SUN-OFDM
   * - Modulation concept
     - Discrete carrier-frequency states
     - Many orthogonal subcarriers
   * - Typical engineering objective
     - Robust narrowband field links
     - Higher-throughput mode where supported
   * - Mode flexibility
     - Several FSK rates/settings
     - OFDM options / modulation-coding sets
   * - Receiver considerations
     - Frequency/timing detection
     - FFT, frequency/timing sync, channel estimation
   * - Supported by every Wi-SUN device?
     - No: verify modes and profile
     - No: depends on silicon, stack and profile

Bit rate is not application throughput
--------------------------------------

Raw PHY rate counts radio-coded symbols/bit output according to the PHY definition. Useful
application throughput is lower because transmissions include preambles, headers, MAC
framing, channel access, acknowledgment/retries, multi-hop forwarding and higher-layer
headers. More nodes sharing airtime and link errors further reduce effective throughput.

PHY mode switch
---------------

Where implemented, FAN 1.1 mode switching can maintain a robust base PHY for coordination
and temporarily use another PHY for suitable unicast exchanges. The peer must support the
selected mode and the stack must coordinate the exchange; a faster setting cannot be
applied unilaterally.

.. warning::

   Do not assume SUN-O-QPSK is a supported Wi-SUN FAN operating mode merely because IEEE
   802.15.4 includes an O-QPSK PHY. Confirm the specific FAN version and certified PHY mode
   list.

.. END:main_content:2:0
