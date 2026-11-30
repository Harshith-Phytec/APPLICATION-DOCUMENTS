.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: WI-SUN FIELD AREA NETWORK

Document 17 of 17  |  In-Depth Technical Integration Guide

EFR32FG28 sensor / meter node  •  Wi-SUN FAN mesh · Linux Border Router / radio co-processor  •  IPv6 / UDP · Backhaul  •  Collector  •  Diagnostics  •  Security  •  Validation

**Scope.** This document provides a reproducible integration architecture and executable Linux/Python examples. Wi-SUN node-side interfaces are deliberately SDK-adaptation templates; the exact Silicon Labs Wi-SUN SDK release, PHY profile, radio board and certificates must be confirmed before building production firmware.

1. Learning Objectives and System Overview
------------------------------------------

This capstone guide follows one telemetry value from an energy meter or sensor, through a Wi-SUN-enabled EFR32 node, across one or more RF hops, through the Border Router, and into an IPv6 application service. The return path for application-level acknowledgement and optional authorized commands is also considered. Unlike a simple point-to-point radio demo, a real FAN implementation must validate secure network admission, routing, network-layer reachability, and application behavior independently.

1.1 Working example
~~~~~~~~~~~~~~~~~~~

A field device reads an electrical meter using its local UART/RS-485 protocol (or a sensor over I2C), assembles a compact telemetry message and sends it to an IPv6 UDP collector. The field node uses a supported Wi-SUN stack and FAN configuration. Router-capable mesh peers relay packets when required. The Border Router terminates the FAN topology and routes IPv6 packets to a reachable backhaul network. A Linux collector validates, logs and acknowledges each application message.

.. list-table::
   :header-rows: 1

   * - Element
     - Example implementation
     - Output or responsibility
   * - Field device
     - Energy meter / sensor + MCU interface
     - Measurement and quality/status
   * - Radio node
     - EFR32FG28 with supported Wi-SUN FAN SDK
     - Secure IPv6/UDP endpoint
   * - Intermediate peer
     - Wi-SUN FFN, if topology requires it
     - Mesh multi-hop packet forwarding
   * - Border Router
     - Linux DCU + compatible EFR32 Wi-SUN RCP
     - FAN root and IPv6 reachability
   * - Backhaul
     - Ethernet or compatible cellular IPv6 path
     - Route to collector/server
   * - Collector
     - Linux host running Python UDP service
     - JSON validation, persistence, ACK

1.2 Standards and application boundaries
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Wi-SUN FAN governs network behavior such as compatible PHY/MAC operation, secure admission, IPv6 adaptation and routing.

- The smart meter protocol, JSON schema, application acknowledgment, dashboard and cloud ingestion are application decisions.

- The example assumes IPv6 reachability across the selected backhaul; NAT64 or an application gateway is a separate design choice if only IPv4 is available.

**Note.** An application ACK is different from an IEEE 802.15.4 MAC ACK. The first indicates server processing of the identified message; the second, when used, acknowledges a single radio-link exchange.

2. End-to-End Architecture and Data Movement
--------------------------------------------

2.1 Logical implementation diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ┌──────────────────────── FIELD AREA NETWORK ────────────────────────┐
   │ Meter/Sensor → UART/I2C → EFR32FG28 Wi-SUN Node                    │
   │                              │                                    │
   │                         802.15.4g/e PHY + MAC                     │
   │                              ↓                                    │
   │                     Wi-SUN FFN Router (optional)                   │
   │                              ↓  (one or more RF hops)             │
   │                   EFR32 RCP attached to Linux BR                   │
   └──────────────────────────────┬──────────────────────────────────────┘
                                  ↓ IPv6 forwarding / routing
                           Linux Border Router
                                  ↓ Ethernet / IP backhaul
                           IPv6 UDP Collector
                                  ↓
                            Database / HES / UI

The Border Router in a vendor implementation can run Wi-SUN host logic on Linux and communicate with the radio co-processor over an interface supported by its RCP firmware. The exact control protocol and interface transport are implementation-specific.

