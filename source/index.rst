Wi-SUN Frequency Hopping and Channel Management
===============================================

.. rubric:: Document 07 · Wi-SUN FAN technical learning guide

How does a sender find a neighbour whose radio keeps changing channels? This guide follows a frame from channel selection to delivery, then shows how to check the configuration and diagnose missed transmissions.

For beginning and intermediate engineers working with RF and MAC operation.

.. rubric:: Learning objectives

- Calculate a channel centre frequency from an index and spacing.
- Trace how a sender reaches a neighbour during unicast, broadcast and discovery.
- Use timing estimates, retry counts and application delivery to investigate a failed link.

.. raw:: latex

   \begingroup\let\clearpage\relax\tableofcontents\endgroup

.. START:auto_toctrees

.. toctree::
   :caption: Contents
   :maxdepth: 1

   rstfile1
   channel-plans
   unicast
   broadcast-and-discovery
   synchronization
   c-examples
   validation

.. END:auto_toctrees
