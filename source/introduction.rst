.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: Document 13 · Wi-SUN FAN advanced engineering series

From application payload to IPv6 packet, 6LoWPAN adaptation, secured MAC frame, RF hop, mesh forwarding and server reception.

**Scope.** Focus: Wi-SUN Field Area Network (FAN). Packet formats and implementation features differ by FAN profile, product, software release and regional configuration. Diagrams are logical simplifications, not byte-exact air captures.

Includes: trace examples  •  protocol tables  •  C code  •  debug checklist

Purpose and System-Level Mental Model
-------------------------------------

An engineer must distinguish four related objects: an application message, an IP packet, a 6LoWPAN-adapted representation and a link-layer frame. A fifth object—the waveform transmitted by the radio—is produced by the PHY. Each layer has its own headers, checks and failure modes. A successful MAC acknowledgement proves local link reception under the configured ACK rules; it does not prove that the final application server accepted the reading.

Reference deployment
--------------------

.. code-block:: text

   Energy meter -> MCU/FG28 node -> Router A -> Router B -> Wi-SUN Border Router
                                      [wireless multi-hop FAN]
   Border Router -> Ethernet / cellular IP backhaul -> Head-end system / server

For the worked example, the field node measures energy and sends a UDP datagram toward an IPv6 endpoint. The FAN node is a router-capable node; other deployments may use limited-function endpoints. Whether the Border Router terminates the UDP socket or simply routes an IPv6 packet depends on the application architecture.

Layer responsibilities in one view
----------------------------------

.. list-table::
   :header-rows: 1

   * - Layer or function
     - What it adds / does
     - Where to debug
   * - Application
     - Encodes meter reading, identifier, units and timestamp
     - Payload and application logs
   * - UDP / transport
     - Source and destination ports, length and checksum
     - Socket return values / captures
   * - IPv6 / RPL
     - Source/destination addresses, hop limit and next-hop route
     - IPv6 addresses, route/RPL status
   * - 6LoWPAN adaptation
     - Compresses IPv6 headers where possible; fragments if required
     - Compression, reassembly and MTU counters
   * - IEEE 802.15.4 MAC
     - Hop-local addressing, information elements, security and ACK rules
     - MAC TX/RX / retry / MIC counters
   * - SUN PHY
     - Preamble, synchronization, radio encoding and CRC detection
     - PHY mode, channel, RSSI, CRC failures

**Note.** A Wi-SUN FAN is an IPv6 mesh. Intermediate nodes act at network/link layers; they do not normally decode the meter application payload to forward it.

2. Transmit Path: From Sensor Reading to UDP
--------------------------------------------

2.1 Application serialization
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A sample record may contain voltage, current, accumulated energy, device identifier and sample time. Define byte order, integer scaling, encoding version and maximum payload length. JSON improves readability but costs more bytes; compact binary can reduce traffic. A robust message includes a message ID or sequence number so the server can detect duplicates and application-level losses.

Example application payload (UTF-8):

.. code-block:: text

   {"meter":"MTR-A","seq":1042,"voltage_v":230.1,"energy_wh":15820}

This is an example; JSON is not mandated by Wi-SUN FAN.

2.2 UDP and IPv6 encapsulation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The application writes to a UDP/IPv6 socket. UDP adds an 8-byte header (ports, length and checksum), then IPv6 contributes a nominal 40-byte base header. On IPv6 the UDP checksum is normally mandatory. The network layer selects a next hop using the current RPL-derived route or forwarding information. Packet source/destination IPv6 addresses remain end-to-end values while the link-layer source and destination change at each radio hop.

.. code-block:: text

   [ APPLICATION BYTES ]
            | UDP (8 bytes)
   [ UDP HEADER | APPLICATION BYTES ]
            | IPv6 (40-byte base header, before extensions)
   [ IPv6 HEADER | UDP HEADER | APPLICATION BYTES ]
            | 6LoWPAN adaptation / compression
   [ LOWPAN ENCODING | COMPRESSED HEADERS | APPLICATION BYTES ]

2.3 Worked size estimate
~~~~~~~~~~~~~~~~~~~~~~~~

Suppose application payload is 120 bytes. Before optional IPv6 extension headers, the uncompressed IPv6 datagram has 40 + 8 + 120 = 168 bytes. 6LoWPAN may compress header fields, but the resulting airtime size depends on address context, address mode, extension headers, security and link framing. Do not assume the 168-byte IPv6 datagram always maps to one radio frame.

