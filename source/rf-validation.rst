Hands-On RF Validation and Engineering Checklist
================================================

Suggested laboratory exercise
-----------------------------

Use two approved Wi-SUN-capable nodes and, if required, a Border Router. Record the exact board revision, antenna, firmware/SDK release, FAN profile, frequency region, channel plan and PHY mode before starting. Follow the vendor test procedure rather than assuming command names are interchangeable across platforms.

#. Set both nodes to compatible, locally permitted radio parameters and verify successful joining.
#. Log an application packet sequence and capture packet success/failure counts.
#. Measure RSSI or receiver metrics at multiple positions and antenna orientations.
#. Repeat with a known obstacle; compare packet success and retry behavior.
#. If a router is available, compare direct versus multi-hop packet paths.
#. Restore baseline placement, record observations and summarize limitations.

Troubleshooting quick reference
-------------------------------

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Symptom
     - Possible cause
     - First check
   * - No frames detected
     - PHY / channel mismatch; antenna issue
     - Region, channel plan, antenna
   * - Frames received but no join
     - Security / FAN configuration failure
     - Joining state and credentials
   * - High retries / CRC errors
     - Interference, weak link, timing mismatch
     - Channel occupancy, radio stats
   * - Poor range
     - Antenna detuning, enclosure, path loss
     - S11, placement, measured RSSI
   * - Good RF but no application data
     - IP routing / application transport fault
     - Route, Border Router, server

.. warning::

   RF compliance and safety take priority over debugging convenience. Do not disable certified channel or power limitations or bypass required deployment security to make a demonstration work.

Summary
-------

RF design is the foundation of reliable Wi-SUN communication. Frequency and wavelength describe the carrier; PHY modulation carries bits; channels and hopping schedule radio use; antennas and propagation govern received power; and receiver sensitivity, noise and packet statistics determine usable link quality. The next document examines the Wi-SUN Physical Layer and radio transmission in greater protocol depth.

Core Technical References
-------------------------

* `Wi-SUN Alliance, FAQs <https://wi-sun.org/faqs/>`__
* `Wi-SUN Alliance, Wi-SUN Overview (Aug 2025) <https://wi-sun.org/wp-content/uploads/Wi-SUN-Overview-NAInterop-August-2025-r2.pdf>`__
* `Texas Instruments, Wi-SUN FAN Stack Software Overview <https://www.ti.com/document-viewer/lit/html/SWRA714B>`__
* `Silicon Labs, UG103.01 Wireless Networking Application Development Fundamentals <https://www.silabs.com/documents/public/user-guides/ug103-01-fundamentals-wireless-network.pdf>`__
* `Silicon Labs, EFR32 RF Evaluation Guide <https://docs.silabs.com/rail/2.19.0/efr32-rf-eval-guide/04-reception-test>`__
