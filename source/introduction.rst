.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: Document 10 · Stack and internal operation

A practical guide for embedded and networking engineers. Follow an application measurement through UDP, IPv6, 6LoWPAN, MAC scheduling and radio transmission. Use the packet walkthrough, C example and diagnostic tables to trace delivery.

Why a protocol stack is needed
------------------------------

A Wi-SUN Field Area Network (FAN) connects IPv6-based field devices over an IEEE 802.15.4-derived wireless mesh. The protocol stack breaks a difficult end-to-end task into smaller functions: the application creates data; transport identifies endpoints; IPv6 addresses and routes packets; 6LoWPAN adapts IPv6 to constrained links; MAC controls link exchanges; and PHY converts digital information into radio signals. Security and network management operate across several functions.

Layer-by-layer architecture
---------------------------

.. list-table::
   :header-rows: 1
   :widths: 24 41 35

   * - Function / layer
     - Purpose
     - Typical data or state
   * - Application
     - Collect sensor readings, issue commands, manage a device
     - Measurement, command, status
   * - Transport
     - UDP ports; datagram delivery to application sockets
     - UDP header and payload
   * - IPv6 / ICMPv6 / RPL
     - Addressing, diagnostics and multi-hop routing
     - IPv6 packet, RPL control traffic
   * - 6LoWPAN adaptation
     - Compress IPv6-related headers and support link adaptation
     - Compressed packet, adaptation metadata
   * - 802.15.4 MAC + FAN
     - Frame exchange, neighbours, hopping schedules and link security
     - MAC data/control frames, IEs
   * - SUN PHY / radio
     - Modulation, reception, channel and radio timing
     - PHY packet / RF symbols
   * - Cross-layer security
     - Authenticate admission and protect eligible link traffic
     - Certificates, keys, frame counters

The table groups functions by responsibility. An SDK may combine several functions in one task or place some on a host processor.

How the layers connect
----------------------

Application → UDP → IPv6/RPL route selection → 6LoWPAN adaptation → MAC framing and channel scheduling → PHY modulation → antenna. Reception proceeds in the reverse direction. Intermediate routers usually forward at the IP layer while rebuilding the outgoing link-layer frame for the next hop.

Two different views are useful: the data plane moves application payloads; the control plane manages discovery, joining, neighbour state, authentication, routing and link schedules. Control traffic can be exchanged even when no application measurements are being sent.

2. Application, transport and network processing
------------------------------------------------

2.1 Application and UDP
~~~~~~~~~~~~~~~~~~~~~~~

A meter-reading application creates a measurement, often encoding it as binary or textual payload. It passes the bytes to a UDP socket with a destination IPv6 address and port. UDP provides datagram multiplexing and a checksum; it does not provide guaranteed delivery, retransmissions or ordering. If reliability is required, the application must define acknowledgements and retry behaviour or use another supported transport/application design.

2.2 IPv6 addressing, forwarding and ICMPv6
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

IPv6 provides source/destination addresses, a hop limit and next-header semantics. Routers decrement the hop limit as packets traverse network-layer hops. ICMPv6 supports error reporting and control functions. Wi-SUN FAN uses IPv6 across the mesh and can connect through a Border Router to an external IPv6 network. Address assignment and external connectivity depend on the selected deployment design and stack implementation.

2.3 RPL routing
~~~~~~~~~~~~~~~

Routing Protocol for Low-Power and Lossy Networks (RPL) builds a topology oriented around a root, typically associated with the Border Router. Nodes learn routing information and select suitable parents based on the objective function and metrics supported by the implementation. The root can support upward and downward traffic. RPL control messages include DIO, DIS and DAO; DAO-ACK support and exact behaviour depend on the profile and implementation.

For a node sending upstream data, the network layer selects its next-hop router using current routing state. After each hop, the next router repeats the forwarding decision. Downward delivery may use source-routing information in non-storing deployments, where the Border Router maintains reachability state.

2.4 6LoWPAN adaptation
~~~~~~~~~~~~~~~~~~~~~~

IPv6 headers are large relative to the small link-layer frames of IEEE 802.15.4. 6LoWPAN makes IPv6 practical by compressing headers where possible and adapting the packet to lower-layer constraints. Exact compression varies with packet contents, address context and header fields. Fragmentation should never be assumed free: it adds airtime and delivery risk, so application payload size matters.

Do not confuse 6LoWPAN header compression with application compression or encryption. A smaller header does not mean the application payload is compressed or confidential.

3. MAC, frequency hopping and the physical layer
------------------------------------------------

3.1 MAC operation
~~~~~~~~~~~~~~~~~

The Medium Access Control (MAC) layer provides neighbour-to-neighbour frame exchanges, MAC addressing, frame integrity checks, acknowledgements where applicable, retry behaviour and security processing. Wi-SUN FAN includes MAC information elements that carry network and hopping-related parameters. Links operate between immediate neighbours; a full IPv6 path may comprise several MAC links.