2.2 Packet flow and what changes at each hop
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Stage
     - Logical content
     - What happens
   * - Application
     - JSON telemetry + sequence number
     - Measurement payload and validity are defined
   * - Transport
     - UDP header + payload
     - Destination/source port and checksum
   * - Network
     - IPv6 header + UDP datagram
     - Source/destination addresses and hop limit
   * - Adaptation
     - 6LoWPAN where used by FAN stack
     - Compression and other adaptation functions
   * - Radio link
     - MAC frame + PHY packet
     - Per-hop destination, link security, radio transmission
   * - Router
     - Received frame → IP forwarding
     - Validates link; advances toward route destination
   * - Border Router
     - IPv6 packet routed to backhaul
     - Uses external route and firewall policy
   * - Collector
     - UDP payload decoded
     - Schema check, deduplication, storage and ACK

**Warning.** Do not describe MAC link-layer encryption as application end-to-end encryption. If the threat model requires confidentiality all the way to the server, use an appropriate end-to-end application security design in addition to FAN link protection.

3. Bill of Materials and Environment Preparation
------------------------------------------------

.. list-table::
   :header-rows: 1

   * - Component
     - Minimum integration information
   * - EFR32 radio board
     - Exact model, RF band, antenna, board revision and compatible Wi-SUN SDK
   * - Linux controller/DCU
     - CPU/OS, storage, host-to-RCP port and power/reset controls
   * - Wi-SUN RCP image
     - Compatible image for selected EFR32 part and border-router software
   * - Meter or sensor
     - Supported electrical interface, baud rate/bus address, protocol document
   * - Networking
     - IPv6 backhaul addresses/prefix, router policy, listening UDP port
   * - Security
     - Site-specific CA/trust and node identity certificates, protected private keys
   * - Tools
     - Serial console, Python 3, tcpdump, iproute2, journalctl, optional Wireshark

3.1 Preflight validation
~~~~~~~~~~~~~~~~~~~~~~~~

#. Verify that the selected EFR32FG28 target and radio board are supported by the installed Wi-SUN SDK and the intended FAN 1.0/1.1 profile.

#. Confirm regional RF approval, antenna configuration, channel plan, operating mode and transmit power.

#. Connect the RCP to the Linux host using the interface and pinout supported by the reference design.

#. Provision a properly trusted device certificate chain and avoid reusable demonstration private keys in deployed units.

#. Decide whether the application collector is on the Border Router itself or a routed external IPv6 network.

#. Record the firmware, Border Router release, board revision, EUI-64 identity, and all non-secret configuration hashes.

3.2 Example address inventory (documentation placeholders only)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Role
     - Documentation value
   * - Wi-SUN device
     - 2001:db8:100::20
   * - Border Router FAN side
     - 2001:db8:100::1
   * - Collector
     - 2001:db8:200::10
   * - UDP service
     - 56830
   * - Node ID
     - meter-04

All 2001:db8::/32 addresses are RFC 3849 documentation addresses and will not route on the public Internet. Replace them with addresses from your assigned deployment prefixes. Use a ULA prefix only if it is routed within your private network.

**Warning.** Do not copy these placeholder IPv6 addresses into a live configuration or assume the gateway will expose the same interface names and prefixes as this example.

4. Set Up the Wi-SUN Border Router
----------------------------------

In a Linux-hosted Silicon Labs arrangement, the host runs the Border Router software while a compatible EFR32 RCP provides radio functions. The official Silicon Labs wsbrd configuration and reference implementation are the primary guides for host-specific setup. The exact build dependencies and RCP connectivity options can differ by release.

4.1 Recommended bring-up sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Build/flash the correct Wi-SUN RCP firmware for the supported radio board.

#. Install a compatible Border Router package and inspect the sample configuration distributed with that exact revision.

#. Set the correct RCP serial/CPC transport and radio device permissions.

#. Configure the allowed FAN profile, region, PHY/channel settings, network name and approved credentials.

#. Configure the FAN-side IPv6 prefix and any authentication service settings required by the selected architecture.

#. Start the service and inspect the status and host logs before attempting node joins.

#. Verify the Border Router’s backhaul interface, IPv6 routes and application network path.

4.2 Host diagnostics
~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   # Generic Linux diagnostics; not a complete BR installation script
   ip -br link
   ip -6 addr show
   ip -6 route show
   sysctl net.ipv6.conf.all.forwarding
   sudo journalctl -b --no-pager | tail -n 100
   
   # Where the installed wsbrd build supplies this CLI:
   wsbrd_cli status
   
   # If no prefix is reachable from the backhaul, inspect routing.
   ip -6 route get 2001:db8:200::10

