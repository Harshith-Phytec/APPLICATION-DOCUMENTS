.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: WI-SUN  |  FIELD AREA NETWORK

In-Depth Technical Engineering Guide · Document 15 of 17

FAN profile selection  •  RF parameters  •  PKI provisioning · Border Router setup  •  Node joining  •  Verification  •  Troubleshooting

**Scope.** Architecture and commissioning principles are standards-oriented. Example CLI commands, C snippets and Linux diagnostics are illustrative or explicitly Silicon Labs-related; confirm API syntax and configuration against your installed Wi-SUN SDK and regional regulatory requirements.

1. Purpose and Commissioning Overview
-------------------------------------

Commissioning transforms a flashed Wi-SUN-capable device into an authenticated, routable and maintainable member of an operational Field Area Network (FAN). The process includes selecting an interoperable FAN profile and PHY, preparing identity credentials, establishing the Border Router, admitting nodes, forming routes, validating application connectivity and recording deployment evidence.

1.1 What a successful commissioning must prove
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- The device uses a supported regional PHY/channel plan and permitted transmit power.

- The node discovers the intended PAN and completes certificate-based authentication.

- Network configuration is acquired; the device becomes operational with usable IPv6 addressing.

- RPL routing and forwarding reach the Border Router and intended application endpoint.

- The link remains stable after controlled reboot, power loss and expected RF disruption.

- Device records, credential lifecycle, firmware version and rollback method are documented.

1.2 Topology and interfaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Component
     - Responsibility
     - Verification evidence
   * - Field Node / FFN
     - Application sensing and forwarding as supported by role
     - Join state, IPv6 address, parent and packet metrics
   * - LFN if supported
     - Low-power endpoint using applicable FAN 1.1 features
     - Supported LFN mode, attachment and energy behavior
   * - Border Router
     - FAN network root, IPv6 route between mesh/backhaul
     - PAN state, prefixes, peers, external routing
   * - Backhaul
     - Ethernet/cellular/other IP connection to operations system
     - Gateway reachability, routing, firewall checks
   * - Application
     - Collection, alarms, telemetry and commands
     - End-to-end acknowledged application test

**Note.** FAN 1.0 and FAN 1.1 feature sets are not identical. Confirm the vendor implementation, supported FAN profile and device role before selecting any commissioning steps.

1.3 Commissioning stages
~~~~~~~~~~~~~~~~~~~~~~~~

Prepare hardware → choose regulatory profile → configure Border Router → provision trust anchors and device identity → configure nodes → scan and authenticate → acquire PAN configuration → establish routes → test IPv6/application → record baseline and handover.

2. Pre-Commissioning Design and Configuration Matrix
----------------------------------------------------

Freeze a site-specific commissioning sheet before deploying firmware. Missing or inconsistent values cause many avoidable joining failures.

.. list-table::
   :header-rows: 1

   * - Parameter
     - Record / validation
   * - Device identity
     - Board, radio part number, hardware revision, serial number, MAC/EUI-64
   * - Software
     - Bootloader, firmware build, Wi-SUN SDK and stack version
   * - FAN profile
     - FAN 1.0 / 1.1 feature and interoperability requirements
   * - Regulatory domain
     - Target country/region and approved local operating rules
   * - PHY operating mode
     - Vendor-supported modulation, rate and channel plan
   * - Channel mask
     - Only permitted, interoperable channel selection
   * - Network identifier
     - Border Router PAN name and expected network parameters
   * - Security
     - CA chain, device certificate, private-key storage, validity
   * - Backhaul
     - IPv6 prefixing/routing, DNS if needed, application endpoint
   * - Acceptance
     - Coverage, joining, loss/recovery, security and application success

2.1 Regulatory and PHY selection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN deployments are not universally configured to a single frequency or bit rate. Supported PHY options depend on regional rules, radio hardware, FAN profile and certified software stack. Record the selected regulatory domain, operating class/channel plan, PHY mode, channel mask and power settings together. Select them using the vendor configurator and official product documentation.

**Warning.** Never copy a frequency, channel mask or TX-power value from another region or demo blindly. Confirm local spectrum rules, antenna gain, approved device configuration and test authorizations before transmitting.

