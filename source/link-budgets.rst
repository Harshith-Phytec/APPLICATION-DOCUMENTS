Propagation, Path Loss and Link Budgets
=======================================

RF energy spreads as it travels. In free space, the expected path loss increases with both distance and frequency. Buildings, foliage, terrain, equipment cabinets, antenna height, reflections and interference further affect the received signal. A line-of-sight path is not automatically free of fading or interference.

Free-space path loss (FSPL)
---------------------------

For distance d in kilometers and frequency f in MHz: FSPL(dB) = 32.44 + 20 log10(d) + 20 log10(f). This ideal model excludes walls, foliage, diffraction, cable losses and other environmental effects.

.. list-table::
   :header-rows: 1
   :widths: auto

   * - Illustrative path
     - FSPL (approximately)
   * - 915 MHz, 0.1 km
     - 71.7 dB
   * - 915 MHz, 1 km
     - 91.7 dB
   * - 915 MHz, 2 km
     - 97.7 dB

Received-power and link-margin example
--------------------------------------

A simplified link equation is Pr(dBm) = Pt(dBm) + Gt(dBi) + Gr(dBi) − Lt(dB) − Lr(dB) − Lpath(dB), where G terms are antenna gains, L terms are feeder losses and Lpath is path loss. Assume Pt = +14 dBm, Gt = Gr = +2 dBi, Lt = Lr = 1 dB, and path loss = 100 dB. Then Pr = −84 dBm. If receiver sensitivity for the selected PHY is −100 dBm, the idealized sensitivity margin is 16 dB.

This margin is not a guarantee of reliable delivery: fading, interference, duty cycle, channel hopping, device orientation and packet size all affect observed reliability. Use measured packet error rate and link statistics in addition to power estimates.

Fade margin and deployment planning
-----------------------------------

* Reserve margin for intermittent fading and changing weather or obstacles.
* Avoid locating antennas inside metal cabinets without an engineered RF feedthrough.
* Test the weakest and most obstructed links, not only a nearby bench setup.
* Evaluate both uplink and downlink: RF links may be asymmetric.

.. note::

   The values above are teaching examples rather than approved Wi-SUN range claims. Use the exact selected radio PHY datasheet and real field measurements for design sign-off.
