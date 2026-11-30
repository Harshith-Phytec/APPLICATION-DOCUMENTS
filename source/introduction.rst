.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: Document 09 · Radio and network protocols

This guide covers Wi-SUN Field Area Network (FAN) 1.0. Later profiles and vendor stacks can expose different routing controls and diagnostics.

Purpose and learning outcomes
-----------------------------

This document explains how packets find a path through a Wi-SUN wireless mesh, why a router selects a parent, how route information reaches the Border Router, and how routes recover when radio conditions change. It follows the previous topics on mesh topology, MAC, frequency hopping, IPv6 and 6LoWPAN.

- Identify RPL, DODAG, root, Rank, parent and objective function.

- Explain the DIO, DIS, DAO and DAO-ACK control-message roles.

- Distinguish upward routing from downward source routing in non-storing mode.

- Follow a smart-meter packet across intermediate routers.

- Understand ETX-based link costs, parent changes and routing troubleshooting.

Where routing fits in the stack
-------------------------------

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Layer / function
     - Engineering responsibility
   * - Application / UDP / TCP
     - Generate and consume metering, monitoring or control data.
   * - IPv6 + RPL
     - Address IPv6 packets, build routes and select the next hop.
   * - 6LoWPAN adaptation
     - Adapt IPv6 packets for constrained IEEE 802.15.4 links.
   * - IEEE 802.15.4 MAC / PHY
     - Deliver frames over each radio hop, with channel access and PHY transmission.

RPL operates at the network layer. The PHY and MAC govern modulation, channel access and hopping. Applications choose the transport protocol and message format.

Key terms
---------

.. list-table::
   :header-rows: 1
   :widths: 22 78

   * - Acronym
     - Meaning
   * - RPL
     - IPv6 Routing Protocol for Low-Power and Lossy Networks
   * - DODAG
     - Destination-Oriented Directed Acyclic Graph
   * - BR
     - Border Router and, in this topology, the DODAG root
   * - FFN
     - Full Function Node
   * - ETX
     - Expected Transmission Count
   * - MRHOF
     - Minimum Rank with Hysteresis Objective Function

A “lossy” network is one whose radio links may fail or require retransmissions. Routing must assess both topology and link quality, not simply geometric distance.

2. RPL architecture and DODAG formation
---------------------------------------

RPL is defined by IETF RFC 6550. In the Wi-SUN FAN 1.0 model, router-capable devices arrange themselves into a routing structure rooted at the Border Router. The structure is a DODAG: links are directed toward the root for upward traffic, while additional routing information allows traffic to reach endpoints in the reverse direction.

2.1 A meter and its preferred path
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/rpl-topology.png
   :width: 88%
   :alt: Border router above A and B. C and D select A. E selects B. Meter X selects C.

   Preferred parents at one instant. The highlighted branch carries Meter X’s reading.

**Uplink.** Meter X sends its reading through Router C and Router A to the border router.

**Downlink.** With the illustrated parent relationships registered at the root, the return path runs from the border router through A and C to Meter X.

2.2 Root, rank and parent
~~~~~~~~~~~~~~~~~~~~~~~~~

The root initiates the DODAG. Each router maintains an RPL Rank: a logical ordering value used to enforce progress toward the root and help prevent routing loops. A router chooses one preferred parent (and may retain alternatives), normally from neighbours offering a suitable route closer to the root.

Rank provides an ordering within a DODAG version. The objective function determines how the value increases. Read hop count and received signal strength from their own measurements.

2.3 Important RPL parameters
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 26 74

   * - Term
     - Meaning in operation
   * - RPL Instance ID
     - Identifies a routing instance and its policies.
   * - DODAG ID
     - Identifies a DODAG, commonly associated with the root.
   * - DODAG Version
     - Allows topology-wide reconstruction after a version update.
   * - Objective Function
     - Specifies comparison of candidate routes and parent selection.
   * - Rank
     - Represents progress toward the root, used for loop avoidance.
   * - Preferred parent
     - Current selected upward next hop for the router.

The structure can change even when a device stays associated with the same Wi-SUN PAN. Being “joined” and having a working IPv6 route are related but distinct states.

