.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: WI-SUN FIELD AREA NETWORK

Document 16 of 17  |  In-Depth Technical Engineering Guide

PHY • MAC • FHSS • Join • EAP-TLS • RPL • IPv6 • Border Router · Linux commands • Firmware C • Python analysis • Case studies

**Scope.** Focuses on Wi-SUN FAN. Exact log names, counters, commands, data types and debug interfaces depend on device role, FAN profile, Silicon Labs/TI SDK, hardware and regional configuration.

1. Engineering Approach to Wi-SUN Diagnostics
---------------------------------------------

Wi-SUN FAN combines RF, 802.15.4 MAC, channel hopping, secure admission, 6LoWPAN, IPv6 and RPL. A network may successfully join but still fail to deliver application data. Fault isolation therefore needs independent evidence from each layer rather than relying on one status LED or an “operational” message.

1.1 System observation path
~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   Meter / Sensor → Application → UDP/IPv6 → 6LoWPAN
             ↓                          ↓
         Local UART/I2C          RPL / Neighbor table
                                        ↓
                                MAC + FHSS + PHY
                                        ↓
                                  Mesh forwarders
                                        ↓
                      Border Router → IPv6 backhaul → HES

1.2 Core troubleshooting principles
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Start from the symptom and locate the lowest failing layer; do not change many settings simultaneously.

- Record firmware/SDK version, FAN profile, RF region, board revision, network name, topology and times.

- Compare a known-good node and failing node under similar RF and traffic conditions.

- Correlate radio events, join transitions, routing updates and application timestamps.

- Use repeatable test traffic and save observations before making a configuration change.

.. list-table::
   :header-rows: 1

   * - Layer
     - Typical evidence
     - Typical fault
   * - PHY
     - RSSI, CRC/errors, noise, permitted channels
     - Mismatch or low RF margin
   * - MAC/FHSS
     - Retries, frame success, schedule/channel state
     - Link instability or schedule issue
   * - Security
     - EAP-TLS stages, trust-chain outcome
     - Certificate / identity / policy failure
   * - RPL/IPv6
     - Parent, rank, route, prefix, reachability
     - No suitable upstream/downstream route
   * - Application
     - Request IDs, sequence numbers, ACKs
     - Service endpoint / serialization / timeout

**Warning.** Do not enable unauthenticated joining, export private keys or change radio frequencies simply to accelerate debugging. Preserve site security and regulatory compliance.

2. Monitoring Architecture and Baseline Metrics
-----------------------------------------------

Monitoring should report the state of each radio node and the end-to-end path. The data model should include identity, join stage, selected parent, IPv6 address, uptime, application delivery, RSSI/link statistics and routing health.

2.1 Recommended telemetry fields
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Metric
     - Interpretation
     - Collection advice
   * - Join state
     - Discovery, authentication, configuration, routing, operational
     - Timestamp each transition
   * - Join duration
     - Time from attempt until operational
     - Record median, p95 and failures
   * - Neighbor count
     - Visible or tracked nearby peers
     - Compare with route viability
   * - Parent changes
     - Potential RF instability/topology changes
     - Record old/new parent and time
   * - RSSI / RSL
     - Received level; not a delivery guarantee
     - Read with PER and interference
   * - MAC retries
     - Possible radio loss or contention
     - Normalize by transmission volume
   * - Packet error rate
     - Incorrect/lost packets in controlled test
     - Capture sample size and conditions
   * - RPL rank/ETX
     - Path-quality/route-selection indicators
     - Compare over time
   * - IPv6/app RTT
     - Reachability and latency
     - Specify timeout and interval
   * - DCU backhaul status
     - Ethernet/LTE route and service availability
     - Measure independently of PAN

2.2 Sample structured event record
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
     "time":"2026-11-23T10:00:00Z",
     "node":"meter-node-04",
     "event":"parent_change",
     "old_parent":"node-02",
     "new_parent":"node-07",
     "rssi_dbm":-82,
     "join_state":"operational",
     "sdk":"record-deployed-version"
   }

:download:`Download event.json <_static/examples/event.json>`

Values shown are synthetic examples for a log schema; do not treat them as a device measurement.

**Note.** Counter availability and semantics vary with firmware. Always distinguish counters that reset on restart from lifetime counters, and distinguish dropped packets from deliberate application rate limiting.

3. RF and PHY Fault Investigation
---------------------------------

