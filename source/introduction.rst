.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: Document 11 of 17 · Wi-SUN FAN technical guide

Purpose and learning outcomes
-----------------------------

A Wi-SUN Field Area Network (FAN) node must discover a compatible network, establish trust, acquire operating parameters, and configure IPv6 routing before normal application traffic can flow. This chapter follows the join process from the first received advertisement to the operational state.

- Interpret the five logical Wi-SUN FAN joining states and their success criteria.

- Distinguish PAN Advertisement (PA), PAN Advertisement Solicit (PAS), PAN Configuration (PC), and PAN Configuration Solicit (PCS).

- Explain EAP-TLS authentication, key distribution and the difference between security admission and routing.

- Trace RPL and IPv6 setup and identify typical failure points in engineering logs.

The five-state model
--------------------

.. list-table::
   :header-rows: 1
   :widths: 22 40 38

   * - State
     - Node activity
     - Completion condition
   * - Select PAN
     - Scan compatible PHY, discover PAN, select candidate
     - Suitable PAN and authentication target selected
   * - Authenticate
     - EAPOL / EAP-TLS mutual authentication
     - Required keys established
   * - Acquire PAN Config
     - Receive/decrypt network operating configuration
     - Valid current PAN configuration available
   * - Configure Routing
     - Select parent; set up IPv6 and RPL state
     - Network route and addressing prepared
   * - Operational
     - Exchange secured application traffic
     - Joined and reachable within network design

This is the commonly documented FAN joining model. A vendor SDK may expose more detailed sub-states or accelerate reconnection using retained security state. FAN 1.0 and FAN 1.1 features must not be assumed identical.

Architecture in one line
------------------------

A joining node exchanges radio frames with an already-joined router or directly with the border router. Joined routers can relay admission traffic toward the authentication infrastructure. Once a route is available, the border router connects the mesh to the application infrastructure.

The BR acts as the routing root and usually coordinates network access; a joining node may communicate through an existing router rather than directly over RF with the BR.

.. raw:: latex

   \clearpage

2. Network preparation and border router formation
--------------------------------------------------

2.1 What exists before a new node can join
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The Border Router is provisioned with supported FAN profile and regional PHY parameters, network identity, hopping configuration, security infrastructure, and an IP backhaul. It advertises network information through its Wi-SUN routing domain. An implementation might host the authentication service on the BR or integrate with a separate backend.

2.2 Critical configuration domains
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 24 37 39

   * - Domain
     - Typical parameters
     - Engineering check
   * - Radio PHY
     - Region, operating mode, channel plan, allowed mask
     - Compare exact settings on node and BR
   * - FAN profile
     - FAN 1.0 / 1.1 and supported features
     - Ensure mutually supported mode
   * - Network identity
     - PAN identity / network name where applicable
     - Identify intended deployment
   * - Security
     - Root CA/trust anchor, device cert/key, auth policies
     - Certificate chain and device key valid
   * - Routing
     - RPL root / prefix / routing policy
     - Backhaul and network routing configured
   * - Time and storage
     - Time validation, persistent counters where required
     - Prevent invalid credentials or stale state

2.3 Example architecture
~~~~~~~~~~~~~~~~~~~~~~~~

An FG28 power meter sends readings over the first radio hop to a router-capable FG28 node. A second hop carries the readings to the Wi-SUN border router. Ethernet or cellular backhaul connects it to the head-end system (HES). Delivery across this path also requires IP routing and a listening application.

2.4 Network formation sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. BR starts the configured FAN network and radio services.

#. BR publishes or arranges dissemination of network discovery/configuration information.

#. Already-joined router nodes participate in advertisements, forwarding and neighbour relationships.

#. New nodes scan, choose a network, authenticate, learn configuration and form routes.

#. Applications begin exchanging packets after the stack reports operational connectivity.

Do not change radio regions or transmit power solely to make a test pass. RF settings must match the hardware certification, selected region and local regulatory requirements.

.. raw:: latex

   \clearpage

3. PAN discovery and selection
------------------------------

3.1 Selecting a PAN
~~~~~~~~~~~~~~~~~~~

A joining node begins with an allowed PHY and channel configuration, listens for networks, and may actively solicit discovery information. Neighboring Wi-SUN devices can transmit advertisements that help the node compare candidate Personal Area Networks (PANs). Discovery does not mean the node is authenticated or permitted to send ordinary IP data.

3.2 Discovery control frames
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 16 36 48

   * - Frame
     - Meaning
     - Typical purpose
   * - PAS
     - PAN Advertisement Solicit
     - Actively requests PAN discovery information
   * - PA
     - PAN Advertisement
     - Announces information for PAN discovery/selection
   * - PCS
     - PAN Configuration Solicit
     - Requests network configuration after authentication
   * - PC
     - PAN Configuration
     - Conveys configuration, protected as defined by FAN