3. RPL control messages and routing state
-----------------------------------------

RPL control messages travel in ICMPv6 (type 155). A packet trace or stack event log can identify the exchange that last succeeded. Start with the message type, the sender and the direction of travel.

.. list-table::
   :header-rows: 1
   :widths: 39 61

   * - Message
     - Direction and purpose
   * - DIO — DODAG Information Object
     - Advertises RPL instance, DODAG information, Rank and route-related configuration; helps nodes choose parents.
   * - DIS — DODAG Information Solicitation
     - Requests DIO information, typically during discovery or when updated routing information is needed.
   * - DAO — Destination Advertisement Object
     - Advertises downward reachability toward the root; in non-storing mode, the root can assemble the path.
   * - DAO-ACK
     - Acknowledges a DAO when the relevant acknowledgement option is used.

3.1 Route establishment sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. A newly admitted router discovers neighbouring routers and obtains routing advertisements.

#. DIO information identifies possible paths toward the root, including relevant metrics and configuration.

#. The router measures or estimates usable link costs and selects a suitable preferred parent.

#. The router establishes upward routing state and reports downward reachability using DAO exchanges.

#. After suitable routing and IPv6 configuration, application packets can travel through the mesh.

3.2 How trickle controls DIO traffic
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

During stable operation, the Trickle interval grows toward a configured maximum. A router can suppress its own DIO after hearing enough consistent advertisements. When it detects an inconsistency, it can reset to a short interval so neighbours learn about the change sooner (RFC 6206).

TI documents timer behaviour for its FAN 1.0 stack. Check the installed SDK when interpreting a DAO retry timer or comparing DIO timestamps between devices.

3.3 Control plane versus data plane
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The control plane uses DIO, DIS and DAO signalling to build and repair route state. The data plane carries sensor readings and application messages over the routes created by that control state. Good RF reception does not necessarily mean route registration or downstream reachability has succeeded.

4. Parent selection, ETX and route metrics
------------------------------------------

A preferred parent needs a usable path beyond the first radio hop. The received signal strength indicator (RSSI) measures power at the receiver. ETX estimates how many transmission attempts a successful exchange costs. An objective function can combine link measurements with the candidate’s path cost to the root.

4.1 Understanding ETX
~~~~~~~~~~~~~~~~~~~~~

For an illustrative bidirectional link, ETX is approximately 1 / (forward delivery probability × reverse delivery probability). With 90% delivery in each direction, ETX is about 1 / (0.90 × 0.90) = 1.23 attempts. A stack can estimate it from observed unicast attempts and acknowledgements.

.. list-table::
   :header-rows: 1
   :widths: 22 14 20 44

   * - Candidate
     - Link ETX
     - Total path cost
     - Interpretation
   * - Neighbour A
     - 1.10
     - 3.20
     - Potentially efficient path
   * - Neighbour B
     - 1.65
     - 2.90
     - Costlier first hop, lowest total
   * - Neighbour C
     - 1.05
     - 4.30
     - Good radio hop but costly overall route

B has the lowest accumulated cost (2.90) despite its higher first-hop ETX (1.65). Each total in the table already includes the local link to that neighbour. Eligibility, rank constraints and hysteresis still govern whether a router changes parent.

4.2 MRHOF and hysteresis
~~~~~~~~~~~~~~~~~~~~~~~~

MRHOF (RFC 6719) is an RPL objective function designed to select low-cost routes while avoiding excessive oscillation. Hysteresis prevents routers from changing parents for a tiny short-lived advantage. A vendor may also filter measurements or apply additional operational constraints.

4.3 Why parent switching happens
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Packet loss or repeated MAC retransmissions increases the perceived link cost.

- A current parent stops advertising a suitable route, becomes unreachable or changes Rank.

- Another eligible neighbour offers a sufficiently better total path cost.

- Routing inconsistencies or root-driven topology updates trigger reevaluation.

A strong RSSI reading can coexist with interference, asymmetric delivery or an expensive path beyond the neighbour. Compare several observations before attributing a parent change to radio strength.

4.4 Engineering observation
~~~~~~~~~~~~~~~~~~~~~~~~~~~

