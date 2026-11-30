.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: WI-SUN  •  DOCUMENT 14

In-depth engineering guide  |  Wi-SUN Field Area Network

Architecture • IPv6/RPL • Linux + RCP • Backhaul · Security • Diagnostics • Practical Code • Validation

**Note.** This is a standards-aware engineering guide. Exact interfaces, configurations and command names depend on the selected Wi-SUN FAN profile, radio firmware and software release.

1. Purpose and Engineering Scope
--------------------------------

A Wi-SUN Field Area Network (FAN) connects field devices over an IPv6-based wireless mesh. The Border Router (BR) forms the operational connection between the FAN and another IP network. It is also a control-plane anchor for key FAN functions, not merely a transparent RF-to-Ethernet converter.

1.1 Learning Outcomes
~~~~~~~~~~~~~~~~~~~~~

- Identify the BR control-plane, data-plane, radio and backhaul responsibilities.

- Explain how a Linux-hosted BR and Radio Co-Processor (RCP) cooperate.

- Trace upstream and downstream IPv6 packets through a BR.

- Distinguish RPL topology information from Linux IP routes and backhaul routing.

- Inspect interfaces, IPv6 forwarding, packet capture, service logs and network state.

1.2 Core Terms
~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Term
     - Meaning
   * - PAN
     - Personal Area Network: the field network identified by a PAN identifier and operational settings.
   * - BR / PAN root
     - Border Router; the network root with a path to external networking.
   * - FFN
     - Full Function Node: a router-capable FAN device.
   * - LFN
     - Limited Function Node: lower-function endpoint defined for applicable FAN 1.1 deployments.
   * - RCP
     - Radio Co-Processor: radio-side firmware/hardware connected to host processor.
   * - Backhaul
     - Network connecting BR host to external services; not defined by FAN itself.
   * - 6LoWPAN
     - Adaptation for IPv6 across constrained IEEE 802.15.4 links.
   * - RPL
     - IPv6 routing protocol for low-power and lossy networks.

1.3 Design Boundary
~~~~~~~~~~~~~~~~~~~

A BR delivers IP connectivity, but does not automatically provide metering protocols, MQTT, a Head-End System (HES), a cloud broker, or a dashboard. These are separate applications or services. The same BR may host an application client, but that is an integration decision.

**Warning.** Never assume that an operational Wi-SUN join implies internet reachability; IPv6 address/prefix, upstream router, firewall and application endpoints must also be verified.

2. System Architecture and Device Relationships
-----------------------------------------------

A practical deployment separates the Wi-SUN PAN, the BR host and an external IP backhaul. In an RCP architecture, the host runs high-level networking functions and an attached EFR32 radio provides time-critical RF functions. Other products may put more of the stack inside the radio SoC.

2.1 Logical Architecture Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   [Meter A]--RF--[FFN Router]--RF--+
                                   |
   [Meter B]-------------RF-------+--[Wi-SUN FAN / RPL]
                                             |
                                  [BR Host / FAN Services]
                                   6LoWPAN, IPv6, RPL, security
                                             |
                                       RCP transport
                                             |
                                 [EFR32 Wi-SUN RCP Radio]
                                             |
                                    Wi-SUN RF interface
                                             |
                            [BR Host Ethernet / LTE / Wi-Fi]
                                             |
                                 [Router / IPv6 Backhaul]
                                             |
                                [HES / Server / Cloud]

**Note.** The diagram is functional, not a wiring schematic. The RCP is the radio interface used by the BR; the host and RCP jointly implement the BR. A vendor’s exact division of protocol layers may differ.

2.2 Subsystem Responsibilities
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Subsystem
     - Typical function
   * - Radio / antenna
     - PHY receive/transmit, supported channel operation, RF metrics.
   * - RCP link
     - Control and packet exchange between radio device and host; version-specific protocol.
   * - BR network software
     - PAN services, 6LoWPAN processing, IPv6/RPL and security services as implemented.
   * - Linux kernel
     - IP routing, interfaces, forwarding, firewall and capture points.
   * - Backhaul
     - Ethernet/LTE/Wi-Fi connection to upstream networks.
   * - External service
     - HES, database, device-management API, cloud protocol endpoint.

2.3 Common Deployment Models
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Linux host plus RCP (for example, Silicon Labs wsbrd and supported EFR32 firmware).

