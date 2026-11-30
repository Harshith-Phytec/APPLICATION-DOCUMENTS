.. START:section:1:0

Introduction
============

.. END:section:1:0

.. START:main_content:1:0

Wi-SUN is a wireless networking technology designed for large-scale Internet of Things (IoT) deployments. It is used to connect many field devices—such as smart meters, sensors and control equipment—so that they can exchange information over a wireless network.

The name Wi-SUN refers to Wireless Smart Utility Network. Wi-SUN technology is commonly associated with utility and infrastructure applications where devices may be spread across streets, buildings, substations or wide geographic areas. Instead of requiring a separate wired connection to every device, Wi-SUN allows compatible devices to communicate using radio links.

What is Wi-SUN FAN?
-------------------

Wi-SUN Field Area Network (FAN) is a network profile intended for connecting field devices over an IPv6-based wireless mesh. A field area network can cover a broad physical area and may contain many nodes. Data can travel directly between neighbouring devices or pass through other router-capable nodes before reaching its destination.

A Wi-SUN FAN deployment normally includes field devices, router nodes and a Border Router. The Border Router provides the connection between the Wi-SUN mesh and an external IP network, such as an operator network, enterprise network or application infrastructure.

Why is Wi-SUN needed?
---------------------

Utility and infrastructure systems often need to collect measurements and status information from a large number of geographically distributed devices. A wired connection to every endpoint can be expensive or difficult to install. A wireless network can reduce the need for individual communication cables and can support devices in locations where wiring is inconvenient.

.. START:list:1:0:3-

.. LIST_META: {"type": "bullet", "head": "", "items": ["Wide-area connectivity: supports communication across a distributed field deployment.", "Multi-hop communication: data can pass through intermediate nodes when a direct radio link is not available.", "IP-based networking: IPv6 provides a familiar networking foundation for addressing and communication.", "Two-way communication: systems can collect measurements and, where the application permits, send commands or configuration information back to devices."]}

- Wide-area connectivity: supports communication across a distributed field deployment.
- Multi-hop communication: data can pass through intermediate nodes when a direct radio link is not available.
- IP-based networking: IPv6 provides a familiar networking foundation for addressing and communication.
- Two-way communication: systems can collect measurements and, where the application permits, send commands or configuration information back to devices.

.. END:list:1:0:3

Where Wi-SUN fits in an IoT system
----------------------------------

Wi-SUN provides the communication network between field devices and the IP network. It does not, by itself, define the complete business application, billing platform or cloud dashboard. Those functions are normally provided by systems connected beyond the Border Router.

For example, a smart meter may send consumption readings through the Wi-SUN network to a Border Router. An application server can then receive the data, store it and display it to an operator. A return path may carry an authorised control message back towards the field device.

Document objective
------------------

Build a clear first understanding of Wi-SUN wireless networking before studying device architecture, RF operation, protocol layers, network joining and implementation.

2. Problems Wi-SUN Helps Address
--------------------------------

A field communication network must work under practical conditions: devices may be far apart, radio paths may be obstructed, the number of endpoints may grow, and communication links may change over time. Wi-SUN FAN is designed to support this type of distributed networking environment.

2.1 Challenges in field deployments
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table:: Common field deployment challenges
   :header-rows: 1
   :widths: 25 75

   * - Challenge
     - Why it matters
   * - Large physical area
     - Devices may be distributed across streets, campuses, utility zones or industrial sites.
   * - No practical cable route
     - Installing and maintaining a wired connection to every endpoint may be difficult.
   * - Obstructed radio paths
     - Buildings, equipment and distance can weaken or block a direct wireless link.
   * - Growing device count
     - The network should be planned to support many devices and additional endpoints.
   * - Changing link quality
     - Interference, environmental conditions and device availability can affect radio links.
   * - Need for remote information
     - Operators may need readings, alarms and status information from distant devices.

2.2 How Wi-SUN addresses these challenges
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Mesh networking allows traffic to use intermediate router nodes instead of depending only on a direct connection to the destination. IPv6-based communication provides standard IP addressing and supports integration with IP networks. Standardised Wi-SUN FAN profiles help compatible products implement a common set of networking behaviours. Wireless links avoid the need to run a dedicated data cable to every field endpoint. Network mechanisms such as routing and channel management help devices maintain communication as network conditions change.

2.3 Important point
~~~~~~~~~~~~~~~~~~~

Wi-SUN does not guarantee that every radio link will work in every location. Actual performance depends on the selected frequency band, regional regulations, radio hardware, antenna design, installation, interference, network configuration and the environment. Proper site planning and testing remain important.

3. Wi-SUN FAN at a Glance
-------------------------

A Wi-SUN FAN is best understood as a collection of wireless devices connected through a mesh network. Each device has a defined role. Some devices provide or consume application data, while router-capable devices help move packets across the network.

3.1 Main device roles
~~~~~~~~~~~~~~~~~~~~~

