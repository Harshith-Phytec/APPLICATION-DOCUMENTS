Engineering validation and troubleshooting
==========================================

Use a layered test sequence. Record exact hardware, firmware/SDK version, regional domain, FAN 1.0/1.1 profile, channel plan, credentials and radio settings before comparing logs or reproducing results.

.. list-table::
   :header-rows: 1

   * - Symptom
     - Likely layer / causes
     - First checks
   * - No PAN found
     - PHY / scanning / region
     - Correct band and channels, antennas, BR advertisements, PHY mode.
   * - Join fails at authentication
     - Credentials / EAP-TLS / clock
     - Trust anchor, certificate chain, device identity, validity period.
   * - Node joins but cannot send
     - IPv6 / RPL / next hop
     - Addresses, parent, RPL rank, route state, 6LoWPAN, retries.
   * - Uplink works, downlink fails
     - Routing / firewall / application
     - Downstream registration, BR route, IPv6 ACLs, endpoint listener.
   * - High latency / lost messages
     - RF / scheduling / congestion
     - Link metrics, channel occupancy, hop count, LFN listen interval.
   * - BR has internet but PAN fails
     - BR host vs radio separation
     - Host daemon, RCP link, RF configuration, authentication logs.
   * - Battery drains quickly
     - LFN scheduling / retry load
     - Wake duty cycle, reporting period, RF retries, parent stability.

Verification checklist
----------------------

* BR: PAN formed; Wi-SUN radio active; expected PAN profile and channel settings loaded.

* Endpoint: authenticated, configured, IPv6 address assigned and stable parent visible.

* RPL: parent/rank reasonable; BR route to node present; alternative paths understood.

* Data: known UDP/application message reaches HES and payload fields are validated.

* Reverse path: authorised command or test datagram reaches the node and response is seen.

* Operations: logging, certificate rotation, firmware upgrade, RF measurements and fault recovery documented.

Notes and warnings for integration
----------------------------------

.. note::

   Vendor configuration examples are not interoperable commands: use the exact hardware and SDK reference manual for API names, BR daemon configuration, radio transport and diagnostic commands.

.. warning::

   Ensure transmit power and frequency plan comply with the deployment country’s current regulations. Do not copy US/EU channel settings into an India deployment without regulatory verification.

Summary
-------

The BR is the PAN root and external IPv6 routing boundary; FFNs form the forwarding mesh; FAN 1.1 LFNs are reduced-duty-cycle endpoints that use compatible parent devices. PHY/MAC transmit each wireless hop, 6LoWPAN adapts IPv6 to constrained radio links, RPL manages mesh paths, and authentication/security protect admission and link operation. Debug each function independently before blaming the application or radio.

References (official / vendor technical documentation)
------------------------------------------------------

* `Wi-SUN Alliance: FAQs <https://wi-sun.org/faqs/>`_

* `TI: Wi-SUN FAN Stack Software Overview (SWRA714B) <https://www.ti.com/document-viewer/lit/html/SWRA714B>`_

* `TI: Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

* `Silicon Labs: Wi-SUN Router (FFN) <https://docs.silabs.com/wisun/latest/wisun-router-ffn/>`_

* `Silicon Labs: Wi-SUN Limited Function Nodes <https://docs.silabs.com/wisun/latest/wisun-lfn/>`_

Technical scope: FAN architecture overview. Detailed standards text remains authoritative over illustrative sequences.