- Embedded SoC Border Router where a radio microcontroller hosts the BR functions.

- Vendor gateway architecture with a host communicating to a network-processor firmware over serial.

3. Border Router Internal Services
----------------------------------

3.1 Control Plane Versus Data Plane
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The control plane maintains the network: discovery/formation information, joining, authentication, routing state and operational schedules. The data plane transports IPv6 application packets. Distinguishing them is essential: radio association and successful authentication do not prove the data plane is usable.

.. list-table::
   :header-rows: 1

   * - Function
     - Control plane / data plane
     - Observation
   * - PAN configuration and announcements
     - Control
     - PAN name, profile, channel plan and timing settings.
   * - 802.1X/EAP-TLS and keys
     - Control
     - Credential validation, trusted CA, key lifetime and refresh.
   * - RPL DODAG and DAO
     - Control
     - Parents, routing updates and destination reachability.
   * - IPv6 packet forwarding
     - Data
     - Packets move between FAN interface and backhaul.
   * - 6LoWPAN processing
     - Data
     - Constrained-link adaptation and header compression.
   * - Application UDP/TCP
     - Application/data
     - Socket traffic above the Wi-SUN networking stack.

3.2 How RPL Relates to the Border Router
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The BR is the RPL DODAG root in a typical FAN architecture. Router nodes compute upward paths to the root, while downward reachability depends on RPL control information (for example, DAO registrations). A BR implementation may maintain source routes to field devices. A host kernel route is not the same thing as a complete RPL path through the mesh.

3.3 Security and Addressing Services
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Some vendor BR designs embed authentication and DHCPv6 services; larger deployments can use external servers. The device identity chain, IPv6 prefix assignment and routing configuration must be consistent with the chosen implementation. Never generalise one vendor’s server topology to all Wi-SUN FAN products.

3.4 FAN Profile Matters
~~~~~~~~~~~~~~~~~~~~~~~

Record the FAN release, device roles, modulation/PHY options, regulatory domain and stack release. Some features, including LFN operation, are associated with FAN 1.1 profiles; they should not be assumed available in FAN 1.0 deployments.

**Warning.** Certificate trust and BR key material are operational security assets. Do not disable validation or place production private keys in sample repositories or logs.

4. Host–RCP Integration: Engineering Detail
-------------------------------------------

In a two-chip architecture, an embedded Linux MPU can run BR networking services while a dedicated Wi-SUN RCP handles radio-specific operations. The RCP transport may use UART or a vendor-defined IPC transport. Linux device names, baud rate, reset handling and boot dependencies depend on board wiring and firmware.

4.1 Integration Layers
~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Layer
     - Inputs and checks
   * - Hardware
     - Correct voltage levels, common ground, UART TX/RX orientation, reset and power sequencing.
   * - Boot firmware
     - RCP image matching the exact device and host stack version.
   * - Serial transport
     - Device node, baud rate, RTS/CTS requirements, ownership and framing.
   * - BR daemon
     - Valid regional PHY, PAN parameters, credentials and interface configuration.
   * - Linux IP
     - TUN/FAN interface state, IPv6 address, routes and forwarding.
   * - Backhaul
     - Upstream interface, provider IPv6 provisioning, route, DNS and firewall.

4.2 Example: Linux Host + EFR32 RCP
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A representative embedded architecture uses an i.MX6ULL-class Linux DCU as the BR host and an EFR32FG28 configured with the appropriate Silicon Labs Wi-SUN RCP firmware. The host would run a compatible BR implementation (such as wsbrd where supported); an arbitrary UART application cannot replace the RCP protocol.

.. code-block:: text

   # Inspect the physical port and system ownership
   ls -l /dev/tty*
   dmesg | grep -Ei 'tty|uart|serial' | tail -30
   ps -ef | grep -E 'wsbrd|cpcd' | grep -v grep
   systemctl --type=service | grep -Ei 'wisun|wsbr|cpc'
   
   # Verify BR/RCP serial configuration against the board manual
   stty -F /dev/ttymxc2 -a    # EXAMPLE path only

**Warning.** Do not reuse /dev/ttymxc2 without checking your actual wiring and service ownership. A port already serving a sensor, modem or another peripheral cannot simultaneously act as the BR RCP transport.

4.3 Version Compatibility Checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- SoC/board revision and exact EFR32 part number

