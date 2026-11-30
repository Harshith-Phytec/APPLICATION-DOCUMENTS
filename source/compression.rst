.. START:section:2:0
How 6LoWPAN compresses headers
==============================

.. END:section:2:0

.. START:main_content:2:0
A basic IPv6 header occupies 40 bytes and a UDP header occupies 8 bytes.
Before adaptation, the 24-byte reading therefore occupies 72 bytes, assuming
there are no IPv6 extension headers. 6LoWPAN can reduce the radio cost of the
headers while preserving the information the receiver needs to reconstruct them.

What the decoder needs
----------------------

IPv6 Header Compression (IPHC) uses flags to describe which IPv6 fields
follow. For example, a common hop limit such as 64 can be encoded in flag
bits. For another value, such as 63, the sender carries the value inline.
This matters on a routed path where a hop can change the header size.

Address compression depends on the address and on information available
to the decoder. A suitable link-local address may be derived from a link-layer
address. For a routable prefix, peers can use a shared compression context.
If only a prefix can be reconstructed, the sender still carries the necessary
interface identifier bits. An external collector's address can therefore
take more space than a neighbouring interface's address.

Next Header Compression (NHC) can encode a UDP header compactly. Port values
affect how many port bits the sender carries. The receiver derives the UDP
length from the datagram. In the example below, the checksum is carried inline.

A byte budget for the reading
-----------------------------

Suppose the selected encoding uses 16 bytes for IPHC, including inline IPv6
fields, and 7 bytes for UDP NHC, including two full ports and the checksum.
These are illustrative encoder outputs for the calculation.

.. list-table::
   :header-rows: 1
   :widths: 35 43 22

   * - Representation
     - Calculation
     - Size
   * - IPv6 and UDP
     - 40 + 8 + 24
     - 72 bytes
   * - Adapted datagram
     - 16 + 7 + 24
     - 47 bytes

The saving is 25 bytes on this hop. Link-layer headers, security fields and
the frame check sequence are outside both totals. For a real trace, read
the IPHC flags, inline fields and UDP encoding before repeating the sum.
The field encodings are specified in
`RFC 6282 <https://www.rfc-editor.org/rfc/rfc6282.html>`_.

.. END:main_content:2:0