An RF diagnosis starts with power, antenna, hardware clock, PHY profile and interference. RSSI is a received-power measure; poor SNR, CRC errors or high packet error rate can occur even if RSSI appears strong. Distinguish packet loss, noise, receiver saturation, path obstruction and incorrect modulation/channel settings.

3.1 Radio investigation checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Confirm supply voltage stability, radio clock settings, board hardware and antenna connection.

#. Compare configured region, PHY mode, channel plan, unicast/broadcast hopping parameters and channel mask.

#. Measure receive quality while collecting delivered frames, CRC errors and retries.

#. Inspect antenna polarization, cable/connector loss and nearby interferers.

#. Repeat the same controlled packet trial at multiple placements.

#. Do not interpret a single RSSI measurement as coverage certification.

3.2 Useful measurements and calculations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Packet error rate (PER) = failed expected packets / total expected packets. Example: 25 lost out of 1000 = 2.5%. Delivered application message rate and MAC-level PER differ because retransmissions may hide some link losses.

Link budget (simplified dB) = TX power (dBm) + TX antenna gain (dBi) − path loss (dB) + RX antenna gain (dBi) − insertion losses (dB). This is a planning estimate, not field proof.

.. list-table::
   :header-rows: 1

   * - Observation
     - Likely check
   * - No RF frames at all
     - Clock, driver, channel plan, antenna, PHY mismatch
   * - Frames detected but many CRC errors
     - Noise, RF margin, PHY, clocks
   * - High RSSI and high PER
     - Interference, saturation, contention or decoding issue
   * - Only distant nodes fail
     - Obstructions, link budget, antenna positioning
   * - Only certain times fail
     - Periodic interferer, backhaul power or duty-cycle event

**Warning.** Antenna removal, high TX power or unapproved channel sweeping may damage hardware or violate regulatory limits. Use approved laboratory procedures and test equipment.

4. MAC, Frequency Hopping and Channel Diagnostics
-------------------------------------------------

A FAN node does not simply transmit on an arbitrary fixed channel. Unicast and broadcast schedules, timing and channel selection must be compatible. Failure to learn or track required schedules may affect data exchange even if PHY settings match.

4.1 MAC and FHSS evidence
~~~~~~~~~~~~~~~~~~~~~~~~~

- Frame submission, transmission status, acknowledgement and retry counts.

- Channel-plan alignment, channel mask, operating mode and relevant dwell/interval settings.

- Event timestamps and any vendor-supported schedule or neighbor information.

- Airtime/contention, unexpected traffic bursts and node reboot or clock drift.

4.2 Distinguishing ACK from end-to-end delivery
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A MAC acknowledgement confirms a particular link-layer frame exchange when ACK is used; it does not establish delivery to the cloud server. A forwarded packet may fail at a later hop, IPv6 layer, firewall or application endpoint.

4.3 Layer-by-layer test
~~~~~~~~~~~~~~~~~~~~~~~

#. Run a local neighbor test and inspect MAC retry or error changes.

#. Check network routing and parent state after link recovery.

#. Send an IPv6 probe to a reachable mesh endpoint and then to the Border Router.

#. Send identified application payloads to the final server and confirm matching acknowledgements.

**Note.** Frequency-hopping packet capture requires an appropriate synchronized/compatible radio sniffer. A static-channel sniffer can miss legitimate transmissions; an apparently empty capture is not proof of no traffic.

5. Network Joining and Certificate Troubleshooting
--------------------------------------------------

The joining procedure has distinct stages: PAN discovery/selection, authentication, PAN configuration, routing configuration and operational status. The exact event names vary by SDK; log stage, duration and failure reason.

.. list-table::
   :header-rows: 1

   * - Join symptom
     - Diagnostic priority
   * - No PAN seen
     - RF region/PHY/channel and reachability
   * - Discovered PAN but authentication fails
     - Trust anchor, X.509 certificate, EAP-TLS policy, keys
   * - Authentication succeeds but PAN config stalls
     - Config traffic, link quality, timing
   * - PAN config completes, routing stalls
     - Parent selection, DIO/RPL, IPv6 configuration
   * - Operational but no application data
     - Route, firewall, destination address, service

5.1 Capture meaningful authentication evidence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Device certificate issuer/subject, expiration and fingerprint (never private-key bytes).

- Configured trust anchors, policy constraints and authentication endpoint reachability.

- Explicit error codes or state transitions rather than only generic “failed” messages.

- Clock/certificate-validity issues and credential changes during deployment.

5.2 Host-side certificate inspection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   openssl x509 -in device.crt -noout -subject -issuer -dates
   openssl x509 -in device.crt -noout -fingerprint -sha256
   openssl verify -CAfile trusted-ca.pem device.crt