The generic Linux commands inspect configured state only. Enable IPv6 forwarding or modify firewall rules only when the selected Border Router architecture requires it, with a rollback plan. The wsbrd_cli command is shown because Silicon Labs documents it for its Linux Border Router; it is not a universal Wi-SUN command.

**Note.** The RCP and Linux host firmware/software versions are a compatibility pair. If the daemon cannot communicate with the RCP, verify interface permission, wiring, clock, transport settings and version compatibility before investigating RF propagation.

5. Configure the EFR32 Field Node and Meter Interface
-----------------------------------------------------

A production node integrates three subsystems: measurement acquisition, application message processing and Wi-SUN stack services. Keep the measurement task independent of the join task; sampled data can be stored or queued while the network is temporarily unavailable.

5.1 Meter reading responsibilities
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Read meter registers using the actual protocol and framing required by the instrument (Modbus RTU, DLMS, or manufacturer format).

- Validate physical-layer timeout, CRC/checksum, unit conversion, scaling factors and freshness before publishing.

- Include source identifier, sequence number, measurement timestamp or uptime and a quality flag.

5.2 Example Modbus-style register decoding — C
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: c

   #include <stdint.h>
   #include <string.h>
   
   /* Example: two 16-bit registers encode an IEEE-754 float.
      Confirm word/byte order and scaling with the meter manual. */
   float regs_to_float(uint16_t reg_hi, uint16_t reg_lo)
   {
       uint32_t bits = ((uint32_t)reg_hi << 16) | reg_lo;
       float result;
       memcpy(&result, &bits, sizeof result);
       return result;
   }

:download:`Download meter.c <_static/examples/meter.c>`

This helper only decodes two register words. A real Modbus implementation must also implement UART/RS-485 control, CRC-16, slave addressing, request/response timing and exception handling. It is not an actual meter driver.

5.3 Firmware scheduling pattern
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   Meter sampling task ──> validated sample ──> bounded queue
                                                │
   Wi-SUN join/state events ──> connectivity ----┤
                                                ↓
                                    UDP send + retry policy
                                                ↓
                                 ACK handling / local log

**Warning.** Never treat a decoded float as valid before verifying meter CRC, data ordering and plausible physical range. Incorrect byte order can create realistic-looking but false telemetry.

6. Application Payload and Delivery Semantics
---------------------------------------------

For interoperability at the application level, define a strict schema independently of the Wi-SUN transport. The example chooses JSON for readability; compact binary, CBOR or another suitable representation may be preferable if bandwidth, airtime or energy is constrained.

6.1 Example uplink payload
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
     "schema": 1,
     "node_id": "meter-04",
     "seq": 1042,
     "uptime_ms": 3456789,
     "voltage_v": 229.7,
     "current_a": 3.12,
     "power_w": 683.9,
     "quality": "valid"
   }

:download:`Download telemetry.json <_static/examples/telemetry.json>`

6.2 Server-side acknowledgment payload
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
     "schema": 1,
     "node_id": "meter-04",
     "seq": 1042,
     "status": "accepted"
   }

:download:`Download ack.json <_static/examples/ack.json>`

6.3 Design decisions that must be fixed before deployment
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Topic
     - Recommended behavior
   * - Identity
     - Bind node identity to authenticated device records, not arbitrary JSON alone
   * - Sequence
     - Monotonic per node with reboot/rollover policy
   * - Duplicate
     - Ignore duplicate sequence after prior successful processing
   * - Timeout
     - Retry conservatively; cap retries and buffer occupancy
   * - Units
     - Encode SI units clearly and reject invalid ranges
   * - Clock
     - Distinguish uptime from UTC; do not fabricate absolute timestamps
   * - Version
     - Use schema version for compatibility
   * - Security
     - Apply transport/application access control as required by deployment

UDP delivery is best-effort; sending a datagram does not guarantee that the application received or stored it. An acknowledgment improves observability, but still requires application design for duplicate processing, dropped ACKs, reboot state and congestion.

**Note.** A UDP payload that exceeds the effective path MTU may be fragmented. Design small bounded messages and validate the chosen payload sizes on the actual FAN and backhaul implementation.

7. Linux Python Collector — Executable Example
----------------------------------------------

