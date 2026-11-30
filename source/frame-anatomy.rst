.. START:section:1:0

IEEE 802.15.4 MAC frame anatomy
===============================

.. END:section:1:0

.. START:main_content:1:0

Wi-SUN FAN uses IEEE 802.15.4 MAC framing together with Wi-SUN FAN-specific conventions and
information elements. Field presence, sizes and ordering depend on the Frame Control Field
(FCF), addressing modes, security and IE options.

Simplified data-frame layout
----------------------------

.. list-table::
   :header-rows: 1
   :widths: 26 74

   * - Frame region
     - Fields in transmission order
   * - MAC header (MHR)
     - Frame Control → Sequence Number (if present) → Addressing Fields → Auxiliary Security Header (if enabled) → Header IEs
   * - MAC payload
     - Payload IEs (if present) and upper-layer data such as 6LoWPAN/IPv6 payload
   * - MAC footer (MFR)
     - FCS (PHY-dependent frame-check size)

Optional addresses, information elements and security fields change the byte offsets from
one frame to the next. Use the Frame Control Field to interpret each frame.

Frame control and addressing
----------------------------

- Frame type identifies classes such as data, acknowledgement, beacon or MAC command in the
  underlying IEEE format; exact frames used by FAN are profile-specific.
- ACK request indicates whether link-layer acknowledgement is requested for an eligible
  frame.
- PAN-ID compression and source/destination addressing modes control which address fields
  appear.
- Sequence number may be omitted in some modern frame formats; do not assume it always
  exists.
- IE-present and security-enabled bits indicate additional information-element and
  security-header processing.

Frame-check versus cryptographic integrity
------------------------------------------

FCS detects accidental transmission errors. Link-layer AES-CCM* security, when configured,
provides security services such as integrity/authentication and optional confidentiality.
These are different checks; passing CRC does not imply a frame is trusted or permitted.

.. note::

   A captured frame may contain readable MAC headers but encrypted payload content. A packet
   analyser needs the correct mode, channel timing, keys and capture capabilities to decode
   protected information.

.. END:main_content:1:0