- Wi-SUN stack and RCP firmware release; host daemon version

- RCP transport protocol and serial framing configuration

- Supported FAN release and regional PHY/channel plan

- Credentials and commissioning mechanism

- Startup sequence and systemd service dependencies

5. Wi-SUN to External IPv6 Networking
-------------------------------------

5.1 Interface and Addressing Model
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The BR host can expose a virtual network interface (commonly a TUN device in Linux designs) representing the FAN-side IPv6 boundary. The backhaul side may be end0/eth0, Wi-Fi or a cellular interface. Linux routes and firewall policy determine which packets may pass between the two networks.

.. code-block:: text

   # Non-destructive inspection on a Linux BR host
   ip -br link
   ip -6 address show
   ip -6 route show table main
   sysctl net.ipv6.conf.all.forwarding
   ip -6 neigh show
   
   # Diagnose a specific destination without sending data
   ip -6 route get 2001:db8:20::10

2001:db8::/32 is a documentation-only IPv6 prefix. Substitute real assigned addresses for testing. Never assume tun0 or a particular netdev name without inspecting the host.

5.2 Forwarding and Return Path
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

For external-to-FAN packets, the backhaul router must know a route to the FAN IPv6 prefix via the BR. For FAN-to-external packets, the BR needs an upstream route and forwarding policy. Return traffic must find its way back through the BR; successful one-way traffic is not enough.

5.3 IPv6 Prefixing Considerations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Assign and document PAN-reachable IPv6 prefix information using a supported server/model.

- Avoid duplicate prefixes and overlapping routes across multiple Border Routers.

- Ensure the external router routes the FAN prefix to the correct BR interface/address.

- Check router advertisements and DHCPv6 role according to the vendor design.

- Validate ICMPv6 rather than blocking all ICMPv6, since IPv6 requires it for essential functions.

**Note.** Wi-SUN FAN backhaul is not specified as a universal Ethernet, LTE or cloud protocol. NAT64/DNS64 are optional design components only when IPv6 clients must reach IPv4-only services.

6. Upstream and Downstream Packet Flow
--------------------------------------

6.1 Upstream: Meter to Head-End System
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Meter application produces a payload (e.g., voltage, current or energy reading).

#. Application encodes data into UDP/IPv6 or another supported application protocol.

#. Wi-SUN stack adapts it for IEEE 802.15.4; the radio sends frames on scheduled channels.

#. Intermediate FFNs forward traffic using the network routing state.

#. BR receives, authenticates/decodes at relevant layers and reconstructs an IP packet for the host path.

#. Linux forwards packet to the backhaul; the upstream network delivers it to the server.

6.2 Downstream: Server to Meter
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Server constructs an IPv6 packet to the endpoint address.

#. External router sends traffic towards the BR route for the FAN prefix.

#. BR resolves its FAN-side forwarding method and RPL/source-route state.

#. Packets traverse the required RF hops; each radio hop uses its own MAC delivery mechanisms.

#. Destination endpoint stack processes the IPv6 packet and delivers it to its application.

6.3 Sequence Diagram
~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   Meter      FFN router      Border Router         IP Backhaul       HES
     | UDP/IPv6 |                |                     |             |
     |----RF---->|                |                     |             |
     |          |-----RF-------->|                     |             |
     |          |                |------IPv6---------->|----IPv6----->|
     |          |                |                     |             |
     |          |                |<-----IPv6-----------|<---reply-----|
     |<---RF via forwarding------|                     |             |

6.4 Frame Versus Packet Delivery
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

MAC acknowledgement confirms a local link-layer exchange when required; it is not a guarantee of end-to-end delivery to the server. Application success should be measured by a response or acknowledgement from the intended application, with correct transaction correlation.

**Warning.** Do not debug an HES timeout using RSSI alone. First isolate application, IPv6 forwarding, RPL path, MAC retries and radio reception as separate layers.

7. Backhaul Engineering: Ethernet, Cellular and Firewall
--------------------------------------------------------

7.1 Selecting a Backhaul
~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Medium
     - Benefits
     - Engineering concerns
   * - Ethernet
     - Stable local gateway and diagnostics
     - Switch/VLAN, routing, power and physical cable.
   * - Cellular (LTE)
     - Remote deployment where wired networks are unavailable
     - IPv6 availability by operator/APN, latency, CGNAT or firewall policy.
   * - Wi-Fi
     - Useful for lab and selected field sites
     - Coverage, security, roaming and local access policy.
   * - Private IP WAN
     - Managed utility infrastructure
     - Prefix delegation, route ownership, monitoring and security boundaries.