.. list-table:: Typical Wi-SUN FAN device roles
   :header-rows: 1
   :widths: 20 50 30

   * - Device role
     - Main responsibility
     - Simple example
   * - Border Router
     - Connects the Wi-SUN FAN to an external IP network and supports communication between the mesh and the backhaul.
     - Gateway connected to an IP network.
   * - Router Node
     - Forwards network traffic for other devices and helps extend mesh connectivity.
     - A powered field router installed between distant nodes.
   * - Leaf Node
     - Typically acts as an endpoint that sends or receives its own application data; it does not serve as a transit router for other nodes.
     - A smart meter or sensor endpoint.

3.2 Simplified network view
~~~~~~~~~~~~~~~~~~~~~~~~~~~

The following diagram shows a logical example. The exact number and arrangement of router nodes and leaf nodes depend on the deployment.

.. code-block:: text

   Application / Head-End System
                |
      External IP Network / Backhaul
                |
        Wi-SUN Border Router
                |
     Router Node <--> Router Node
        /      \          /      \
   Leaf Node  Leaf Node  Leaf Node  Leaf Node
   (meters)   (sensors)  (meters)   (field devices)

3.3 The role of the Border Router
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The Border Router is the connection point between the Wi-SUN mesh and an external IP network. It enables applications outside the mesh to communicate with reachable Wi-SUN devices, subject to the network design, addressing, routing and security configuration. It is not the same as an ordinary leaf endpoint.

A deployment may use one or more Border Routers depending on its availability, coverage and design requirements. The actual architecture should be confirmed against the selected Wi-SUN FAN profile and vendor implementation.

4. How Communication Works
--------------------------

Wi-SUN communication uses radio links between neighbouring devices. When the destination is not within direct radio range, the network can forward the data through one or more router nodes. This is called multi-hop communication.

4.1 Basic communication sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. A field device, such as a smart meter, creates application data—for example, a measurement or status value.
#. The device passes the data to its networking functions so that it can be prepared for transmission.
#. The sending node transmits a wireless frame to a neighbouring device that can receive it.
#. If the receiving device is the destination, the data is passed towards the destination application. If not, a router node may forward the packet along the selected route.
#. The packet continues across the mesh until it reaches the Border Router or its intended destination.
#. When the data is intended for an external application, the Border Router provides the path from the Wi-SUN network to the external IP network.

4.2 Example: smart meter to monitoring application
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Consider a smart meter installed at a customer location. The meter produces an energy reading. A Wi-SUN-capable field device sends the reading over the wireless mesh. Depending on the network layout, the packet may travel directly to a Border Router or through intermediate router nodes. The Border Router connects the mesh to the IP backhaul, and the monitoring application receives the reading.

4.3 Two-way communication
~~~~~~~~~~~~~~~~~~~~~~~~~

The communication path can also be used in the reverse direction when the application and device support the required operation. For example, an authorised system may send a configuration request or control message through the IP network and Border Router towards a field device. The exact application protocol and command behaviour are outside the scope of this introductory document.

4.4 One radio hop versus end-to-end path
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A radio hop is the wireless connection between two neighbouring nodes. An end-to-end path is the complete route that a packet follows from its source to its destination. A packet may cross several radio hops before reaching the Border Router or another endpoint. These two terms should not be treated as identical.

5. Key Features and Benefits
----------------------------

5.1 Mesh networking and multi-hop paths
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In a mesh network, router-capable devices can forward traffic for other devices. This can extend the effective communication area beyond the range of a single radio link. A network may also have alternative paths, depending on its topology and routing state. If a link becomes poor or a router becomes unavailable, routing mechanisms may allow the network to select another suitable path. This capability is often described as self-healing, but it depends on the available topology and successful routing updates.

5.2 IPv6-based networking
~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN uses IPv6 as its network-layer foundation. IPv6 provides a large address space and standard IP networking concepts. This helps field devices participate in IP-based communication and supports integration with other IP networks. Low-power wireless links require adaptation techniques, which are covered in a later document in this series.

5.3 Interoperability through profiles and standards
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN FAN is based on defined specifications and profiles intended to support interoperability between conforming products. Interoperability still depends on using compatible profiles, regional settings, supported features, security configuration and implementation versions. A product should not be assumed to support every optional feature simply because it is described as Wi-SUN-capable.

5.4 Operation in regulated radio bands
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN deployments use sub-GHz or other supported radio bands according to the applicable regional profile and product. Frequency availability, channel plans, transmit power and other radio parameters are subject to local regulations and hardware capabilities. Engineers must select the correct regional configuration for the deployment country.

5.5 Designed for field and infrastructure networks
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Wi-SUN is relevant to applications that need communication with many distributed devices over a broad area. Examples include smart utility metering, distribution automation, street lighting and environmental monitoring. The network can carry information from field endpoints towards central systems, while supported applications may also use the network for downlink communication.

5.6 Benefits at a glance
~~~~~~~~~~~~~~~~~~~~~~~~

* Reduces dependence on individual wired data connections to every field device.
* Supports multi-hop communication across a distributed wireless mesh.
* Uses IPv6-based networking for IP integration.
* Provides a standards-based foundation for compatible Wi-SUN FAN devices.
* Supports monitoring and two-way information exchange when implemented by the connected applications.