Host-side OpenSSL checks verify properties of local PEM files. They do not recreate the entire Wi-SUN EAP-TLS authentication exchange. Embedded devices may store credentials in proprietary or secure-element formats.

**Warning.** Never copy private keys into diagnostic archives or circumvent authentication to “fix” joining. If certificate trust fails, fix provisioning and validate the complete chain.

6. RPL Routing, Parent Selection and Recovery
---------------------------------------------

Routing Protocol for Low-Power and Lossy Networks (RPL) forms paths through a DODAG. Parent preference, rank and link metrics may change when radio conditions change. Parent switching is not automatically a fault; frequent oscillation or unreachable prefixes warrants investigation.

6.1 Routing measurements to collect
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Indicator
     - Meaning for diagnosis
   * - Preferred parent
     - Current upstream next hop
   * - Parent changes per hour
     - Route stability indicator
   * - RPL rank
     - Relative topological position, not hop count
   * - ETX or equivalent metric
     - Expected transmissions or implementation-specific link cost
   * - Neighbor age/status
     - Staleness and reachability
   * - DAO / downward route info
     - Availability of downward reachability, if supported
   * - Hop-level RTT / loss
     - Where forwarding degrades

6.2 Example of route failure diagnosis
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Node A is operational but messages intermittently fail. Logs show frequent changes between parent B and C. Test separately: verify parent B/C RF statistics; identify channel/power interference; inspect route/neighbor counters; test packet delivery through each potential parent; then evaluate placement, network density and traffic pattern.

6.3 RPL control messages
~~~~~~~~~~~~~~~~~~~~~~~~

- DIO: communicates DODAG information and supports upward routing formation.

- DIS: can solicit DODAG information.

- DAO / DAO-ACK: may advertise and acknowledge downward routing information, depending on implementation.

**Note.** A route can exist while the backhaul or destination server is down. Correlate route evidence with outside-network connectivity before altering radio routing.

7. Linux Border Router and Backhaul Diagnostics
-----------------------------------------------

A Linux-hosted Border Router typically has separate radio interface management and an external IP backhaul. Some designs use a radio co-processor; the exposed virtual interface and daemon names are vendor-specific.

7.1 Generic Linux diagnostic commands
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ip -br addr
   ip -6 address show
   ip -6 route show
   ip -6 neigh show
   sysctl net.ipv6.conf.all.forwarding
   ip -s link show
   sudo journalctl -b --no-pager | tail -n 100
   sudo ss -lntup
   ping -6 -c 5 <REACHABLE_IPV6>
   sudo tcpdump -ni <INTERFACE> 'ip6 or icmp6' 

Replace placeholders before running the commands. The virtual Wi-SUN interface might not have a common name. Check the Border Router vendor manual to identify radio host daemon, RCP interface and interface ownership.

7.2 Interpreting Linux evidence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- No upstream default route: network may be joined but cannot reach remote IP destinations.

- IPv6 forwarding disabled: routed traffic may be blocked on a Linux-based router design.

- Firewall dropping ICMPv6 or application traffic: connectivity checks can mislead unless policy is reviewed.

- RCP connection errors in logs: inspect UART/SPI pins, baud rate, firmware compatibility and reset.

**Warning.** Do not disable the production firewall or flush IPv6 routes without a rollback plan. Avoid broad packet captures that include credentials or personally identifiable telemetry.

8. Firmware C Example — Safe State and Fault Logging
----------------------------------------------------

The following standalone ISO C example records observable stage transitions with timestamps. Connect the event callback to actual Wi-SUN stack events in your selected Silicon Labs SDK; the enum is intentionally generic.

.. code-block:: c

   #include <stdint.h>
   #include <stdio.h>
   
   typedef enum {
     ST_DISCONNECTED, ST_DISCOVERY, ST_AUTH,
     ST_PAN_CONFIG, ST_ROUTING, ST_OPERATIONAL, ST_FAILED
   } stage_t;
   
   static stage_t current = ST_DISCONNECTED;
   
   static const char *stage_name(stage_t s) {
     switch (s) {
       case ST_DISCOVERY: return "discovery";
       case ST_AUTH: return "authentication";
       case ST_PAN_CONFIG: return "pan_configuration";
       case ST_ROUTING: return "routing";
       case ST_OPERATIONAL: return "operational";
       case ST_FAILED: return "failed";
       default: return "disconnected";
     }
   }
   
   void log_join_event(stage_t next, uint32_t uptime_ms,
                       int error_code) {
     if (next == current && error_code == 0) return;
     printf("t_ms=%lu old=%s new=%s err=%d\n",
         (unsigned long)uptime_ms, stage_name(current),
         stage_name(next), error_code);
     current = next;
   }

