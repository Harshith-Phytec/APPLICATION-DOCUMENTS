.. START:section:6:0

Practical Wi-SUN PHY Configuration and Testing
==============================================

.. END:section:6:0

.. START:main_content:6:0

Configuration checklist
-----------------------

- Confirm the exact Wi-SUN FAN version and firmware/SDK release on both ends.
- Select approved regulatory domain, channel plan and enabled-channel mask.
- Verify supported base PHY mode, optional alternate modes and the selected mode ID.
- Set permitted TX power and verify antenna, matching network, feedline and enclosure losses.
- Check receiver sensitivity and supported packet size for the selected mode.
- Ensure Border Router and field nodes use compatible radio settings and network security configuration.
- Capture join success, radio metrics, packet errors and a repeatable application test over several distances.

Lab validation sequence
-----------------------

.. list-table::
   :header-rows: 1
   :widths: 25 38 37

   * - Test
     - Procedure
     - Expected evidence
   * - Radio configuration
     - Print operating PHY mode, band and channel plan
     - Settings match approved network profile
   * - Short-range link
     - Join with reliable signal in controlled lab
     - Frames decode, low packet error rate
   * - Channel operation
     - Observe channels using approved test equipment
     - Frequency behavior matches selected configuration
   * - Range / obstruction
     - Repeat packet tests at realistic installations
     - RSSI, PER, retries and join performance logged
   * - Mode switch (if supported)
     - Test alternate PHY with compatible peers
     - Switch succeeds without losing network stability
   * - Recovery
     - Introduce temporary attenuation or blocked route
     - Recovery behavior and timing recorded

Suggested test log fields
-------------------------

Record timestamp, DUT part number, board revision, SDK/stack version, FAN profile,
regulatory domain, PHY mode, channel plan, output power, antenna model, TX/RX location,
RSSI/noise or available quality readings, sent/received packet counts, packet error rate,
route/path state and observed failure symptoms.

Common troubleshooting symptoms
-------------------------------

.. list-table::
   :header-rows: 1
   :widths: 32 68

   * - Symptom
     - Likely areas to check
   * - No packet detected
     - Incorrect band/channel, antenna connection, radio inactive, clock or matching mismatch
   * - Preamble seen, no valid frame
     - PHY mode/SFD/header mismatch, weak signal, interference or unsupported coding
   * - High retries
     - Poor link margin, channel congestion, antenna placement or hidden node effects
   * - Joins fail with RF healthy
     - Check MAC/network settings, profile compatibility, authentication and certificates
   * - OFDM unavailable
     - Radio, stack, firmware or FAN profile lacks required mode support

.. warning::

   Do not conduct an unsupervised conducted-RF or spectrum test with an antenna disconnected
   from a transmitter when the hardware instructions prohibit it. Use correct attenuators and
   RF-rated fixtures.

.. END:main_content:6:0
