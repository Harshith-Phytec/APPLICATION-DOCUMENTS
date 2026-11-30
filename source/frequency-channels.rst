Frequency Channels and the Spectrum
===================================

A frequency band is a broad allocation of spectrum; a channel is a defined part of that band. Radio configurations usually specify a regulatory region, channel plan, channel spacing or center frequencies, and a PHY operating mode. Two nodes must use mutually compatible configurations to communicate.

Channel center frequency and spacing
------------------------------------

For a uniformly spaced plan, a typical calculation is f(n) = f(0) + n × Δf, where f(0) is the first center frequency, Δf the channel spacing, and n the channel index. This expression illustrates channel arithmetic; actual Wi-SUN channel plans are profile- and region-defined and may include exclusions.

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Term
     - Definition
     - Example / caution
   * - Center frequency
     - Nominal carrier position
     - Specific to channel plan
   * - Channel spacing
     - Separation between channel centers
     - Not identical to occupied bandwidth
   * - Occupied bandwidth
     - Spectrum occupied by the modulated signal
     - Depends on PHY, filtering and mode
   * - Allowed channel mask
     - Channels permitted by profile/region
     - Can exclude selected channels
   * - Dwell time / duty cycle
     - Transmission timing constraints
     - Check applicable regulations

Wi-SUN PHY modes and modulation
-------------------------------

The IEEE 802.15.4 Smart Utility Network (SUN) PHY family includes options such as frequency-shift keying (FSK) and orthogonal frequency-division multiplexing (OFDM). FAN deployments commonly use FSK. FAN 1.1 can support additional PHY options, but support is not universal: an individual chip, firmware build or product certificate may cover only selected modes.

* 2-FSK represents symbol values by shifts between two RF frequencies; rate, deviation, coding and filtering are mode-specific.
* OFDM uses multiple orthogonal subcarriers. It may enable higher data rates on supported platforms but has different implementation and receiver requirements.
* Raw PHY bit rate is not equal to sustained application throughput: headers, acknowledgements, security, hopping, retries and multi-hop forwarding consume airtime.

.. warning::

   Never copy a 868/915 MHz channel setting from an example into a live transmitter without verifying the country, approved channel plan, effective radiated power and product certification.