7.2 Routing Scenarios
~~~~~~~~~~~~~~~~~~~~~

Scenario A: end-to-end native IPv6. The server and FAN have routable IPv6 paths. Scenario B: private IPv6 transport within an enterprise network or VPN. Scenario C: an IPv4-only upstream service, requiring a suitable protocol gateway, dual-stack endpoint, or optional NAT64/DNS64 deployment. None is inherent to Wi-SUN itself.

7.3 Firewall Baseline
~~~~~~~~~~~~~~~~~~~~~

- Allow only the required destination addresses/ports from the FAN prefix.

- Preserve essential ICMPv6 operation, including Packet Too Big handling.

- Restrict management services (SSH, diagnostics and BR APIs) to admin networks.

- Log denied forwarding during commissioning, then tune log volume for production.

- Use TLS/DTLS or equivalent application security where appropriate; MAC security does not automatically protect a cloud connection end-to-end.

7.4 MTU and Path-MTU Discovery
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

IEEE 802.15.4 frames are small relative to IPv6 packets, so adaptation-layer fragmentation may occur depending on compression and traffic. Internet-path MTU also matters. Measure throughput and loss at the IP layer; avoid simply increasing buffers to hide RF congestion.

.. code-block:: text

   # Diagnose IPv6 connectivity without changing system settings
   ping -6 -c 4 <BR_OR_SERVER_IPV6>
   tracepath6 <SERVER_IPV6>       # if installed
   ss -tulpen
   
   # Observe routed IPv6 traffic on a known interface
   sudo tcpdump -ni end0 'ip6' -c 30

**Warning.** Do not enable blanket inbound forwarding or disable firewalls as a permanent “fix”. Apply narrowly scoped temporary lab rules only under approved network change control.

8. Practical Linux Configuration and Diagnostics
------------------------------------------------

Commands in this section are read-only unless explicitly marked otherwise. Use the actual interface names from the board, and verify the route owner before any change. Replace placeholders with lab addresses.

8.1 Inspect Fan-Side and Backhaul Interfaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ip -br link
   ip -6 addr show
   ip -6 route
   sysctl net.ipv6.conf.all.forwarding
   
   # Service state: verify the exact installed service name
   systemctl status wsbrd --no-pager
   journalctl -u wsbrd -n 100 --no-pager
   
   # Packet-path inspection at different points
   sudo tcpdump -ni <FAN_TUN_INTERFACE> 'ip6' -c 20
   sudo tcpdump -ni <BACKHAUL_INTERFACE> 'ip6' -c 20

8.2 Forwarding Enablement — Lab-Only Example
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   # Temporarily enable kernel IPv6 forwarding (requires approval)
   sudo sysctl -w net.ipv6.conf.all.forwarding=1
   
   # Review routes after change
   ip -6 route show
   # Restore former value according to documented system baseline

Some Linux configurations alter router-advertisement acceptance when forwarding is enabled. If an upstream interface relies on RAs, inspect the per-interface accept_ra setting and the vendor network configuration before changing forwarding policy.

8.3 Static Route Example — Illustrative Only
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   # On an upstream router: route a lab FAN prefix via BR backhaul IP
   # DO NOT RUN blindly; docs-only addresses below
   ip -6 route add 2001:db8:1234:20::/64 \
       via 2001:db8:1234:10::2 dev eth0
   
   # Revert after controlled test
   ip -6 route del 2001:db8:1234:20::/64 \
       via 2001:db8:1234:10::2 dev eth0

**Note.** These route commands illustrate external prefix reachability, not RPL routing configuration. The Wi-SUN BR implementation must separately know how to deliver packets inside the FAN.

9. Practical Code: IPv6 Application Connectivity
------------------------------------------------

The following C example runs on a Linux host using standard POSIX sockets. It sends UDP data to an IPv6 destination and prints the local socket binding. It does not implement the Wi-SUN radio or FAN routing: those functions must already be operational beneath the socket.