**Warning.** Never assume an application payload fits a single IEEE 802.15.4 frame. MAC overhead, information elements, security fields and supported PHY frame length all affect available payload budget.

3. 6LoWPAN Adaptation and Fragment Handling
-------------------------------------------

3.1 Why adaptation is required
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

IPv6 requires a link to support transmission of an IPv6 packet of at least 1280 octets, whereas practical low-power wireless frames can have a much smaller payload capacity. The 6LoWPAN adaptation layer bridges this gap using header compression and, when applicable, fragmentation and reassembly. RFC 6282 defines IPv6 header compression mechanisms; RFC 4944 describes fundamental adaptation and fragmentation concepts. Exact dispatch and fragmentation features used by a FAN stack depend on the profile and implementation.

3.2 Compression processing
~~~~~~~~~~~~~~~~~~~~~~~~~~

- Inspect whether IPv6 source/destination prefixes and addresses can be compressed using the available context and address derivation.

- Encode UDP fields with the supported 6LoWPAN UDP compression mechanism where appropriate.

- Preserve the logical IPv6 datagram even when its representation over the link is shorter.

- At reception, decode dispatch/context information and reconstruct the packet expected by IPv6 processing.

3.3 Fragmentation and reassembly
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

When an adapted datagram cannot fit a single link frame, the stack may split it into multiple link-layer fragments. The receiving reassembly function must collect a compatible set of fragments within its resource and timeout limits. Loss of one fragment can prevent complete datagram reconstruction. Some FAN stacks implement forwarding or adaptation optimizations; avoid claiming that every intermediate router necessarily reassembles every packet.

Illustrative only — NOT the literal over-the-air headers:

.. code-block:: text

   IPv6 datagram (logical)  [=======================================]
   First fragment          [datagram size / tag | segment A]
   Fragment 2              [adaptation tag / offset | segment B]
   Fragment 3              [adaptation tag / offset | segment C]
   Receiver validates/collects fragments -> reconstructs logical datagram

.. list-table::
   :header-rows: 1

   * - Symptom
     - Potential layer-specific cause
   * - Only small messages succeed
     - Payload budget / fragmentation / reassembly resource
   * - Intermittent large UDP loss
     - Any fragment lost, buffer/timeouts or link retries
   * - Headers look shorter in sniffers
     - Expected IPv6/UDP header compression
   * - Payload reaches route but not socket
     - Reassembly failure or transport checksum mismatch

**Note.** Fragment numbering and layout above are conceptual. Consult the specific FAN profile and vendor sniffer decoding for real packet field names and format.

4. MAC Framing, Timing, Acknowledgements and Security
-----------------------------------------------------

4.1 Preparing a secured hop-local frame
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The MAC adds link-layer addressing and control fields required by the chosen IEEE 802.15.4 frame format. Wi-SUN-specific information elements communicate timing and frequency-hopping information. Security processing can protect data using AES-CCM* with key selection, a security counter/nonce and a message integrity check. The exact header, auxiliary security field and information-element layout varies with the frame type and active configuration.

Simplified frame composition (field presence/size is conditional):

.. code-block:: text

   [MAC header / addresses / IEs]
   [Security metadata] [6LoWPAN-adapted payload] [MIC] [FCS]
                          encrypted/authenticated scope depends on mode

4.2 Channel access and hop scheduling
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A sender must coordinate its channel choice and timing with the intended receiver, following the active unicast/broadcast channel-hopping schedule and channel-access rules. Channel availability, backoff, receive windows and retries affect latency and airtime. There is no single fixed frequency for all packets across a frequency-hopping FAN.

4.3 What a MAC ACK does—and does not do
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- For frames sent with ACK requested and supported, the sender may receive a link-layer acknowledgement.

- If an ACK is not received by the relevant deadline, the MAC may retry within configured limits.

- An ACK concerns one neighbour-to-neighbour exchange, not the full multi-hop IPv6 path.

- A frame may have been received while the ACK is lost, so retries can produce duplicate link-level observations.

- The endpoint application should use explicit delivery confirmation if end-to-end acceptance matters.

4.4 Receive security checks
~~~~~~~~~~~~~~~~~~~~~~~~~~~

On reception, the radio/MAC path checks frame validity and applies the configured security processing, including authentication and replay/counter checks. Frames failing PHY integrity, key/nonce validation or security checks can be discarded before a UDP application ever sees them.