This Python 3 collector binds an IPv6 UDP socket, validates a small telemetry schema and writes newline-delimited JSON records. It acknowledges accepted messages. It is a lab reference, not a hardened production server; authentication, rate limits, persistent deduplication and managed storage must be added before deployment.

.. code-block:: python

   #!/usr/bin/env python3
   # collector.py — run: python3 collector.py
   import json, socket, datetime
   HOST, PORT = '::', 56830
   seen = set()  # demo-only, lost on restart
   
   sock = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
   sock.bind((HOST, PORT))
   print(f'Collector listening on IPv6 UDP {PORT}', flush=True)
   
   while True:
       data, peer = sock.recvfrom(2048)
       try:
           msg = json.loads(data.decode('utf-8'))
           node = msg['node_id']
           seq = msg['seq']
           if (not isinstance(node, str) or len(node) > 64 or
               not isinstance(seq, int) or isinstance(seq, bool) or
               seq < 0 or msg.get('schema') != 1):
               continue
           key = (node, seq)
           if key not in seen:
               msg['collector_utc'] = datetime.datetime.now(
                   datetime.timezone.utc).isoformat()
               with open('telemetry.jsonl', 'a', encoding='utf-8') as f:
                   f.write(json.dumps(msg) + '\n')
               seen.add(key)
           ack = {'schema': 1, 'node_id': node, 'seq': seq,
                  'status': 'accepted'}
           sock.sendto(json.dumps(ack).encode(), peer)
       except (UnicodeError, ValueError, KeyError, TypeError):
           continue

:download:`Download collector.py <_static/examples/collector.py>`

7.1 Testing the collector in isolation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Start the collector on a Linux machine with a reachable IPv6 interface. Test with the client code on the next page before involving radio hardware. Set host firewall rules to allow the test UDP port only from approved peers.

**Warning.** The lab server trusts the claimed node_id in JSON and only stores a transient deduplication set. Do not expose it to untrusted public networks or use it for billing/control until device authentication, authorization, persistent storage and safe limits are implemented.

8. Python IPv6 UDP Sender — Executable Lab Test
-----------------------------------------------

Use the sender on any IPv6-capable Linux host with a valid route to the collector. It demonstrates message serialization, transmission, bounded timeout, sequence correlation and confirmation. It does not simulate actual Wi-SUN RF/MAC operation.

.. code-block:: python

   #!/usr/bin/env python3
   # sender.py — run: python3 sender.py <collector_ipv6>
   import json, socket, sys, time
   
   if len(sys.argv) != 2:
       raise SystemExit('usage: python3 sender.py <collector_ipv6>')
   server = sys.argv[1]
   sock = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
   sock.settimeout(3.0)
   
   for seq in range(1, 6):
       msg = {'schema': 1, 'node_id': 'meter-04',
              'seq': seq, 'uptime_ms': int(time.monotonic()*1000),
              'voltage_v': 229.7, 'current_a': 3.12,
              'power_w': 683.9, 'quality': 'valid'}
       payload = json.dumps(msg, separators=(',', ':')).encode()
       sent = time.monotonic()
       sock.sendto(payload, (server, 56830))
       try:
           raw, address = sock.recvfrom(2048)
           reply = json.loads(raw.decode())
           if (reply.get('node_id') == msg['node_id'] and
               reply.get('seq') == seq and
               reply.get('status') == 'accepted'):
               print(seq, 'ACK', round(1000*(time.monotonic()-sent), 1), 'ms')
           else:
               print(seq, 'unexpected reply')
       except (socket.timeout, ValueError, UnicodeError):
           print(seq, 'timeout / invalid ACK')
       time.sleep(1)
   sock.close()

:download:`Download sender.py <_static/examples/sender.py>`

8.1 What constitutes a valid end-to-end test?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Confirm the collector process is listening, a valid IPv6 route exists and the permitted UDP port is open.

- Observe a matching sequence number in the collector’s stored record and the sender’s ACK.

- Measure delivery rate and round-trip time across a defined number of messages, not only one successful packet.

- Run the same validation from the actual Wi-SUN node after integrating its vendor-supported socket APIs.

**Note.** The script times an application ACK round trip; this is not one-way RF latency, MAC retransmission delay or proof of routing along a particular mesh path.

9. EFR32FG28 Wi-SUN Application Integration
-------------------------------------------