9.1 Sample: IPv6 UDP Sender in C
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: c

   #include <arpa/inet.h>
   #include <netinet/in.h>
   #include <stdio.h>
   #include <stdlib.h>
   #include <string.h>
   #include <sys/socket.h>
   #include <unistd.h>
   
   int main(int argc, char **argv) {
       if (argc != 3) {
           fprintf(stderr, "Usage: %s <IPv6> <port>\n", argv[0]);
           return 1;
       }
       char *end = NULL;
       long port = strtol(argv[2], &end, 10);
       if (!end || *end || port < 1 || port > 65535) return 2;
       int fd = socket(AF_INET6, SOCK_DGRAM, 0);
       if (fd < 0) { perror("socket"); return 3; }
       struct sockaddr_in6 dst = {0};
       dst.sin6_family = AF_INET6;
       dst.sin6_port = htons((unsigned short)port);
       if (inet_pton(AF_INET6, argv[1], &dst.sin6_addr) != 1) {
           fprintf(stderr, "Invalid IPv6 address\n");
           close(fd); return 4;
       }
       const char *msg = "meter=01,voltage=230.5,current=1.25";
       ssize_t n = sendto(fd, msg, strlen(msg), 0,
                          (struct sockaddr *)&dst, sizeof(dst));
       if (n < 0) perror("sendto");
       else printf("sent %zd bytes\n", n);
       close(fd);
       return n < 0 ? 5 : 0;
   }

:download:`Download ipv6_send.c <_static/examples/ipv6_send.c>`

9.2 Build and Run
~~~~~~~~~~~~~~~~~

.. code-block:: text

   cc -Wall -Wextra -O2 -o ipv6_send ipv6_send.c
   ./ipv6_send 2001:db8::2 5683

**Note.** Documentation addresses cannot be used for live internet tests. Replace 2001:db8::2 with a reachable IPv6 receiver. UDP sendto() success does not prove the receiver got the packet; implement an application reply to verify delivery.

10. Security, Provisioning and Production Operations
----------------------------------------------------

10.1 Authentication Trust Boundary
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The Border Router participates in secure FAN admission according to the selected stack architecture. Device certificates and trust anchors must be provisioned correctly. Transport or application security must also protect the backhaul side whenever required by the system threat model.

10.2 Provisioning Checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Inventory BR host, RCP radio, unique device identity and firmware versions.

- Confirm trusted root/intermediate CAs and device certificate validity.

- Validate system time or certificate-validity strategy for the deployed architecture.

- Protect private keys at rest; limit daemon permissions and access to credentials.

- Apply approved FAN profile and region-specific channel/power settings.

- Define PAN identity, IPv6 prefix ownership and route advertisement policy.

- Document configuration backup, firmware rollback and certificate rotation procedures.

10.3 Systemd Service and Watchdog Practices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Production BR services need robust startup ordering: radio hardware and transport must be available before the BR daemon starts, while network service should recover cleanly after radio or backhaul interruption. Exact units differ by vendor and installation.

.. code-block:: text

   # Inspect service configuration before modifying it
   systemctl cat wsbrd
   systemctl show wsbrd -p Restart -p After -p Requires
   journalctl -u wsbrd --since '1 hour ago' --no-pager
   
   # Example host hardware health checks
   free -h
   df -h
   uptime
   dmesg --level=err,warn | tail -40

10.4 Monitoring Signals
~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Metric
     - Interpretation
   * - BR service uptime / restarts
     - Host-side software stability.
   * - RCP communication errors
     - Serial or firmware/transport compatibility issues.
   * - Joined-node count
     - PAN admission and node availability.
   * - RPL route/parent changes
     - Changing topology or unstable links.
   * - Packet success / retry / CRC
     - RF and MAC performance.
   * - IPv6 route/ping/UDP reply
     - Actual IP and application reachability.
   * - Backhaul RTT / loss
     - External network health independent of mesh.

**Warning.** Do not expose the BR management interface or diagnostic socket directly to a public network. Use authenticated administration, least privilege and a controlled update process.

11. End-to-End Troubleshooting and Validation
---------------------------------------------