**Warning.** Do not disable frame security for convenience on a production FAN. An RF capture showing a frame does not mean the node accepted it after authentication and replay checks.

5. Receiver Path and Packet Demultiplexing
------------------------------------------

5.1 From radio samples back to IPv6
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The PHY looks for a supported preamble/synchronization pattern and decodes the received waveform using its configured mode. Reception yields status such as CRC validity and RSSI. The MAC checks addressing, control data, security and expected information elements, then hands accepted payloads to adaptation. 6LoWPAN decodes any compression, performs required reassembly and presents an IPv6 packet to the network layer. IPv6 decides whether the packet is for the local node or needs forwarding.

.. code-block:: text

   RF signal
     | PHY detects / decodes / checks PHY frame
   MAC frame
     | MAC address, frame type, replay/MIC, optional ACK
   6LoWPAN representation
     | decompress / reassemble when necessary
   IPv6 packet
     +-- local destination -> UDP socket -> application
     +-- remote destination -> IPv6 route lookup -> next-hop TX

5.2 Checks at the receiving device
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1

   * - Processing stage
     - Acceptance condition
     - Typical drop indication
   * - PHY
     - Valid supported signal and frame check
     - CRC failures; wrong PHY/channel
   * - MAC
     - Compatible frame/address/IEs
     - Filtered frame; invalid frame control
   * - MAC security
     - Correct key, MIC and counter
     - MIC failure; key mismatch; replay reject
   * - 6LoWPAN
     - Valid compression/fragments and resources
     - Decode error; reassembly timeout
   * - IPv6 forwarding
     - Destination local or valid route
     - No route; hop-limit exhausted
   * - UDP/application
     - Valid port/checksum and socket binding
     - No listener; invalid payload; parse fail

5.3 Counters to correlate
~~~~~~~~~~~~~~~~~~~~~~~~~

Collect transmitted frames, frames with ACK, retry attempts, CRC failures, MIC failures, reassembly failures, received IPv6 packets, UDP receive counts and application acknowledgements. A count mismatch between layers helps isolate the first stage where loss occurs.

**Note.** Different vendors expose different statistics and drop reasons. Record the exact chip/board, FAN version, SDK build, RF profile and whether statistics were taken from the Border Router or router node.

6. Multi-Hop Forwarding and RPL Route Handling
----------------------------------------------

6.1 Upward packet toward the Border Router
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A source chooses its route using network state established through RPL (Routing Protocol for Low-Power and Lossy Networks). For upward traffic, a node typically sends to an appropriate preferred parent or next hop. Each intermediate router processes the incoming frame and forwards toward the next hop. The link-layer header and frame protection are recreated for each outgoing hop; the end-to-end IPv6 source and destination generally stay unchanged.

.. code-block:: text

   Hop 1: Node S --(MAC src S, dst A)--> Router A
   Hop 2: Router A --(MAC src A, dst B)--> Router B
   Hop 3: Router B --(MAC src B, dst BR)--> Border Router
   Logical IPv6 datagram: src Node S, dst server address
   IPv6 Hop Limit: decreases when packet is forwarded by an IP router

6.2 Downward path and RPL source routing
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In non-storing RPL mode, the routing root maintains downward routing information, and source-routing information may be carried in IPv6 extension headers for a downward route. The exact source-routing mechanisms and headers are profile/stack dependent. The Border Router must possess a usable route to deliver traffic to the destination; upward connectivity alone does not prove that the downward path is installed.

6.3 Route changes, queueing and duplicates
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Neighbour failure can trigger parent/route updates; delivery may pause during convergence.

- At each forwarding node, receive buffering, security processing, routing lookup and transmission scheduling consume time.

- Retransmission happens per hop; across multiple hops, queue delay and loss probability accumulate.

- UDP does not itself guarantee delivery, ordering or duplicate elimination. Applications needing those properties must implement them.

**Warning.** Do not describe “self-healing” as instant or loss-free. Failover is limited by actual alternative paths, neighbour quality, topology, routing updates and buffering.

7. Worked End-to-End Smart Meter Transaction
--------------------------------------------

7.1 Assumptions for the example
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Meter MTR-A produces a measurement encoded as a 120-byte payload. The sender uses UDP and IPv6. Two intermediate router nodes forward traffic to a Border Router, which forwards toward a server reachable through an IP backhaul. All addresses, packet lengths and delay numbers in this example are illustrative, not device guarantees.