When diagnosing parent flapping, correlate ETX, Rank, candidate-parent set, retry counts, link-quality observations and timestamps. A single snapshot can hide the cause of an intermittent failure.

5. Upward and downward forwarding
---------------------------------

5.1 Upward data path
~~~~~~~~~~~~~~~~~~~~

In upward routing, an endpoint or FFN sends a packet toward the root using its selected next hop. Intermediate routers forward packets using their current upward routing decisions until the packet reaches the Border Router. This is common for meter readings, alarms and telemetry sent to an external head-end application.

**Example uplink.** Meter X sends to C. Router C forwards to A. Router A forwards to the border router, which routes the packet over its IP backhaul to the external server.

Each radio hop uses a separate MAC transmission. The IPv6 packet continues toward the application destination.

5.2 Downward data path in non-storing RPL
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN 1.0 documentation specifies RPL non-storing mode. Downward route information is advertised toward the root using DAO signalling. The root keeps the information required to construct a route back to an endpoint; intermediate nodes need not maintain complete descendant route tables. Downward packets may use an IPv6 routing header to identify the path.

**Example downlink.** The external server sends a command toward the mesh prefix. The border router looks up Meter X, constructs the source route and sends the command along A, C and finally X.

In non-storing mode, the root holds the information needed for downward source routing. Each forwarding router still needs neighbour and upward-routing state.

5.3 One hop is not the full path
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Per-hop MAC acknowledgements can confirm delivery to a neighbouring radio, but they do not prove the cloud server or application received the packet. For reliable diagnostics, combine link-layer counters, IP-layer reachability and application acknowledgements.

5.4 Packet forwarding checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Check source and destination IPv6 addresses.

- Check the node’s preferred parent and current Rank.

- Verify that the root has downward reachability when sending commands to endpoints.

- Capture timeouts, retries and any route or neighbour updates along the path.

6. Joining, route recovery and scalability
------------------------------------------

6.1 Routing during network join
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN node joining includes network discovery, security authentication, PAN configuration acquisition and routing configuration. RPL parent selection, neighbour information, IPv6 address assignment and DAO registration are important parts of reaching an operational state. The precise join-state labels and timing are vendor dependent.

6.2 What happens when a route fails?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. A router notices failed transmissions, missing responses or deteriorating route-related information.

#. It updates link measurements and may identify alternative eligible parents.

#. The objective function evaluates a replacement path, subject to Rank and loop-avoidance rules.

#. Control messages propagate updated topology and reachability information.

#. Once routes converge, traffic can resume; loss and delay can occur during this process.

Recovery requires a reachable alternative parent. During reconvergence, messages can be delayed or lost. With no usable alternative, delivery resumes only after a suitable path becomes available.

6.3 Scaling and deployment design
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A large mesh must balance radio coverage, forwarding capacity, control overhead, application traffic, root capacity and the physical placement of routers. Nodes with high forwarding load need appropriate power and RF design. Increasing hop count may add latency and retransmission opportunities.

.. list-table::
   :header-rows: 1
   :widths: 28 32 40

   * - Design variable
     - Possible consequence
     - Planning response
   * - Deep multi-hop paths
     - Higher delay and failure exposure
     - Place routers/BRs strategically; test actual routes.
   * - Busy radio area
     - Contention and retries
     - Measure channel utilization and traffic patterns.
   * - Weak parent alternatives
     - Unstable recovery
     - Plan overlapping, usable coverage.
   * - Large root route table
     - BR resource pressure
     - Verify vendor capacity and profile limits.
   * - Frequent join churn
     - Extra control traffic
     - Investigate RF, credential and configuration faults.

6.4 FAN profile caution
~~~~~~~~~~~~~~~~~~~~~~~

FAN 1.1 adds Limited Function Nodes (LFNs), which rely on a parent. The routing examples here use FAN 1.0 router-capable devices. Verify profile and SDK support before reusing a diagnostic or configuration setting.

7. Comparing parent costs in C
------------------------------

This standalone C11 example compares two hypothetical paths. Router A is the current parent. Both candidates have valid measurements in the example. The program estimates link ETX, adds each parent’s existing path cost, and applies a teaching threshold to the difference.