:download:`Download fault_log.c <_static/examples/fault_log.c>`

8.1 Silicon Labs Wi-SUN API areas to inspect
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Current SDK reference documentation describes APIs for join state, neighbor data, network information and stack statistics. For example, sl_wisun_get_join_state and related sl_wisun_* functions are version-dependent and should be checked against the installed API header. Statistics groups may include PHY, MAC, FHSS, Wi-SUN and network layers.

**Note.** Do not paste pseudocode callback names or assume old APIs exist unchanged in new SDKs. Confirm signatures, availability and event threading for the exact release installed.

9. Python Example — Analyze Packet and Latency Logs
---------------------------------------------------

This Python 3 utility analyzes a CSV log of application packet observations. CSV columns: seq,send_ms,recv_ms. A missing receive time represents a packet not observed by the receiver. This measures application-observed delivery, not raw PHY PER.

.. code-block:: python

   #!/usr/bin/env python3
   import csv, sys, statistics
   
   rows = list(csv.DictReader(open(sys.argv[1],
                                 newline="", encoding="utf-8")))
   total, latencies, missing = len(rows), [], 0
   for row in rows:
       try:
           tx = float(row["send_ms"])
           rx = float(row["recv_ms"])
           latencies.append(rx - tx)
       except (ValueError, KeyError, TypeError):
           missing += 1
   
   print("packets_sent:", total)
   print("packets_received:", len(latencies))
   print("not_received:", missing)
   if total:
       print("delivery_percent:", round(100*len(latencies)/total, 2))
   if latencies:
       print("mean_latency_ms:", round(statistics.mean(latencies), 2))
       print("max_latency_ms:", round(max(latencies), 2))

:download:`Download analyze_packets.py <_static/examples/analyze_packets.py>`

9.1 Example input
~~~~~~~~~~~~~~~~~

.. code-block:: text

   seq,send_ms,recv_ms
   1,0,95
   2,1000,1092
   3,2000,
   4,3000,3101

:download:`Download sample.csv <_static/examples/sample.csv>`

For this four-row demonstration, delivery is 75% and latency is computed for received packets only. For a production tool, reject duplicate sequence IDs, negative latency, mismatched clocks and delayed responses. Prefer a common monotonic time base for RTT or synchronized timestamp sources for one-way delay.

9.2 Useful calculation definitions
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Application delivery percentage = 100 × uniquely received messages / uniquely transmitted messages.

- Join success percentage = 100 × successful join attempts / all join attempts.

- Outage duration = time from loss of required service to verified restoration.

**Warning.** Packet and latency measurements need a defined observation interval and traffic workload. A single short trial cannot establish site-wide RF reliability.

10. Practical Fault-Injection and Acceptance Tests
--------------------------------------------------

Controlled fault injection validates that a system can recover after realistic disruptions. Perform tests only in a lab or approved maintenance window with a rollback method.

.. list-table::
   :header-rows: 1

   * - Test
     - Method
     - Pass evidence
   * - Node reboot
     - Restart one endpoint
     - Rejoin and application recovery logged
   * - Border Router restart
     - Restart BR service/device
     - Mesh service restored; backhaul route healthy
   * - Parent removal
     - Disable a non-critical router
     - Alternate path established where topology allows
   * - Backhaul outage
     - Disconnect Ethernet/LTE temporarily
     - Node state distinguished from external service failure
   * - Weak RF path
     - Move/attenuate within approved setup
     - Degraded link metrics observed; recovery measurable
   * - Certificate rejection
     - Use deliberately untrusted test identity
     - Authentication rejected and logged securely
   * - High-rate traffic
     - Controlled load within system limits
     - Loss/latency/retry trends recorded

10.1 Issue triage sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Reproduce one symptom with timestamps and a stable test message sequence.

#. Collect firmware/SDK, radio plan, role, join state, parent, neighbors and routing evidence.

#. Identify whether failure occurs before or after joining.

#. Check the last successful layer and the first failing layer.

#. Compare counters before and after a controlled repetition.

#. Apply one corrective action, roll back if worsening, and retest.

**Warning.** Do not induce radio interference with uncontrolled transmitters. RF fault injection must comply with spectrum rules and approved laboratory practices.