2.2 Configuration mismatch examples
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Different PHY mode or channel plan: the radio cannot reliably discover or decode the intended network.

- Different PAN/network selection: the node may discover a different network or refuse the target PAN.

- Invalid certificate trust: EAP-TLS authentication fails even when RF reception is strong.

- Missing IP forwarding or upstream route: joining succeeds but traffic cannot reach the server.

3. Border Router Provisioning and Bring-Up
------------------------------------------

The Border Router is the controlled entry point between the field mesh and backhaul. Hardware may combine a Linux host, Wi-SUN radio coprocessor (RCP) and Ethernet or cellular modem, or use another vendor-supported architecture.

3.1 Logical data path
~~~~~~~~~~~~~~~~~~~~~

Application server ⇄ external IPv6 backhaul ⇄ Border Router IPv6/RPL functions ⇄ Wi-SUN MAC/PHY ⇄ FFN / LFN endpoint

3.2 Border Router setup sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Inspect radio firmware, interface wiring, UART/SPI speed, hardware reset control and host logs.

#. Choose an approved FAN profile, regulatory domain, channel plan and supported PHY operating mode.

#. Set an identifiable PAN/network name and expected deployment capacity according to vendor facilities.

#. Provision the approved Border Router identity, CA trust anchors and authentication services.

#. Configure FAN IPv6 prefix and upstream IP connectivity according to network architecture.

#. Start the Border Router, check status, and record its discovered interfaces, prefixes and errors.

#. Validate upstream route/firewall rules without accidentally bypassing device authentication.

3.3 Useful Linux checks on a Linux-hosted Border Router
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ip -br link
   ip -6 addr show
   ip -6 route show
   sysctl net.ipv6.conf.all.forwarding
   sudo journalctl -b --no-pager | tail -n 80
   sudo ss -lntup

These are generic Linux diagnostic commands. They do not themselves form a Wi-SUN PAN. Whether sysctl forwarding is the correct control depends on the Border Router package and system architecture.

**Note.** Do not assume the Wi-SUN interface is named wisun0. The interface may be a TUN/TAP device, vendor-created virtual adapter or another implementation-specific interface.

4. Device Roles and Node Provisioning
-------------------------------------

4.1 FFN and LFN deployment choices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Full Function Nodes (FFNs) participate in the FAN as router-capable devices as specified by the selected profile and implementation. Limited Function Nodes (LFNs), supported with FAN 1.1 capability sets, are designed for lower-energy operation and do not have identical routing responsibilities. Check SDK and certification constraints before assigning roles.

4.2 Node setup procedure
~~~~~~~~~~~~~~~~~~~~~~~~

#. Flash a tested application and compatible Wi-SUN stack/bootloader image.

#. Confirm oscillator, antenna, RF front end, memory and board power requirements.

#. Choose the same supported PHY and region as the target network.

#. Provision device identity, certificate and private-key material securely.

#. Configure the intended PAN discovery parameters and application endpoint settings.

#. Enable supported joining event logs, start discovery and record state transitions.

#. After joining, verify addresses, parent/routing information and application traffic.

4.3 Silicon Labs development workflow
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Silicon Labs Wi-SUN Configurator and example projects support selecting device parameters and certificate material. Recent Silicon Labs documentation describes a CLI command such as the following for applicable examples:

.. code-block:: text

   # Silicon Labs Wi-SUN CLI example only:
   wisun join_fan10
   
   # Check the precise CLI syntax with:
   help
   # or the readme.md installed with the example firmware.

The exact supported command set, FAN 1.1 selection, and parameter names change with SDK version and example application. The command above is not universal to all devices and is not intended as a production automation script.

**Warning.** Never deploy shared factory sample private keys or demonstration certificates in a production network. Treat private keys as security-sensitive secrets and protect them against extraction, uncontrolled copying and debug access.

5. Certificate, Trust and Secure Admission
------------------------------------------

Wi-SUN FAN uses certificate-based mutual authentication. A device identity, associated private key and trust in the issuing certificate authority are critical prerequisites. The authentication infrastructure may reside at the Border Router or at an associated authentication service depending on deployment.

5.1 Provisioning chain
~~~~~~~~~~~~~~~~~~~~~~

