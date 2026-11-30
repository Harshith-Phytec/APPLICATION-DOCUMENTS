Wi-SUN MAC Layer and Wireless Frame Communication
=================================================

.. rubric:: Document 06 of 17 · Radio and Network Protocols

.. rubric:: Purpose and scope

This engineering guide explains how the Media Access Control (MAC) sublayer moves frames
between neighbouring Wi-SUN FAN radios. Topics include IEEE 802.15.4 framing, MAC
addressing, information elements, CSMA-CA, acknowledgements, retry behaviour,
channel-hopping interaction, link security and diagnostic techniques.

.. rubric:: Learning outcomes

- Identify the difference between a PHY packet, MAC frame and IPv6 packet.
- Recognise MAC frame control, sequence number, addressing, security, information elements,
  payload and FCS.
- Explain a single-hop TX/ACK exchange and the causes of retry or drop.
- Separate link-layer communication from RPL multi-hop routing and application-level
  delivery.
- Use firmware-level code examples to interpret frame control and link statistics.

.. note::

   Focus: Wi-SUN Field Area Network (FAN). Precise frame fields and MAC behaviour depend on
   the FAN revision, IEEE standard revision, radio mode, device role and implementation.
   Examples are explicitly simplified.

.. rubric:: Place in the series

Document 05 introduced the physical radio layer. This document explains how a node decides
when to send a frame, how it identifies its neighbour, and how the neighbour accepts or
acknowledges that frame. Document 07 continues with frequency-hopping schedules and channel
management.

.. raw:: latex

   \begingroup\let\clearpage\relax\tableofcontents\endgroup

.. START:auto_toctrees

.. toctree::
   :caption: Contents
   :maxdepth: 1

   rstfile1
   frame-anatomy
   channel-access
   information-elements
   receive-processing
   firmware-examples
   validation

.. END:auto_toctrees