On the EFR32 side, prefer the selected Silicon Labs Wi-SUN SDK’s documented socket abstraction and join event APIs over direct raw-radio transmissions. The stack takes care of the Wi-SUN network join, security, IPv6 adaptation, MAC/FHSS and PHY scheduling. Confirm all function prototypes against the installed SDK headers; older proprietary Silicon Labs socket APIs were deprecated/removed in later releases.

9.1 SDK-neutral C integration template (pseudocode)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: c

   /* PSEUDOCODE — NOT A DROP-IN SDK SOURCE FILE */
   void app_on_join_state_changed(join_state_t new_state)
   {
       network_ready = (new_state == JOIN_OPERATIONAL);
   }
   
   void telemetry_task(void)
   {
       sample_t s;
       if (!read_and_validate_meter(&s)) {
           log_event("meter_read_failed");
           return;
       }
       if (!network_ready) {
           queue_bounded_sample(&s);
           return;
       }
       char json_buf[256];
       int len = serialize_sample(json_buf, sizeof json_buf, &s);
       if (len <= 0) {
           log_event("payload_error");
           return;
       }
       /* Use the SDK-supported IPv6/UDP socket API; do not send
          application data through a raw RAIL PHY interface. */
       sdk_udp_send(collector_ipv6, 56830, json_buf, (size_t)len);
   }

9.2 EFR32 implementation checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Generate the application from the appropriate Wi-SUN example/project for the actual SDK release.

#. Map real join events and supported socket APIs; remove all placeholder calls from the pseudocode.

#. Configure the intended FAN profile, PHY, channel plan, certificates and PAN settings.

#. Add non-blocking meter reads or a worker task so UART timeout does not block network-event processing.

#. Bound packet buffers and queue lengths, log failures, and implement conservative transmission intervals.

#. Use sequence-ID acknowledgements only if supported by the application design; never assume a UDP send is delivered.

**Warning.** The example intentionally does not invent Silicon Labs function signatures. A project that compiles for one SDK release may require migration of event and socket interfaces on another.

10. End-to-End Bring-Up and Commissioning Workflow
--------------------------------------------------

10.1 Phase A — Verify software without RF
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Run the Linux collector and sender on a reachable IPv6 local network.

#. Check the JSON schema and ACK behavior; inspect telemetry.jsonl.

#. Test duplicate sequence handling and intentional invalid JSON.

#. Capture baseline RTT and record the test network conditions.

10.2 Phase B — Bring up FAN control and security
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Start the Border Router using the vendor-supported RCP firmware and matching daemon.

#. Confirm an approved regional channel plan and radio identity.

#. Provision real or lab-only certificates according to the selected authentication design.

#. Start the node and inspect discovery → authentication → PAN configuration → routing → operational transitions.

#. Record node IPv6 address, parent and route details.

10.3 Phase C — Integrate telemetry
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Verify meter communications locally before enabling wireless traffic.

#. Send bounded telemetry messages using the supported Wi-SUN UDP socket API.

#. Verify packets reach the collector with the expected node ID and sequence.

#. Confirm ACK response at the node (if implemented), and record losses and duplicate behavior.

#. Repeat tests through an intentionally multi-hop topology, where suitable.

10.4 Phase D — Test backhaul and recovery
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Confirm packets traverse the intended IPv6 backhaul path and firewall.

#. Restart a node, a forwarding router and the Border Router one at a time during approved testing.

#. Disconnect the backhaul temporarily and verify local buffering/controlled retry policy.

#. Restore service and measure rejoin/recovery without losing secrets or corrupting data.

**Note.** Joining, IPv6 reachability, and business application acceptance are distinct milestones. Record evidence for each rather than signing off the deployment after the first successful join.

11. Packet Capture and Linux Diagnostics
----------------------------------------

Linux captures see IPv6 packets on the interface where they are visible; they may not show 802.15.4 radio framing, channel hopping or link-layer security internals. For RF-level capture, use an approved Wi-SUN-capable sniffer/test setup and the matching SDK/tool documentation.

11.1 Useful commands
~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   # Find configured interfaces and IPv6 routes
   ip -br addr
   ip -6 route show
   ip -6 neigh show
   
   # Inspect collector UDP listener / packets
   sudo ss -lunp | grep 56830
   sudo tcpdump -ni <BACKHAUL_IF> 'ip6 and udp port 56830'
   
   # Look for host/BR errors; replace unit name if appropriate
   sudo journalctl -b --no-pager | tail -n 120
   
   # Compare IPv6 reachability and route
   ping -6 -c 4 <COLLECTOR_IPV6>
   ip -6 route get <COLLECTOR_IPV6>