3.3 Simplified discovery exchange
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/pan-discovery.png
   :width: 90%
   :alt: The joining node may send PAS. An existing router sends PA.

   The node compares advertised PANs, chooses a candidate and selects a neighbour to carry EAPOL traffic.

3.4 What can prevent discovery?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- PHY mode or frequency/channel plan differs from the BR network.

- Antenna, board RF path, or radio front end is not functioning.

- Weak signal or interference prevents correct reception.

- Network advertisements are absent, or discovery filtering excludes a candidate.

PA and PAS are discovery messages. They should not be confused with PC and PCS, which concern network configuration after the security phase.

Do not interpret a detected PA as proof that the network will accept the device. Certificate-based authentication is a separate admission step.

.. raw:: latex

   \clearpage

4. Authentication and secure admission
--------------------------------------

4.1 Authenticating the node
~~~~~~~~~~~~~~~~~~~~~~~~~~~

In Wi-SUN FAN, network admission relies on IEEE 802.1X-related access control and EAP-TLS mutual authentication carried using EAPOL. The joining device is the supplicant; authentication exchanges can be relayed through the Wi-SUN network towards the authentication function associated with the BR infrastructure.

4.2 High-level exchange
~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/authentication.png
   :width: 90%
   :alt: The joining node conducts mutual authentication with the authentication service through a relay or border router.

   The lines summarise a relayed handshake. After successful authentication, the node establishes the security state needed to receive protected FAN traffic.

4.3 Credentials and security state
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Device identity certificate and corresponding private key must be provisioned safely.

- The peer certificate must validate under the configured trust anchor and policies.

- A successful exchange establishes keying material; group keys used by the FAN are managed by the network.

- Frame counters and persistent security state matter for replay protection and safe reconnect behavior.

4.4 Security failure symptoms
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 27 35 38

   * - Symptom
     - Possible cause
     - Verify
   * - Stuck authenticating
     - CA or device certificate mismatch
     - Chain, expiry, trust anchor
   * - TLS exchange abort
     - Private key or signature failure
     - Key matches certificate
   * - Repeated EAPOL retries
     - Poor RF path or relay issue
     - Packet loss and BR logs
   * - Works after reprovision
     - Cached security state inconsistent
     - SDK-approved credential reset

Never place production private keys, device certificates containing secrets, or network key material in documentation screenshots, source repositories, debug logs or shared chat messages.

The exact implementation location of the authentication server and supported recovery flow is vendor- and deployment-dependent. Follow the approved SDK guidance.

.. raw:: latex

   \clearpage

5. Acquiring the PAN configuration
----------------------------------

5.1 Acquiring configuration
~~~~~~~~~~~~~~~~~~~~~~~~~~~

After authentication and establishment of the required security state, the node acquires network parameters. A node may send PAN Configuration Solicit (PCS) and receive PAN Configuration (PC). The applicable security treatment allows it to process protected configuration information.

5.2 Configuration content and its role
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN configuration information communicates network-wide operating state needed for interoperability, particularly channel-hopping schedule and network parameter coherence. Specific information elements and frame encodings are profile-dependent and belong to the MAC and channel-management documentation.

5.3 Conceptual message path
~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/pan-configuration.png
   :width: 90%
   :alt: The node sends a configuration solicit. A neighbour returns the protected PAN configuration.

   After receiving PC, the node verifies and decrypts the frame as required, validates the operating parameters and proceeds to IPv6 and RPL configuration.

5.4 Checks during configuration
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Confirm that PAN configuration frames can be received and correctly authenticated/decrypted.

- Verify that the device applies the network channel mask, hopping schedule and operating constraints as intended.

- Confirm no mismatched profile or stale configuration is causing repeated joins.

- Avoid inferring compatibility from a single RF channel measurement.

Network discovery, authentication, and PAN configuration are distinct steps even if the vendor exposes them through one high-level join function.

Do not disable authentication or frame protection as a workaround for a failed PC/PCS exchange on a production deployment.

.. raw:: latex

   \clearpage

6. Routing setup and the operational state
------------------------------------------

6.1 Configuring IPv6 routing
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

After the network parameters are available, the device completes IP-layer connectivity. Router-capable devices select suitable parents and participate in the RPL topology rooted at the Border Router. IPv6 address configuration and reachability handling must also complete. Specific control exchanges and sub-states depend on FAN version, device role and SDK.

6.2 Key control mechanisms
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 33 67

   * - Mechanism
     - Responsibility
   * - RPL DIO
     - Advertises routing topology and information used in parent/rank calculations
   * - RPL DIS
     - Solicits DIO information when necessary
   * - RPL DAO / DAO-ACK
     - Supports downward route advertisement and confirmation where used
   * - IPv6 Neighbor Discovery
     - Provides IP neighbour and reachability procedures
   * - DHCPv6 / address registration
     - May configure addresses and registration depending on profile/stack