Manufacturer / authorized CA → device certificate + private key → provisioning system → securely stored node credentials → EAP-TLS trust validation → authenticated admission → secured network operation.

5.2 Certificate checks before joining
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Device certificate identity matches its expected device and private key.

- Certificate chain is trusted by the configured authentication system.

- Validity and required extensions are acceptable for the FAN profile and implementation.

- Device and authentication infrastructure have suitable time and certificate-validation behavior.

- Provisioning, rotation, revocation, loss and replacement procedures are documented.

5.3 OpenSSL inspection commands — host workstation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   # Examine a certificate; does not reveal private key material
   openssl x509 -in device.crt -noout -text
   openssl x509 -in device.crt -noout -dates -issuer -subject
   
   # Verify a certificate against a local CA certificate
   openssl verify -CAfile trusted_ca.pem device.crt
   
   # Inspect certificate public key for provisioning checks
   openssl x509 -in device.crt -pubkey -noout

These commands are appropriate for ordinary PEM-formatted X.509 materials on a host. Embedded key storage may involve secure elements or vendor-specific formats. Certificate verification with a root CA does not by itself prove the complete Wi-SUN admission process will succeed.

**Warning.** Avoid writing private keys into source repositories, serial logs, ticket attachments or unrestricted development folders. Never disable validation to “fix” a certificate failure.

6. Network Discovery, Authentication and Joining
------------------------------------------------

Network joining is a multi-stage control process. A node must discover the intended network, authenticate, acquire PAN configuration and establish usable routing before normal application communication should be assumed.

6.1 Simplified sequence diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   NODE                     BORDER ROUTER / PAN
     | ----- PAS / discovery request ----> |
     | <---- PAN Advertisement (PA) ------ |
     | ---- security authentication -----> | -> auth service
     | <----- authentication outcome ------ |
     | --- PAN configuration solicitation ->|
     | <--- PAN configuration information --|
     | <--- RPL control / route setup ----->|
     | ==== operational IPv6 data =========>|

The order and exact message exchanges are simplified. Wi-SUN FAN uses specific PAN discovery/configuration messages and EAP-TLS admission mechanisms; the complete exchange depends on stack version and local configuration.

6.2 Common node joining phases
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Stage
     - Expected evidence
     - Failure area
   * - Discovery
     - PAN candidates / beacons or PA information
     - PHY mismatch, coverage, channel mask
   * - Authentication
     - EAP-TLS success and trusted identity
     - Certificates, keys, CA, time/policy
   * - PAN configuration
     - Network parameters acquired
     - Timing, control traffic, channel plan
   * - Routing configuration
     - Parent / RPL route and IPv6 readiness
     - RPL metrics, parent quality, prefix
   * - Operational
     - Stable IPv6/application packets
     - Backhaul, firewall, service endpoint

**Note.** A device logging “operational” is not sufficient evidence that an external application is reachable. Verify the entire path including Border Router forwarding and the application service.

7. C Code Example — Join-State Monitoring
-----------------------------------------

The following SDK-independent C logic demonstrates how firmware can record the progression through discovery, authentication and routing. It is an educational diagnostic pattern; the event function must be connected to actual vendor stack callbacks.

.. code-block:: c

   #include <stdint.h>
   #include <stdio.h>
   
   typedef enum {
       JOIN_DISCONNECTED,
       JOIN_DISCOVERY,
       JOIN_AUTHENTICATE,
       JOIN_PAN_CONFIG,
       JOIN_ROUTING,
       JOIN_OPERATIONAL,
       JOIN_FAILED
   } join_state_t;
   
   static join_state_t last_state = JOIN_DISCONNECTED;
   
   static const char *name(join_state_t s)
   {
       switch (s) {
       case JOIN_DISCOVERY:     return "Discovery";
       case JOIN_AUTHENTICATE:  return "Authenticate";
       case JOIN_PAN_CONFIG:    return "PAN configuration";
       case JOIN_ROUTING:       return "Routing";
       case JOIN_OPERATIONAL:   return "Operational";
       case JOIN_FAILED:        return "Failed";
       default:                 return "Disconnected";
       }
   }
   
   void app_join_state_changed(join_state_t state,
                               uint32_t uptime_ms)
   {
       if (state != last_state) {
           printf("[%lu ms] join: %s -> %s\n",
                  (unsigned long)uptime_ms,
                  name(last_state), name(state));
           last_state = state;
       }
   }

