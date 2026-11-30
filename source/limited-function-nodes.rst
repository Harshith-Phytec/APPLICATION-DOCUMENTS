Limited Function Nodes (LFNs) and power constraints
===================================================

LFNs were introduced with Wi-SUN FAN 1.1 for constrained, typically battery-powered endpoints. An LFN discovers and joins a compatible PAN, sends/receives its own IPv6 traffic and relies on a capable parent for network forwarding. An LFN does not forward packets on behalf of other endpoints and does not act as a parent to further nodes.

FAN 1.0 / FAN 1.1 scope
-----------------------

.. list-table::
   :header-rows: 1

   * - Capability
     - FAN 1.0
     - FAN 1.1
   * - FFN mesh routing
     - Supported
     - Supported
   * - Explicit LFN role
     - Not defined as FAN 1.0 role
     - Introduced
   * - LFN parenting
     - Not applicable
     - Requires compatible PAN and capable parent
   * - Optional/advanced PHY modes
     - Depends on specified profile/hardware
     - Depends on FAN 1.1 profile, region and hardware

Why LFN receive scheduling matters
----------------------------------

A battery-powered device cannot listen continuously without consuming substantial energy. An LFN uses limited receive opportunities and its parent buffers or coordinates downlink delivery according to supported FAN 1.1 mechanisms. Sending frequent application reports or requiring very low downlink latency increases power use. Design the sensing/reporting interval together with parent reachability and battery-life requirements.

Practical hardware allocation
-----------------------------

.. list-table::
   :header-rows: 1

   * - Hardware/firmware part
     - FFN / router implementation
     - LFN / endpoint implementation
   * - Radio MCU and antenna
     - Continuous/network-scheduled receiver; mesh forwarding
     - Low-duty-cycle operation with defined wake windows
   * - Application MCU
     - May host sensor or relay control
     - Often measures sensor/meter and sleeps
   * - Nonvolatile memory
     - Certificates, keys, configuration, logs
     - Identity, secure keys, state/configuration
   * - Power supply
     - Typically always-on/adequately provisioned
     - Battery budget drives sleep and interval choices
   * - Networking software
     - PAN participation, RPL forwarding
     - PAN attachment and IPv6 endpoint functions

Compatibility and provisioning checklist
----------------------------------------

* Confirm BR and prospective parent support the required FAN 1.1 LFN profile.

* Confirm certificate chain, device identity, PHY/channel plan and regional compatibility.

* Validate whether the parent accepts LFNs and which timing/profile parameters are provisioned.

* Measure actual battery-current profile, wake duration, join time and retransmission count.

.. note::

   LFN behaviour varies by FAN 1.1 feature set and implementation. Do not extrapolate Silicon Labs-specific Linux BR configuration flags to all manufacturers.