6.3 Simplified routing exchanges
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/routing.png
   :width: 90%
   :alt: A router receives DIO information, configures neighbours and addresses, sends a DAO and receives a DAO-ACK where used.

   The parent advertises a route toward the root. The border router learns downward reachability. Once the stack reports operational status, test both the uplink and the return path.

6.4 What operational means
~~~~~~~~~~~~~~~~~~~~~~~~~~

The device is admitted to the FAN and has established the networking state needed for normal traffic. The application should still verify UDP/TCP communication and backend reachability: a successful join event alone does not prove the cloud, server, or meter interface is working.

Routing repairs can change the selected parent or packet path. Avoid assuming a fixed neighbour or permanent one-hop connection in an operational mesh.

.. raw:: latex

   \clearpage
   \begingroup\small\fvset{fontsize=\footnotesize,baselinestretch=0.90}

7. Firmware integration and logging
-----------------------------------

7.1 Illustrative join-state monitor in C
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The following program is buildable standard C and models status reporting. It is intentionally not an EFR32 Wi-SUN stack implementation; the real join-state enum/event must be mapped from the installed SDK.

.. literalinclude:: _static/examples/join_state_demo.c
   :language: text

7.2 Build and read the log
~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   gcc -Wall -Wextra -std=c11 join_state_demo.c -o join_state_demo
   ./join_state_demo

The program emits five events using fixed elapsed times supplied by the example. The last line is “join=Operational elapsed=20500 ms”. On hardware, log the stack event and the elapsed time measured on that device.

7.3 SDK integration plan
~~~~~~~~~~~~~~~~~~~~~~~~

- Select and record board, MCU, Wi-SUN SDK release, FAN version, region and PHY profile.

- Configure credentials and network name using approved vendor facilities.

- Call the SDK join operation, subscribe to join-state/connection events, and log time and failure reason.

- After operational indication, obtain the device IPv6 address and test application reachability.

For Silicon Labs, consult the installed sl_wisun stack API documentation for sl_wisun_join(), event callbacks, and supported state enumerations. Function signatures change between SDK releases; the example above does not claim to invoke those APIs.

.. raw:: latex

   \endgroup
   \clearpage

8. Troubleshooting, validation and references
---------------------------------------------

8.1 Stage-by-stage fault isolation
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Where it stops
     - Likely investigation
   * - Select PAN
     - PHY mismatch, missing PA, filtering, channel mask, RF conditions
   * - Authenticate
     - Trust anchor, device cert/key, EAPOL relay, BR security policy
   * - Acquire PAN Config
     - PCS/PC delivery, decryption, stale config, channel-hopping mismatch
   * - Configure Routing
     - Parent quality, RPL messages, DHCPv6 / neighbour state, address registration
   * - Operational but no data
     - App socket, IPv6 path, BR forwarding, firewall, HES/cloud service

8.2 Acceptance checklist
~~~~~~~~~~~~~~~~~~~~~~~~

- Recorded device and BR firmware / stack version, FAN profile and regional PHY settings.

- Observed discovery, authentication, PAN configuration, routing and operational transitions.

- Verified valid time/trust settings without exposing private keys.

- Confirmed assigned IPv6 address and route towards Border Router.

- Tested uplink and, where applicable, downlink application traffic.

- Recorded packet delivery rate and reconnect behavior after a controlled link interruption.

8.3 Key cautions
~~~~~~~~~~~~~~~~

FAN 1.1 low-power node behavior and join optimizations may differ from FAN 1.0 router joining. Do not copy a join trace between device classes without identifying the exact profile.

The individual join-state durations vary with radio environment, network size, authentication latency, security caching, timers and SDK configuration. Do not treat illustrative logs or example durations as measured performance.

8.4 Technical references
~~~~~~~~~~~~~~~~~~~~~~~~

- `Texas Instruments — Wi-SUN FAN 1.0 Join Process <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/7.41.00.17/exports/docs/ti_wisunfan/html/wisun-stack/join_process.html>`_

- `Silicon Labs — Wi-SUN API Calls to Connect <https://docs.silabs.com/wisun/latest/wisun-connection-details/>`_

- `Silicon Labs — Security Concepts and Design Considerations <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`_

- `Texas Instruments — Wi-SUN FAN Stack Advanced Features <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/8.32.00.07/exports/docs/ti_wisunfan/html/wisun-guide/advanced-wisun-features.html>`_

This guide covers join-state behaviour and architecture. Use the certified stack release and project configuration for packet-field encodings and exact FG28 API details.

.. END:main_content:0:0