:download:`Download join_state.c <_static/examples/join_state.c>`

7.1 How to integrate safely
~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Map the SDK join event IDs and actual states; names and numeric codes differ by release.

- Time-stamp events using a monotonic uptime clock rather than system wall clock.

- Record sanitized error codes and network identifiers; never log private keys.

- Measure elapsed time between stages to isolate slow discovery, TLS or routing.

**Note.** The function above compiles as ordinary C but does not itself connect to a Wi-SUN network. It is a state-logging helper designed to be called from vendor-specific events.

8. C and Python Examples — Configuration Validation
---------------------------------------------------

Preflight checks are useful in factory and lab commissioning: reject missing fields before deploying an image, then compare the device report to the approved configuration matrix.

8.1 C validation pattern
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: c

   #include <stdbool.h>
   #include <stdint.h>
   
   typedef struct {
       const char *network_name;
       uint16_t channel_count;
       bool has_trust_anchor;
       bool has_device_certificate;
       bool has_private_key_reference;
   } commission_settings_t;
   
   /* This validates completeness only, not legal RF settings. */
   bool commission_preflight(const commission_settings_t *s)
   {
       return s && s->network_name && s->network_name[0] &&
              s->channel_count > 0 && s->has_trust_anchor &&
              s->has_device_certificate &&
              s->has_private_key_reference;
   }

:download:`Download preflight.c <_static/examples/preflight.c>`

8.2 Python acceptance log parser
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: python

   # Run: python3 join_check.py captured_join.log
   import sys
   from pathlib import Path
   
   content = Path(sys.argv[1]).read_text(errors="replace").lower()
   tests = {
       "authentication": "authenticate" in content,
       "routing": "routing" in content,
       "operational": "operational" in content,
   }
   for key, found in tests.items():
       print(f"{key:16s}: {'seen' if found else 'not seen'}")
   if not tests["operational"]:
       raise SystemExit("Not verified operational")

:download:`Download join_check.py <_static/examples/join_check.py>`

This simple parser checks word presence, not success or sequence; production acceptance should parse structured event records with explicit success codes and test packet delivery. Avoid treating log-string presence as a security check.

**Warning.** Do not build production commission tooling that blindly accepts any visible “Operational” text as proof of valid identity, trustworthy routes or secure end-to-end delivery.

9. End-to-End Functional Commissioning
--------------------------------------

Once the node is operational, confirm reachability in both directions. A normal smart-metering path is meter/application → Wi-SUN node → one or more mesh routers → Border Router → IP backhaul → head-end system. Uplink success and downlink success are separate acceptance tests.

9.1 IPv6 diagnostics on the Linux side
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ip -6 addr show
   ip -6 route show
   ping -6 -c 4 <REACHABLE_NODE_IPV6>
   traceroute -6 <DESTINATION_IPV6>  # if installed
   sudo tcpdump -ni <BACKHAUL_INTERFACE> ip6

Substitute actual reachable addresses and interfaces. ICMPv6 echo replies may be filtered; therefore an unsuccessful ping does not automatically prove that the Wi-SUN mesh itself is down. Use application probes and route inspection in parallel.

9.2 Acceptance criteria template
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Check
     - Evidence and pass condition
   * - Join
     - Join state reaches operational; event sequence recorded
   * - Identity
     - Approved certificate chain and device record match
   * - RF
     - Supported PHY/regulatory settings confirmed
   * - Routing
     - Parent/route and intended IPv6 prefix are present
   * - Uplink
     - Test telemetry arrives at the expected collector
   * - Downlink
     - Authorized application request/response succeeds
   * - Persistence
     - Reboot/rejoin works without credential exposure
   * - Recovery
     - Controlled outage test restores connectivity
   * - Handover
     - Versions, config hashes, logs, owner and rollback recorded

9.3 Worked smart-energy-meter example
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

An EFR32FG28-based field node obtains measurements from a meter over a local interface. After commissioning, its Wi-SUN application forwards the reading across the FAN mesh to a Border Router. The Border Router provides IPv6 reachability to a Linux-based DCU or backhaul-connected HES. The specific UART meter protocol, telemetry payload and cloud transport are application design decisions—not Wi-SUN FAN protocol requirements.