11.2 Diagnose by first failing boundary
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - First unsuccessful boundary
     - Next checks
   * - Meter → MCU
     - UART/RS-485 pinout, baud, CRC, register map, sampling
   * - Node → PAN
     - Approved RF settings, antenna, discovery and trust anchors
   * - Join → IPv6 operational
     - PAN configuration, RPL parent, IPv6 prefix
   * - Wi-SUN node → Border Router
     - Routing state, RF hop quality, MAC retry counters
   * - Border Router → backhaul
     - IPv6 forwarding, upstream route, firewall and link status
   * - Collector → application ACK
     - UDP listener, payload parser, authorization and reply routing

**Warning.** Packet traces can expose operational addresses, network details or application payloads. Minimize captured data, sanitize evidence and comply with site security policies.

12. Reliability, Capacity and Quantitative Testing
--------------------------------------------------

Wi-SUN performance depends on channel plan, topology, radio characteristics, duty cycle, interference, payload size, security overhead and traffic intensity. Demonstration rates should not be represented as guaranteed field-area capacity without measurements on the target site.

12.1 Key measurements
~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Measurement
     - Formula or evidence
   * - Application delivery rate
     - unique ACKed application sequence IDs / sent IDs × 100%
   * - Application RTT
     - ACK reception monotonic time − send monotonic time
   * - Join success rate
     - successful joins / attempted joins × 100%
   * - Recovery time
     - time of restored verified service − time service lost
   * - Hop stability
     - parent switches and route changes during observation window
   * - RF quality
     - RSSI, packet errors, retransmissions, channel-related issues

12.2 Worked illustrative results
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Suppose a node sends 1000 uniquely numbered telemetry records, the collector receives 987 unique IDs and 980 matching ACKs reach the node. Collector-level delivery is 98.7%; sender-confirmed delivery is 98.0%. These are different metrics, since ACKs can be lost even when telemetry is stored. The figures are examples only, not real measurement results.

12.3 Operational test matrix
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Scenario
     - Expected observation
   * - Direct RF path
     - Baseline delivery, RTT and joining time
   * - Two-hop mesh
     - Successful forwarding and changed path metrics
   * - Router unavailable
     - Alternative route if topology supports one
   * - Backhaul disconnected
     - Local network state separate from cloud/service state
   * - Power-cycle node
     - Rejoin, credential persistence, sequence recovery
   * - Corrupted payload
     - Collector rejects and logs safely
   * - Duplicate message
     - No double accounting; ACK may still confirm prior acceptance

**Note.** Measure median and high-percentile RTT, delivery by node and recovery by topology. Averages alone can hide long tail delays and intermittent outages.

13. Security, Deployment Risks and Production Readiness
-------------------------------------------------------

13.1 Threat boundaries
~~~~~~~~~~~~~~~~~~~~~~

- Field equipment can be physically accessible; protect keys and limit debug interfaces in the deployed unit.

- FAN authentication controls participation but does not authorize all application commands automatically.

- Backhaul links and the collector need access control, patching, monitoring and, if needed, end-to-end encryption.

- Use certificate lifecycle processes for device onboarding, renewal, replacement and revocation.

- Enforce bounds on input lengths, message frequency, buffer depth and replay/duplicate handling.

13.2 Production design recommendations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Keep meter data acquisition decoupled from network event callbacks.

#. Use nonvolatile state only when needed and consider flash endurance; choose a reboot-safe sequence policy.

#. Protect credentials with hardware/SDK-supported secure storage and secure firmware update practices.

#. Use server-side authorization linked to authenticated node identity rather than the node_id string alone.

#. Define a firmware/RCP/Border Router version compatibility matrix and safe rollback strategy.

#. Include logs, counters, watchdog, restart policy and fault-recovery acceptance criteria.

**Warning.** Do not put demo keys into production firmware, accept unauthenticated remote switching commands, or expose an unrestricted UDP collector to a public network. Control and billing applications need a documented security review.