.. literalinclude:: _static/examples/parent_cost_demo.c
   :language: text

7.1 Build and interpret
~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   gcc -std=c11 -Wall -Wextra parent_cost_demo.c -o parent_demo
   ./parent_demo

The program prints the following result.

.. code-block:: text

   A=3.33 B=2.74 switch=yes

The path through B saves about 0.59 expected transmissions, exceeding the example threshold of 0.25. The calculation assumes both parents are eligible. A live routing stack also evaluates rank and protocol state.

The costs and threshold illustrate the calculation. Operational stacks apply their configured objective function and eligibility rules.

7.2 Vendor-Specific inspection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Silicon Labs Wi-SUN APIs expose RPL information structures (such as a DODAG Rank field) in applicable SDK versions. Other SDKs provide different diagnostics. Confirm exact APIs against the installed release, and use read-only status inspection before changing routing parameters.

8. Troubleshooting, validation and references
---------------------------------------------

.. list-table::
   :header-rows: 1
   :widths: 27 33 40

   * - Observed symptom
     - Potential routing issue
     - Useful validation
   * - Joined but no uplink telemetry
     - Missing/unstable parent; bad application route
     - Check Rank, parent, IPv6 and BR reachability.
   * - Uplink works, downlink fails
     - Missing DAO registration or root source route
     - Inspect DAO/ACK state and BR routes.
   * - High delay or loss
     - Poor ETX; several hops; RF contention
     - Compare retries, ETX and hop sequence.
   * - Frequent parent changes
     - Competing costs or unstable neighbours
     - Track Rank, ETX, parent transitions over time.
   * - Routing setup never finishes
     - DIO, address configuration or DAO failure
     - Review join stages, control logs and configuration.

8.1 End-to-End field test
~~~~~~~~~~~~~~~~~~~~~~~~~

#. Record target board, vendor SDK version, FAN profile, region and PHY settings.

#. Start the Border Router; verify its external IPv6 backhaul and logging.

#. Join a router and endpoint; record parent, Rank and network IPv6 addresses.

#. Send timestamped UDP telemetry from endpoint through the BR to a test server.

#. Confirm responses from the server back to the endpoint when supported.

#. In a test mesh with an alternate parent, take one relay offline during a planned test. Record the last reply on the old path, the first reply on the new path and any missing sequence numbers.

#. Restore the network and archive logs with device IDs and timestamps.

Match the timestamps of the parent change, updated root route and first successful reply. This lets the operator separate a radio interruption from a delay in downward registration.

8.2 Technical references
~~~~~~~~~~~~~~~~~~~~~~~~

- `IETF RFC 6550 — RPL <https://www.rfc-editor.org/rfc/rfc6550>`_

- `IETF RFC 6719 — MRHOF <https://www.rfc-editor.org/rfc/rfc6719>`_

- `IETF RFC 6551 — Routing Metrics <https://www.rfc-editor.org/rfc/rfc6551>`_

- `IETF RFC 6206 — Trickle Algorithm <https://www.rfc-editor.org/rfc/rfc6206>`_

- `TI Wi-SUN FAN Stack — Network Layer <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/7.41.00.17/exports/docs/ti_wisunfan/html/wisun-stack/networklayer.html#routing-layer-rpl>`_

- `TI Wi-SUN FAN Stack — Join Process <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/7.41.00.17/exports/docs/ti_wisunfan/html/wisun-stack/join_process.html>`_

- `Silicon Labs — Wi-SUN Router (FFN) <https://docs.silabs.com/wisun/latest/wisun-router-ffn/>`_

- `Silicon Labs — RPL information API <https://docs.silabs.com/wisun/latest/wisun-stack-api/sl-wisun-rpl-info-t>`_

8.3 Summary
~~~~~~~~~~~

RPL creates and maintains a DODAG rooted at the Border Router. DIO advertisements and parent selection form upward routes; DAO information enables downward reachability in the non-storing model. ETX, Rank, objective functions and control-message timing shape route quality and stability. In real Wi-SUN deployments, routing diagnosis must combine RF evidence, RPL state and end-to-end IPv6/application results.

.. END:main_content:0:0