3.2 Unicast and broadcast scheduling
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In asynchronous Wi-SUN FAN operation, neighbouring nodes share schedule information so transmitters can target an intended receiver’s channel at the appropriate time. Unicast and broadcast traffic have distinct scheduling contexts. Channel plans, dwell times and excluded channels must be compatible. Frequency hopping can help distribute transmissions across channels, but the stack must still manage collisions, timing and regulatory restrictions.

3.3 PHY operation
~~~~~~~~~~~~~~~~~

The Physical Layer (PHY) performs framing-related radio functions, modulation/demodulation, channel tuning and transmit/receive processing. The selected Wi-SUN FAN profile and radio support determine permitted PHY operating modes and modulation options; never assume all devices support FSK, OFDM or every regional data rate. PHY diagnostics can expose received signal strength, packet reception and radio errors depending on the SDK.

3.4 Packet encapsulation
~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/encapsulation.png
   :width: 96%
   :alt: Six stages from a temperature payload through UDP, IPv6, adaptation, MAC and PHY.

   Encapsulation of a temperature reading. IEs are information elements. FCS is the frame check sequence. The radio transmits the resulting PHY symbols.

This diagram deliberately omits optional fields, security auxiliary headers, PHY details and implementation-dependent ordering. At each forwarding hop, the outgoing MAC header and security state may change while the IP source and destination normally remain the same.

A MAC acknowledgement confirms one local exchange. Check the receiver log or an application acknowledgement to establish end-to-end delivery.

4. Security and network joining
-------------------------------

4.1 Identity and authentication
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A Wi-SUN FAN network uses authenticated admission. In standard FAN designs, EAP-TLS supports certificate-based device authentication within an 802.1X/EAP-oriented framework. An unauthenticated device cannot be treated as a fully operational network participant simply because it receives discovery advertisements. Exact onboarding messages, credential storage and API order are implementation-dependent.

4.2 Protection of wireless frames
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Link-layer security relies on IEEE 802.15.4 security features including AES-CCM\* processing. Keys and frame counters are important to integrity, confidentiality where configured, and replay protection. Security control traffic, key management and encryption must be understood separately from higher-layer application security such as end-to-end TLS or DTLS.

4.3 From boot to operational state
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Boot with the device credentials and radio profile.
#. Scan for a compatible Wi-SUN personal area network (PAN).
#. Discover neighbouring devices and network parameters.
#. Authenticate and establish the required keys.
#. Acquire network configuration and an IPv6 address.
#. Select a parent and establish IPv6 reachability through RPL.
#. Open the application socket and exchange data.

A real stack may interleave operations, use more intermediate states or recover from failures automatically. A node may show radio activity while joining is still incomplete. For troubleshooting, inspect state transitions rather than relying only on received RF packets.

4.4 Security failure examples
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 28 31 41

   * - Symptom
     - Potential cause
     - Engineering check
   * - Discovery works; authentication fails
     - Untrusted certificate, identity mismatch, invalid trust anchor
     - Check device certificate, validation policy and time-related requirements
   * - Joined previously; cannot rejoin
     - Stale keys or persistent security state
     - Review vendor documented recovery and counter handling
   * - Frames received; data rejected
     - Security/MIC or counter issue
     - Check MAC security logs and key agreement

Never publish live private keys or device certificates in a technical report. Do not reset replay counters, reuse keys, or disable certificate checks as a routine troubleshooting shortcut.

5. End-to-end packet flow
-------------------------

5.1 A meter reading across two wireless hops
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Consider a meter application on Node A, one routing node R, and a Border Router BR. The destination application is reachable through an external IP backhaul. The following logical steps show how a single UDP datagram moves through the layers; the exact number of radio frames depends on payload size and adaptation behaviour.

#. Application on Node A samples the meter, prepares the payload and selects the server IPv6 address and UDP port.

#. UDP and IPv6 functions construct a datagram. RPL-derived routing state determines the next-hop neighbour R.

#. 6LoWPAN prepares a compact link representation. MAC adds per-link addressing, relevant information elements and security processing.

#. PHY transmits on a channel selected according to the current schedule; R receives and checks the frame.

#. R removes incoming link encapsulation, performs IP forwarding, prepares a new outgoing link frame and transmits to BR.

#. BR receives the mesh traffic and forwards routable IPv6 packets toward the external network; the server application receives the UDP payload.

5.2 The forwarding path
~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/forwarding.png
   :width: 96%
   :alt: Node A sends a reading to Router R, then to the border router and across the IPv6 backhaul to a UDP server.

   The meter reading crosses two wireless links before the border router forwards it onto the backhaul.