.. list-table::
   :header-rows: 1

   * - Stage
     - Processing action
     - What remains / changes
   * - Meter / application
     - Serialize record; seq = 1042
     - Creates 120-byte application payload
   * - UDP
     - Add ports, length, checksum
     - 8-byte UDP header
   * - IPv6
     - Add addresses, hop limit, routing fields as needed
     - 40-byte base IPv6 header
   * - 6LoWPAN
     - Compress suitable header values; fragment if needed
     - Air-link representation varies
   * - Node MTR-A TX
     - Choose next hop; MAC security and scheduled channel
     - Hop-1 source/destination MAC
   * - Router A
     - Verify receive frame; decode/route; build next-hop TX
     - Hop-local MAC/security recreated
   * - Router B
     - Forward toward Border Router
     - Route and hop limit updated
   * - Border Router
     - Decapsulate FAN link; IP forwarding to backhaul
     - External IP link-layer framing
   * - Application server
     - Receive UDP, validate meter ID / seq, store value
     - Optional application ACK

7.2 Indicative timing breakdown
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

End-to-end time can be decomposed into application processing + queueing + per-hop channel scheduling + channel access + transmission/retries + forwarding + backhaul + server processing. For n radio hops: total latency ≈ app + Σ(hop wait + TX + retries + router processing) + backhaul + server. This is a modelling expression, not a deterministic latency guarantee.

7.3 Where duplicates can appear
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A retransmitted MAC frame may be observed more than once; separate UDP retries initiated by the application can also deliver duplicate readings. Use a unique message ID/sequence, and make server-side processing idempotent when duplicate effects would be harmful.

**Note.** The example depicts typical forwarding logic only. Actual buffering, 6LoWPAN handling, source routing, role constraints and route construction depend on the vendor FAN implementation.

8. Engineering Code: IPv6 UDP Application Sender
------------------------------------------------

This Linux C sender is useful for host-side or Border Router/backhaul experiments. It sends an example application datagram to a specified IPv6 address and UDP port. It does not implement raw Wi-SUN PHY/MAC, RPL, EAP-TLS or 6LoWPAN; a configured Wi-SUN stack performs those functions.

.. literalinclude:: _static/examples/udp6_send.c
   :language: text

.. code-block:: text

   gcc -Wall -Wextra udp6_send.c -o udp6_send
   ./udp6_send ::1 5683

Test with a reachable IPv6 address assigned in your own lab. The documentation address 2001:db8::2 is an example-only prefix and is not internet-routable. A successful sendto() only shows the kernel accepted the datagram for transmission; it is not confirmation that the destination received it.

**Warning.** Do not replace stack-layer packet handling with ad hoc raw-radio sends. An 802.15.4 frame injected outside the FAN state machine can violate hopping, key and network rules.

9. Engineering Code: Receiver and Debug Instrumentation
-------------------------------------------------------

A matching Linux UDP receiver helps confirm transport delivery at a host-side endpoint. It should be run on a machine that owns the selected IPv6 address and permits inbound traffic to the UDP port.

.. literalinclude:: _static/examples/udp6_recv.c
   :language: text

.. code-block:: text

   gcc -Wall -Wextra udp6_recv.c -o udp6_recv
   ./udp6_recv 5683

9.1 Linux diagnostic commands
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   ip -6 addr show                  # assigned IPv6 addresses
   ip -6 route show                 # IPv6 forwarding entries
   ping -6 <reachable-node-IPv6>     # ICMPv6 reachability
   sudo tcpdump -ni <ifname> 'ip6 or icmp6'  # inspect IP side

On the mesh radio side, use a supported Wi-SUN/802.15.4 sniffer and stack diagnostics instead of assuming tcpdump can reveal encrypted RF frames. Capture timestamps at source application, node stack, radio hop, Border Router IP interface and server to isolate queueing and losses.

**Note.** Code is for Linux/POSIX network debugging and is not the EFR32FG28 firmware API. Compile vendor-provided examples for the exact SDK and firmware architecture when using the embedded node.

10. Practical Troubleshooting Matrix
------------------------------------