11.1 Layered Fault Isolation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Symptom
     - First checks
   * - RCP not detected
     - Power, wiring, correct serial node, firmware, UART settings, reset.
   * - BR service fails
     - Daemon logs, configuration syntax, port ownership and version match.
   * - Nodes not joining
     - PAN and radio profile, certificates, authentication, RF coverage.
   * - Joined but not pingable
     - IPv6 address, FAN TUN state, routes, RPL state, firewall.
   * - FAN works; server unreachable
     - Backhaul connectivity, upstream return route, DNS, ACLs.
   * - High loss / slow response
     - Radio link metrics, route changes, fragmentation, congestion.
   * - Only downstream fails
     - Route to FAN prefix, firewall policy, downlink RPL/source route.

11.2 Validation Procedure
~~~~~~~~~~~~~~~~~~~~~~~~~

#. Record hardware, host kernel, RCP firmware, BR stack version and FAN/region profile.

#. Start the BR service and verify PAN is operational without startup errors.

#. Join a single test node and confirm address acquisition and route state.

#. Ping the node from the BR; inspect IPv6 and FAN-side packet flow.

#. Establish backhaul IPv6 connectivity to a controlled server.

#. Send application UDP request/response and log transaction IDs and latency.

#. Add routers and additional nodes, recording RPL path and recovery behaviour.

#. Test link or backhaul loss, daemon restart and credential failure deliberately in a lab.

11.3 Worked Example: Embedded DCU Metering
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In an illustrative deployment, an energy meter delivers readings to an EFR32-based Wi-SUN node. The node uses Wi-SUN FAN to reach a Border Router built from a Linux DCU and compatible EFR32 RCP. The Linux host forwards IPv6 traffic to an approved HES or protocol gateway over Ethernet or cellular backhaul. Meter-side UART/Modbus/DLMS integration, MQTT publication and HES parsing are application layers outside the core FAN specification.

**Note.** For a PHYTEC-class Linux DCU, check SoM BSP UART pin-mux, ownership, kernel device naming and actual available Ethernet/cellular interfaces. The existence of an UART node or an EFR32 radio does not establish that a specific BR software release supports that combination.

11.4 Engineering Acceptance Criteria
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A successful demonstration includes repeatable secure joining, a documented IPv6 prefix and route, a working bidirectional application exchange, predictable restart behaviour, and measured throughput/latency/loss under the project’s field conditions. Avoid presenting lab success as automotive/utility production qualification.

12. Technical References and Further Reading
--------------------------------------------

This guide is mainly about Wi-SUN FAN and Linux-hosted Border Router architectures. Vendor implementations cited below illustrate practical integration details; they do not define universal APIs across all platforms.

- `Silicon Labs — Wi-SUN Border Router Overview <https://docs.silabs.com/wisun/latest/wisun-border-router-overview/>`_

- `Silicon Labs — Linux Border Router Overview <https://docs.silabs.com/wisun/latest/wisun-linux-border-router/>`_

- `Silicon Labs — wsbrd Getting Started <https://docs.silabs.com/wisun/latest/wisun-linux-border-router/wsbrd-getting-started>`_

- `Silicon Labs — wsbrd Linux Reference Implementation <https://github.com/SiliconLabs/wisun-br-linux>`_

- `Silicon Labs — Example wsbrd.conf <https://github.com/SiliconLabs/wisun-br-linux/blob/main/examples/wsbrd.conf>`_

- `Silicon Labs — External Servers <https://docs.silabs.com/wisun/2.11.2/wisun-linux-border-router/external-servers>`_

- `Texas Instruments — Wi-SUN FAN Stack Software Overview <https://www.ti.com/document-viewer/lit/html/SWRA714>`_

- `TI — Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

- `Wi-SUN Alliance — FAQ <https://wi-sun.org/faqs/>`_

- `IETF RFC 6550 — RPL <https://www.rfc-editor.org/rfc/rfc6550>`_

- `IETF RFC 4944 — Transmission of IPv6 over IEEE 802.15.4 <https://www.rfc-editor.org/rfc/rfc4944>`_

- `IETF RFC 8200 — IPv6 Specification <https://www.rfc-editor.org/rfc/rfc8200>`_

12.1 Implementation Note
~~~~~~~~~~~~~~~~~~~~~~~~

Before using any CLI, RCP firmware or configuration flag from vendor documentation, pin the host release and radio stack version and verify the options against that exact release. Treat sample prefixes and interfaces throughout this document as placeholders.

Document 14 of 17  •  Next topic: Wi-SUN Device Configuration and Network Commissioning.

.. END:main_content:0:0