11. Troubleshooting Reference Matrix
------------------------------------

.. list-table::
   :header-rows: 1

   * - Symptom
     - Root causes to inspect
     - First confirmation
   * - Node cannot find PAN
     - Region/channel/PHY mismatch; antenna
     - PAN discovery logs + RF config
   * - Authentication failure
     - Certificate, CA, private key, TLS policy
     - Specific EAP-TLS stage and error
   * - Routing stuck
     - Poor parent, RPL state, config mismatch
     - Parent/rank/route state
   * - Frequent parent switches
     - Weak link, interference, network load
     - Parent transition log + RSSI/PER
   * - High MAC retries
     - RF margin, contention, FHSS mismatch
     - MAC statistics + controlled trial
   * - Operational but offline
     - Backhaul, IPv6 route, firewall
     - IP routes + app endpoint test
   * - Unidirectional failure
     - Firewall, downstream route, service state
     - Directional probe and packet capture
   * - Intermittent telemetry
     - Buffering, timeouts, packet loss
     - Sequence IDs and delivery statistics
   * - UART RCP errors
     - Wiring, baud, reset, incompatible RCP
     - Kernel/daemon logs
   * - Failure after power cycle
     - Credential persistence, counters, saved config
     - Boot and rejoin trace

11.1 Production diagnostics report template
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Issue ID: \_\_\_\_   Date/time zone: \_\_\_\_   Site and node: \_\_\_\_   Board/radio: \_\_\_\_   SDK/firmware: \_\_\_\_

FAN profile and approved regional PHY: \_\_\_\_   PAN identifier: \_\_\_\_   Parent: \_\_\_\_   Join state: \_\_\_\_

Symptom / expected behavior: \_\_\_\_   First failing layer: \_\_\_\_   Observed counters: \_\_\_\_

Reproduction steps: \_\_\_\_   Evidence attachments (sanitized): \_\_\_\_

Action taken: \_\_\_\_   Validation result: \_\_\_\_   Owner / rollback: \_\_\_\_

11.2 Escalation criteria
~~~~~~~~~~~~~~~~~~~~~~~~

Escalate with evidence when repeatable faults persist on a known-good approved setup, when security state is unclear, when a routing regression correlates with a firmware version, or when packet handling differs across interoperability configurations. Include reproducible logs and exact stack build identifiers.

12. Deployment Checklist, References and Summary
------------------------------------------------

12.1 Handover checklist
~~~~~~~~~~~~~~~~~~~~~~~

- Node inventory and verified FAN/SDK/firmware versions recorded.

- Approved RF channel plan, power, profile and antenna configuration recorded.

- Security trust chain and renewal/revocation procedures verified without exposing secrets.

- Baseline join times, parent stability, delivery and application latency captured.

- Failure and recovery tests run, with evidence archived.

- Border Router backhaul, IPv6 routing, firewall and service health checked.

- Dashboards, alarms, owner contacts and escalation criteria documented.

12.2 Official technical references
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- `Silicon Labs — Wi-SUN Network Measurement Application <https://docs.silabs.com/wisun/latest/wisun-network-performance-measurement-app/>`_

- `Silicon Labs — Wi-SUN Stack API <https://docs.silabs.com/wisun/latest/wisun-stack-api/sl-wisun-api>`_

- `Silicon Labs — Join State and Connection Details <https://docs.silabs.com/wisun/latest/wisun-connection-details/>`_

- `Silicon Labs — Wi-SUN Getting Started, Network <https://docs.silabs.com/wisun/latest/wisun-getting-started-development/03-wisun-network>`_

- `Texas Instruments — Wi-SUN FAN Debugging <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/8.30.00.121/exports/docs/ti_wisunfan/html/wisun-guide/debugging-index.html>`_

- `Texas Instruments — Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/8.30.01.01/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

- `Silicon Labs — Wi-SUN Node Monitoring Example <https://github.com/SiliconLabs/wisun_applications/blob/main/wisun_node_monitoring/README.md>`_

12.3 Summary
~~~~~~~~~~~~

Effective Wi-SUN troubleshooting depends on independent RF, MAC/FHSS, security, RPL/IPv6 and application evidence. Use structured logs, version-aware SDK diagnostics, controlled experiments and full end-to-end tests. A node reporting “operational” is a useful milestone, not proof that all upstream and downstream communication is working.

**Note.** All code and output schemas are educational reference material. Validate SDK-specific APIs, security assumptions and test settings against the selected vendor software and applicable regional requirements.

.. END:main_content:0:0