5.3 What changes at each hop?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 33 67

   * - Field or state
     - Typical behaviour
   * - IPv6 source/destination
     - Remain the original endpoints during ordinary routing
   * - IPv6 hop limit
     - Decremented by IP routers
   * - MAC source/destination
     - Rebuilt for the next radio neighbour
   * - MAC security/frame counter
     - Processed per outgoing secured link exchange
   * - RF channel and timing
     - Depend on receiver schedules and channel plan

The Border Router may also host services locally. The diagram assumes a separate external server for teaching purposes; it is not a mandatory hardware architecture.

6. An IPv6 UDP application in C
-------------------------------

The following complete Linux/POSIX example sends a small UDP measurement to a specified IPv6 address. Run it on a Linux host or a suitable Border Router host platform with an IPv6 route. On EFR32FG28 firmware, use the vendor Wi-SUN socket APIs instead of assuming POSIX calls are available. The Wi-SUN stack—not this code—performs routing, 6LoWPAN, MAC scheduling and RF transmission.

.. literalinclude:: _static/examples/udp6_meter.c
   :language: text

6.1 Build and run the sender
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   gcc -std=c11 -Wall -Wextra -O2 udp6_meter.c -o udp6_meter
   ./udp6_meter ::1

For a local check, bind an IPv6 UDP receiver to loopback port 5683 first. For a mesh test, substitute the assigned IPv6 address of the listening host. A successful submission prints “sent 17 application bytes”. The receiver should log “meter_power_w=125”.

The sample shows datagram submission, not end-to-end confirmation. Check the receiving application and network counters. Port 5683 is often associated with CoAP, but this plain-text payload is not a CoAP message.

6.2 Capture points and counters
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

On Linux, inspect the interface addresses and routing table. Replace IFACE with the relevant interface when capturing IPv6 traffic with suitable permissions.

.. code-block:: text

   ip -6 addr
   ip -6 route
   tcpdump -ni IFACE ip6

A backhaul capture shows IPv6 traffic. To observe per-hop MAC exchanges and channel timing, use a compatible radio capture device that follows the active channel schedule.

7. Validation, troubleshooting and references
---------------------------------------------

7.1 Layer-by-layer troubleshooting
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 25 33 42

   * - Layer / function
     - Typical symptom
     - First check
   * - PHY
     - No RF reception
     - Hardware, region, PHY mode, antenna, channel
   * - MAC / schedules
     - Intermittent neighbour link
     - Hopping config, retries, timing, RSSI and noise
   * - Authentication
     - Discovered PAN but not joined
     - Certificate chain, identity, key-related logs
   * - IPv6 / RPL
     - Joined but no remote IPv6 reachability
     - Address, parent, route and Border Router state
   * - UDP / application
     - IP reachable but no meter data
     - Destination port, socket, server and app parsing
   * - Backhaul
     - Mesh reachable but external server fails
     - IPv6 forwarding, firewall and upstream route

7.2 Engineering test sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. Record board, radio variant, installed SDK, Wi-SUN FAN profile and regional PHY configuration.

#. Confirm the Border Router advertises an intended network and the node completes authentication.

#. Inspect node IPv6 address, parent selection and routing reachability before starting application traffic.

#. Send a short UDP payload, verify reception and log packet counts on both endpoints.

#. Repeat with an intermediate router and capture signs of forwarding, retransmission or route changes.

#. Introduce a controlled link interruption and record how the network reconverges, including lost datagrams.

Engineering examples are conceptual unless marked as executable. API names, event callbacks, RPL information exposure and performance statistics vary by vendor SDK and release.

Do not assume that a successful join implies reliable application throughput. Validate packet size, duty cycle, backhaul routing, authentication recovery and multi-hop behaviour under realistic traffic.

7.3 Technical references
~~~~~~~~~~~~~~~~~~~~~~~~

- `Texas Instruments, Wi-SUN FAN Stack Software Overview (SWRA714B) <https://www.ti.com/document-viewer/lit/html/SWRA714B>`_

- `Texas Instruments, Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

- `Silicon Labs, Wi-SUN Stack API <https://docs.silabs.com/wisun/latest/wisun-stack-api/>`_

- `Silicon Labs, Wi-SUN Security Concepts <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`_

- `IETF RFC 8376, LPWAN Overview (Wi-SUN section) <https://www.rfc-editor.org/rfc/rfc8376.html#section-2.4>`_

- `RFC 6282 — 6LoWPAN header compression <https://www.rfc-editor.org/rfc/rfc6282.html>`_
- `RFC 6550 — RPL routing <https://www.rfc-editor.org/rfc/rfc6550.html>`_
- `RFC 4944 — IPv6 over IEEE 802.15.4 <https://www.rfc-editor.org/rfc/rfc4944.html>`_

.. END:main_content:0:0