13.3 Commissioning handover packet
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Include equipment and site ID, approved RF profile, firmware/SDK revisions, network identifiers (excluding secrets), certificate fingerprints, IPv6/address plans, interface names, collector schema, test results, known limitations, responsible owner and recovery plan.

14. Troubleshooting Cases and Engineering Checklist
---------------------------------------------------

14.1 Case study — Sensor reads correctly but no telemetry
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Local UART/RS-485 CRC and sensor values pass. The node is joined, yet the collector sees no packets. Investigate whether the node has a route to the collector’s IPv6 prefix; confirm the Border Router uplink route and firewall; check UDP port configuration and application serialization. Do not change RF settings unless radio/link evidence indicates a lower-layer fault.

14.2 Case study — Packet succeeds one hop, fails in multi-hop
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Test with a known-good router placement and inspect parent, neighbor quality and RPL updates. Repeated parent switches, MAC retries or a missing downward route can explain one-directional loss. Compare sender/collector sequence records to distinguish radio forwarding failures from application response failures.

14.3 Case study — Telemetry repeats after a reboot
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The device retransmits queued measurements with old sequence numbers after restoring connectivity. The collector should deduplicate according to a clearly documented (node identity, sequence) policy. For production, store durable deduplication state and decide how sequence numbers behave after a device reset or firmware update.

14.4 Final acceptance checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Approved FAN profile, radio operating mode and regulatory parameters verified.

- Node identity, trust chain, security and join event trail validated.

- Border Router host/RCP interface and software versions recorded.

- Meter CRC, scaling, plausibility and packet schema tested.

- Single-hop and multi-hop (where required) packet delivery confirmed.

- IPv6 upstream/downstream routing and firewall behavior tested.

- Collector ACKs, duplicates, timeouts and service restoration validated.

- Performance measurements and recovery evidence archived.

- Security ownership, operations plan and update procedures documented.

15. References and Final Summary
--------------------------------

15.1 Primary documentation
~~~~~~~~~~~~~~~~~~~~~~~~~~

- `Silicon Labs — Linux Border Router Getting Started <https://docs.silabs.com/wisun/latest/wisun-linux-border-router/wsbrd-getting-started>`_

- `Silicon Labs — Linux Border Router Overview <https://docs.silabs.com/wisun/latest/wisun-linux-border-router/>`_

- `Silicon Labs — Wi-SUN Stack API <https://docs.silabs.com/wisun/latest/wisun-stack-api/sl-wisun-api>`_

- `Silicon Labs — Wi-SUN Socket API <https://docs.silabs.com/wisun/latest/wisun-stack-api/sl-wisun-socket-api>`_

- `Silicon Labs — Wi-SUN Connection Details <https://docs.silabs.com/wisun/latest/wisun-connection-details/>`_

- `Silicon Labs — Wi-SUN Network Getting Started <https://docs.silabs.com/wisun/latest/wisun-getting-started-development/03-wisun-network>`_

- `Silicon Labs — Linux Border Router Reference Implementation <https://github.com/SiliconLabs/wisun-br-linux>`_

- `Wi-SUN Alliance — Overview and FAN Concepts <https://wi-sun.org/faqs/>`_

- `Wi-SUN Alliance — Wi-SUN FAN Technical Overview (Aug 2025) <https://wi-sun.org/wp-content/uploads/Wi-SUN-Overview-NAInterop-August-2025-r2.pdf>`_

- `IETF RFC 6550 — RPL <https://www.rfc-editor.org/rfc/rfc6550>`_

- `IETF RFC 6282 — 6LoWPAN Header Compression <https://www.rfc-editor.org/rfc/rfc6282>`_

- `IETF RFC 3849 — IPv6 Documentation Prefix <https://www.rfc-editor.org/rfc/rfc3849>`_

15.2 Summary
~~~~~~~~~~~~

A complete Wi-SUN solution is more than a radio link. It requires validated measurement acquisition, correct regional PHY and MAC configuration, certificate-based network joining, stable IPv6/RPL reachability, a Border Router/backhaul design and a robust collector/application. Real-world success should be demonstrated through reproducible end-to-end tests, monitored error handling and evidence of recovery after failures.

**Note.** Use this as an integration reference alongside the exact SDK, radio-board documentation, meter protocol specification and operator requirements. Commands and source examples must be adjusted to the deployed release and approved topology.

.. END:main_content:0:0