10. Deployment Troubleshooting and Recovery
-------------------------------------------

.. list-table::
   :header-rows: 1

   * - Observed failure
     - Likely areas to inspect
   * - No PAN discovered
     - Antenna, RF hardware, approved PHY, channel mask, coverage
   * - PAN discovered, join stops at authentication
     - Device certificate, CA trust, private key, policy and authentication-server reachability
   * - PAN config never completes
     - Control traffic, PAN mismatch, timing, RF quality
   * - Join succeeds but no parent route
     - RPL/parent selection, network metrics, route dissemination
   * - IPv6 address but no external server
     - Backhaul routing, firewall, prefixes, application service
   * - Frequent rejoin
     - Power, RF margin, weak/unstable parent, persistent-state faults
   * - After reboot node refuses traffic
     - Credential persistence, key/frame-counter handling, config integrity

10.1 Controlled recovery workflow
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Capture timestamps, stack version, network and RF settings, and failure-stage logs.

#. Check the lowest failing layer first (power/RF → discovery → authentication → configuration → RPL → IPv6 → application).

#. Compare known-good and failing node configurations without exporting private keys.

#. Change only one variable at a time, using a documented and reversible procedure.

#. Repeat acceptance tests; preserve before/after logs, failure reason and corrected configuration.

**Warning.** Avoid bulk credential resets or unvalidated firmware downgrades during live utility operation. Such changes can disconnect devices or break security continuity.

10.2 Operational handover checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Version-controlled approved configuration and signed firmware manifest.

- Asset inventory: installation location, board/radio revision, EUI-64 and certificate identifier.

- Credential renewal, revocation, replacement and hardware-loss procedure.

- Monitoring: join failures, parent changes, packet delivery, event and radio errors.

- Maintenance owner, recovery plan, backup and rollback procedure.

11. Engineering Notes, Boundaries and References
------------------------------------------------

11.1 Standard vs vendor-specific behavior
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN defines interoperable networking behavior across compatible products and profiles. But manufacturing provisioning interfaces, application APIs, RCP command channels, event log formats, counters and device tools are vendor-specific. For a real deployment, record the precise version of the Wi-SUN FAN stack, vendor SDK, silicon, board and country-specific RF configuration.

11.2 Useful engineering cautions
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

**Note.** A network name is not a security credential. Access depends on the certificate-based authentication and associated key-management processes.

**Note.** A Wi-SUN network can be healthy while the application is offline. Treat IPv6 routing, backhaul and service availability as independent test layers.

**Warning.** Configuration examples are not regulatory approvals or production security policy. Do not operate outside applicable radio limits, expose cryptographic secrets or weaken certificate validation.

11.3 References and further reading
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- `Wi-SUN Alliance — FAN 1.1 <https://wi-sun.org/wi-sun-fan-1-1/>`_

- `Wi-SUN Alliance — FAQ and Regulatory Concepts <https://wi-sun.org/faqs/>`_

- `Silicon Labs — Wi-SUN Getting Started: Network <https://docs.silabs.com/wisun/latest/wisun-getting-started-development/03-wisun-network>`_

- `Silicon Labs — Connection and Join-State API concepts <https://docs.silabs.com/wisun/latest/wisun-connection-details/>`_

- `Silicon Labs — Security Concepts and Design Considerations <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`_

- `Silicon Labs — Wi-SUN Configurator (SDK-version specific) <https://docs.silabs.com/wisun/1.8.0/wisun-configurator/>`_

- `Silicon Labs — Wi-SUN SDK Release Notes (2.11.2, 2026-11-04) <https://docs.silabs.com/wisun/2.11.2/sisdk-wisun-release-notes/>`_

- `Wi-SUN Alliance — Cyber Security Certificates <https://wi-sun.org/cyber-security-certificates/>`_

11.4 Summary
~~~~~~~~~~~~

Reliable commissioning is a repeatable process, not a single join command. The essential chain is compatible RF profile, approved configuration, protected device identity, secure admission, correct PAN configuration, stable RPL/IP routing, complete application validation and recorded operational handover.

.. END:main_content:0:0
