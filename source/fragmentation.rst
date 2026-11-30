.. START:section:3:0
Frame budgets and fragmentation
===============================

.. END:section:3:0

.. START:main_content:3:0
IPv6 requires a link to support a maximum transmission unit (MTU) of at
least 1280 bytes. A Wi-SUN radio frame has its own size limit. Where a link
cannot carry the required IPv6 packet in one piece, adaptation below IPv6
allows smaller transmissions to deliver it.

Find the single-frame limit
---------------------------

Start with the frame capacity for the active radio mode. Deduct the MAC
header, information elements, security overhead and frame check sequence
as applicable. The remainder is the capacity available to 6LoWPAN.
Use the limits reported by the selected PHY and stack. A classic 127-byte
IEEE 802.15.4 frame is one possible format, and Wi-SUN configurations can
use larger frames.

Suppose 100 bytes remain for 6LoWPAN and the encoded headers take 23 bytes.
The application can send up to 77 bytes in one frame under these assumptions.
The 24-byte reading fits with 53 bytes to spare. A 78-byte payload would
exceed the budget by one byte. Recalculate when routing headers, security
settings or the compression context change.

Recognise fragments in a trace
------------------------------

In the RFC 4944 format, the first fragment carries a datagram size and tag.
Subsequent fragments also carry an offset in units of eight bytes. The
size describes the original IP datagram before 6LoWPAN compression. For
example, an offset value of 10 places data at byte 80 of the reconstructed
datagram. Match the fragment tag and size within the same link endpoints
and reassembly interval.

The receiver needs every piece before it can deliver the reassembled
datagram. A missing piece can leave several successfully received radio
frames with no corresponding UDP delivery. Compare missing offsets, MAC
retry counts and reassembly timeouts for the same exchange.

An IPv6 Fragment extension header identifies fragmentation performed by
the IPv6 source. A 6LoWPAN fragment header identifies fragmentation on the
adapted link. An upstream IP capture can show one intact packet even when
the radio carried several fragments.

See the `IPv6 MTU rules <https://www.rfc-editor.org/rfc/rfc8200.html#section-5>`_
and the `6LoWPAN fragmentation format <https://www.rfc-editor.org/rfc/rfc4944.html#section-5.3>`_.
For an example of a configurable fragmentation threshold, see the
`Silicon Labs traffic parameters <https://docs.silabs.com/wisun/2.11.2/wisun-stack-api/sl-wisun-params-traffic-s>`_.

.. END:main_content:3:0
