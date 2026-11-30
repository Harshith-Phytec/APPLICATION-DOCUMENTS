Wi-SUN IPv6 and 6LoWPAN Networking
==================================

.. rubric:: Field area network engineering guide

A meter sends a 24-byte reading to a collector across a Wi-SUN mesh. What
does each router forward? Which bytes cross the radio link? Where should an
engineer look if the reading arrives but the reply never returns?

This guide follows that exchange from the application's UDP socket to the
collector and back. It is written for embedded and network engineers who can
read an IP address and are new to Wi-SUN Field Area Networks (FANs).

.. rubric:: What you will be able to do

- Choose an IPv6 address with the right scope for a neighbour or a remote host.
- Estimate whether a UDP message fits in one radio frame under stated assumptions.
- Use observations from the node, border router and collector to locate a delivery failure.

.. raw:: latex

   \begingroup\let\clearpage\relax\tableofcontents\endgroup

.. START:auto_toctrees

.. toctree::
   :maxdepth: 3

   rstfile1
   addressing
   compression
   fragmentation
   routing
   validation

.. END:auto_toctrees