These are technology capabilities, not a promise of a specific range, throughput, latency or number of devices. Those values must be taken from the applicable product documentation and validated in the target environment.

6. Common Wi-SUN Use Cases
--------------------------

Wi-SUN FAN is suited to infrastructure deployments where many field devices need to exchange information with central systems. The following examples explain the application context at a high level.

6.1 Smart metering
~~~~~~~~~~~~~~~~~~

Smart meters measure electricity, gas or water usage and can send readings and status information to a utility system. A Wi-SUN mesh can provide the communication path from meters in the field to a Border Router and then to a head-end or meter data management system. Depending on the meter and application, the system may also support remote configuration or control.

6.2 Distribution automation
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Electricity distribution networks contain equipment that operators need to monitor. Field devices may report measurements, alarms and equipment status. A wireless field network can connect distributed monitoring points to the utility's communication infrastructure. Control functions require suitable application design, security and operational safeguards.

6.3 Smart street lighting
~~~~~~~~~~~~~~~~~~~~~~~~~

Street-light controllers can report lamp status, energy information and fault conditions. A central management application can use the network to monitor many lighting points and, where supported, send commands such as switching or dimming requests.

6.4 Environmental and infrastructure monitoring
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Sensors installed across a city, campus or industrial area can measure conditions such as temperature, humidity, air quality or equipment status. A mesh network can collect this information and deliver it to a monitoring platform.

6.5 Example system architecture
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A simplified smart utility deployment may contain the following elements:

* **Field endpoint:** smart meter or sensor that generates measurement data.
* **Wi-SUN router nodes:** forward packets across the wireless mesh.
* **Border Router:** connects the Wi-SUN FAN to the external IP backhaul.
* **Head-End System (HES) or application server:** receives, processes and stores device information.
* **Monitoring dashboard:** presents measurements, alarms and device status to operators.

The HES, database, billing platform and dashboard are application-system components. They are not automatically supplied by the Wi-SUN wireless network itself.

7. Practical Example, Limitations and Summary
---------------------------------------------

7.1 End-to-end example
~~~~~~~~~~~~~~~~~~~~~~

Assume a utility has smart meters installed across a neighbourhood. Each meter is connected to a Wi-SUN-capable field device. Router nodes are placed where required to provide a usable mesh path. A Border Router connects the mesh to the utility's IP network.

#. The meter produces an energy reading.
#. The field device sends the reading over its wireless link.
#. One or more router nodes forward the packet when a multi-hop path is required.
#. The Border Router connects the Wi-SUN network to the IP backhaul.
#. The utility application receives the reading and makes it available for monitoring or further processing.

7.2 Important deployment considerations
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

* **Radio planning:** check coverage, antenna placement, obstructions and interference.
* **Regional compliance:** confirm the correct radio band, channel plan and permitted transmit settings.
* **Device compatibility:** verify the Wi-SUN FAN profile, supported features and firmware versions.
* **Security:** use the approved authentication and credential-provisioning process.
* **Network design:** plan router placement, Border Router connectivity and expected traffic.
* **Testing and monitoring:** validate joining, packet delivery, link quality and recovery behaviour in the actual deployment.

7.3 Scope and limitations
~~~~~~~~~~~~~~~~~~~~~~~~~

This document introduces Wi-SUN wireless networking and focuses mainly on Wi-SUN Field Area Network (FAN). It does not provide detailed PHY or MAC frame formats, frequency-hopping schedules, 6LoWPAN operation, RPL routing internals, authentication exchanges, packet captures or vendor-specific configuration commands. Those subjects are addressed by later documents in the 17-document roadmap.

8. Summary
----------

Wi-SUN FAN is an IPv6-based wireless mesh networking technology for connecting distributed field devices. Its main concepts include radio communication between neighbouring devices, multi-hop forwarding through router nodes, endpoint devices that provide application data, and a Border Router that connects the mesh to an external IP network.

Wi-SUN is relevant to smart metering, distribution automation, street lighting and infrastructure monitoring. Understanding its purpose, device roles and basic communication path provides the foundation for studying the radio layer, MAC layer, frequency hopping, IPv6, routing, security and implementation in the next documents.

9. References
-------------

* `Wi-SUN Alliance – Frequently Asked Questions <https://wi-sun.org/faqs/>`_
* `Wi-SUN Alliance – Overview presentation <https://wi-sun.org/wp-content/uploads/Wi-SUN-Overview-NAInterop-August-2025-r2.pdf>`_
* `Texas Instruments – Wi-SUN FAN Stack Software Overview <https://www.ti.com/document-viewer/lit/html/SWRA714B>`_
* `Texas Instruments – Wi-SUN FAN Stack User Guide <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/latest/exports/docs/ti_wisunfan/html/wisun-guide/wisun-index.html>`_

**Document 01 of 17 | Wi-SUN Fundamentals**

.. END:main_content:1:0