.. list-table::
   :header-rows: 1

   * - Observed symptom
     - Likely stage
     - Recommended checks
   * - Node has not joined
     - Discovery/authentication
     - PAN name, channel plan, certificates, clock, logs
   * - PHY RX CRC errors
     - RF/PHY
     - Region, modulation, noise, RSSI, antenna
   * - Frames RX but no IPv6
     - MAC/security/6LoWPAN
     - Key, MIC, replay, adaptation decoder
   * - Small packets OK; large fail
     - Fragmentation/reassembly
     - Size sweep, queue occupancy, timeout, counters
   * - Upward OK; downlink fails
     - RPL/downward routing
     - DAO state, BR route, source route, firewall
   * - MAC ACK seen; no server data
     - Higher network/backhaul
     - IPv6 route, UDP port, firewall, server process
   * - Increasing delay under load
     - Scheduling/queues
     - TX queue, duty-cycle, retries, radio channel occupancy
   * - Duplicate application readings
     - Retries / application
     - Sequence ID, deduplication, ACK policy

10.1 Recommended validation checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Document FAN version, profile, exact radio part, SDK version, region and operating PHY.

- Capture a successful baseline: join state, RPL parent, IPv6 address, UDP echo, route and link counters.

- Test local single-hop and multi-hop separately.

- Exercise payload sizes around the fragmentation boundary and record outcomes.

- Induce a controlled route change and measure packet loss and recovery time.

- Test link-layer security failures only in an authorised lab, and never expose live network keys in logs.

- Correlate source-side message sequence with server-side received sequence.

10.2 Standards and vendor references
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- `RFC 8376 — Low-Power Wide Area Network (LPWAN) Overview of Wi-SUN FAN <https://www.rfc-editor.org/rfc/rfc8376.html>`_

- `RFC 4944 — Transmission of IPv6 Packets over IEEE 802.15.4 Networks <https://www.rfc-editor.org/rfc/rfc4944.html>`_

- `RFC 6282 — Compression Format for IPv6 Datagrams over IEEE 802.15.4 <https://www.rfc-editor.org/rfc/rfc6282.html>`_

- `RFC 6550 — RPL: IPv6 Routing Protocol for Low-Power and Lossy Networks <https://www.rfc-editor.org/rfc/rfc6550.html>`_

- `TI Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

- `Silicon Labs — Wi-SUN Security Concepts and Design Considerations <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`_

- `Wi-SUN Alliance Overview <https://wi-sun.org/wp-content/uploads/Wi-SUN-Overview-NAInterop-August-2025-r2.pdf>`_

11. Implementation Interpretation and Final Summary
---------------------------------------------------

11.1 Protocol versus implementation boundary
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The standards specify the externally visible protocol roles and behaviors, while an SDK chooses internal threads/tasks, buffers, driver callbacks, event queues and API design. It is therefore inaccurate to label a hypothetical internal task order as a mandatory Wi-SUN state machine. Confirm exact call paths from the selected Silicon Labs or Texas Instruments SDK documentation and source code.

11.2 Useful instrumentation plan for EFR32FG28 development
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Application: log message ID, payload byte length, destination address/port and enqueue status.

- Network: log join state, assigned IPv6 address, parent/route information and successful socket completion.

- MAC: collect TX retries, ACK success, RX frames and relevant security error counts where the SDK exposes them.

- PHY: record operating mode, receive signal quality and CRC/error counts using supported diagnostics.

- Border Router: correlate radio-side IP receive with backhaul-side packet capture and any firewall/NAT rules.

- Server: compare expected IDs to accepted messages; separately count parse errors and business-logic rejections.

11.3 Final end-to-end packet trace
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   Field application      create reading and sequence ID
       |                  UDP + IPv6 packet
   Wi-SUN adaptation       header compression / fragmentation if needed
       |                  MAC security / frame construction
   PHY and antenna        transmit on scheduled channel
       |                  one or more RF hops
   Router(s)              validate RX -> route lookup -> reframe and transmit
       |                  Border Router
   IP backhaul            forward toward external IPv6 destination
       |                  host UDP endpoint
   Server application     parse, validate, store, optionally acknowledge

Key takeaway: “packet received over RF”, “frame acknowledged by a neighbour”, “IPv6 packet routed”, and “application reading stored” are different success milestones. Accurate Wi-SUN diagnostics tracks each of them separately. With that framework, an engineer can identify whether a problem begins in RF, MAC security, adaptation, RPL routing, backhaul or the application.

**Warning.** Do not publish guessed airtime, payload limits, retry counts, hop-count ceilings, cipher details or register settings as Wi-SUN universal constants. Report only values tied to a defined FAN version/profile, regional plan and device/SDK release.

.. END:main_content:0:0
