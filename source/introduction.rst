.. START:section:0:0

Introduction
============

.. END:section:0:0

.. START:main_content:0:0

.. rubric:: Document 12 · Wi-SUN FAN engineering learning guide

Follow a field node from certificate-based admission to its first protected radio frame. Use the diagnostics to identify whether a failure occurred during identity verification, key installation, frame validation or IPv6 forwarding.

Learning objectives
-------------------

- Identify the security boundaries between a Wi-SUN field node, intermediate router and Border Router.

- Explain certificate identity, 802.1X, EAPOL and EAP-TLS mutual authentication.

- Distinguish PMK, PTK and GTK, rekeying, replay protection and MAC-layer encryption.

- Perform safe certificate diagnostics and interpret connection failures without exposing secrets.

Scope and assumptions
---------------------

This document describes Wi-SUN FAN security concepts and common FAN implementation practices. Hardware-specific APIs, available security storage, cipher options and exact join-state names depend on the FAN profile and vendor SDK. The examples are illustrative, not a replacement for the applicable certification specification.

**Note.** Follow the FAN profile and SDK used in the project; FAN 1.0 and FAN 1.1 features and vendor implementation details must not be assumed identical.

.. raw:: latex

   \clearpage

2. Security architecture overview
---------------------------------

Wi-SUN FAN uses layered security. Network admission relies on IEEE 802.1X and certificate-based EAP-TLS authentication. After successful admission and key establishment, IEEE 802.15.4 MAC security protects wireless frames using AES-CCM*. Applications may additionally use end-to-end security such as TLS or DTLS when required.

2.1 Security functions and responsibilities
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 32 68

   * - Component
     - Security responsibility
   * - Joining node / supplicant
     - Holds a unique private key and certificate; validates its authentication peer; runs EAP-TLS.
   * - Intermediate router
     - Relays appropriate EAPOL-related exchanges and forwards protected mesh traffic; is not automatically the authentication authority.
   * - Border Router / authenticator
     - Coordinates network admission and key management; implementation may host the authentication service or integrate with another trusted service.
   * - Certification authority (CA)
     - Signs device and/or infrastructure certificates and establishes a trust chain.
   * - 802.15.4 security engine
     - Uses configured keys, nonce/counter information and AES-CCM* to protect MAC frames.

2.2 Logical security flow
~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/security-flow.png
   :width: 95%
   :alt: A field node discovers a neighbour, authenticates with the infrastructure through a relay, establishes keys and sends protected frames hop by hop.

   The relay carries joining traffic. The border router can host the authentication service or reach it through a trusted backend. Its IP backhaul has a separate security boundary.

The diagram is intentionally simplified: individual protocol frames, security headers and timing have been omitted. RPL/IPv6 routing and radio channel scheduling operate alongside security; security admission is not itself IP routing.

**Warning.** Link-layer encryption protects radio hops, not necessarily application data after it exits the Wi-SUN network. Protect sensitive backhaul traffic and application payloads separately.

.. raw:: latex

   \clearpage

3. Device identity and X.509 certificates
-----------------------------------------

A node typically carries an X.509 device identity certificate and its matching private key. The certificate binds an identity and public key to an issuing CA. A verifying peer checks whether it trusts the issuing chain, the certificate validity and the appropriate certificate usage and policy requirements of the selected profile.

3.1 Certificate and key components
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 27 35 38

   * - Item
     - Purpose
     - Handle with care
   * - Device certificate
     - Public identity and public key, typically provisioned per device.
     - May be read for diagnostics; protect identity metadata where relevant.
   * - Device private key
     - Proves possession of device identity during TLS authentication.
     - Never export to debug logs, source control or shared documentation.
   * - Root/intermediate CA certificate
     - Allows verification of certificate chains.
     - Provision from an authenticated trusted source.
   * - Border Router credential
     - Authenticates network infrastructure as required by the profile.
     - Use a valid identity and trusted chain; verify expiry and role.

3.2 Provisioning checklist
~~~~~~~~~~~~~~~~~~~~~~~~~~

- Assign a unique credential to each device; avoid cloning private keys across production devices.

- Use a trustworthy manufacturing or onboarding process for certificate and private-key injection.

- Record device identifiers, certificate provenance and versioned trust-store configuration.

- Ensure the device supports the required elliptic-curve and certificate profile; confirm against the vendor stack.

- Plan certificate validity, renewal and device retirement before production rollout.

**Note.** An X.509 file alone is not proof that the corresponding private key is available or usable. Test the device signing/authentication operation through the supported security interface.

**Warning.** Do not publish private-key files, authentication secrets, or unredacted certificate fingerprints tied to production assets in documents or issue trackers.

.. raw:: latex

   \clearpage

4. IEEE 802.1X, EAPOL and EAP-TLS
---------------------------------

IEEE 802.1X supplies access-control concepts; Extensible Authentication Protocol over LAN (EAPOL) carries EAP signalling in the network access process, while EAP-TLS authenticates participants using TLS and certificates. The exact relay path and message sequence depend on the FAN stack. Joining may proceed across relay-capable mesh nodes towards the Border Router.

4.1 Simplified authentication sequence
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. The unjoined node discovers a candidate PAN and identifies a usable joining path.

#. The node and network initiate EAP authentication messaging over the designated joining transport.

#. During EAP-TLS, peers present certificates and prove possession of the corresponding private keys.

#. Each side validates the relevant certificate chain, validity, identity requirements and trust policy.

#. On success, shared cryptographic key material is derived and network key-establishment procedures follow.

#. The node acquires permitted communication parameters and advances towards operational routing and application traffic.

4.2 Authentication versus authorization
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Authentication establishes identity and cryptographic proof; authorization is the decision to admit a specific device into the intended network. A certificate may be cryptographically valid but still be rejected by network policy or device allowlisting.

4.3 Common EAP-TLS failure categories
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Symptom
     - Likely cause / diagnostic
   * - Certificate validation error
     - Incorrect CA chain, validity period, policy or identity mismatch.
   * - TLS handshake failure
     - Incompatible supported algorithms, malformed credentials or private-key access failure.
   * - Authentication timeout
     - Weak joining path, repeated frame loss, relay reachability problem or busy Border Router.
   * - Authenticated, but cannot send IP
     - Look at key installation, configuration and RPL/IPv6 separately; not necessarily TLS.

**Warning.** Avoid disabling peer certificate validation to make a failing lab join succeed. Fix trusted certificates and the relevant identity policy instead.

.. raw:: latex

   \clearpage

5. PMK, PTK and group-key management
------------------------------------

After successful EAP-TLS authentication, Wi-SUN key management uses derived shared secrets and handshake procedures. PMK, PTK and GTK are distinct; they should not be interchanged or treated as application passwords.

.. list-table::
   :header-rows: 1
   :widths: 26 38 36

   * - Key
     - Role
     - Operational note
   * - PMK — Pairwise Master Key
     - Produced from authentication key material; basis for later pairwise establishment.
     - Longer lived than working traffic keys in many deployments.
   * - PTK — Pairwise Transient Key
     - Pairwise security association used in key-handshake/key-distribution protection.
     - Derived during a four-way exchange; not the same as the PMK.
   * - GTK — Group Transient Key
     - Provides group key material from which the Group AES Key (GAK) is derived for MAC frame protection.
     - Rotation and correct installation are essential.
   * - LGTK — LFN group key (FAN 1.1)
     - Separate group key material for Limited Function Nodes (LFNs) in supported FAN 1.1 deployments.
     - Do not assume LGTK exists in a FAN 1.0 deployment.

5.1 Key lifecycle
~~~~~~~~~~~~~~~~~

.. figure:: _images/key-lifecycle.png
   :width: 95%
   :alt: EAP-TLS establishes a PMK. The pairwise handshake establishes a PTK. Group keys are delivered, installed and refreshed for protected operation.

   Key distribution follows authentication. A supported group-key refresh can update an installed key while the pairwise security association remains valid.

Silicon Labs and TI implementation guides describe PMK/PTK/GTK lifetimes and rekey procedures. Any default lifetimes shown in vendor material are implementation defaults, not universal limits; use project security policy and supported SDK configuration.

5.2 Four-way and two-way exchanges
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The four-way handshake proves possession of key material and establishes pairwise protection for distributing network keys. Supported two-way updates can refresh group-key material without restarting the full certificate authentication process; exact preconditions and messages depend on the FAN profile.

**Warning.** Do not reuse frame counters with the same key after power loss or rollback. Verify the stack persists or otherwise safely manages counters and key state across reboot.

.. raw:: latex

   \clearpage

6. MAC frame security, AES-CCM* and replay protection
-----------------------------------------------------

IEEE 802.15.4 security supplies authenticated encryption/integrity mechanisms at the link layer. Wi-SUN FAN profiles use AES-CCM* for protected frames. Receivers must identify the correct installed key and validate authentication information before accepting protected traffic.

6.1 Protected-frame conceptual layout
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: _images/protected-frame.png
   :width: 95%
   :alt: MAC header, auxiliary security header, protected payload, message integrity code and frame check sequence. The auxiliary header carries security control, counter and key-identification information as applicable.

   Conceptual secured MAC frame. The MIC and FCS are distinct fields. Field lengths and presence depend on the frame and security configuration.

The message integrity code (MIC) lets a receiver verify frame authenticity and integrity using the selected key. The frame check sequence (FCS) in the MAC footer detects transmission errors. It can pass even when the cryptographic integrity check fails.

6.2 Why frame counters matter
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A counter and nonce construction help distinguish transmissions and prevent an attacker from simply replaying a recorded old frame. Implementations must manage freshness checks, counter persistence and key transitions. A CRC can detect random transmission errors but cannot prevent deliberate forgery.

6.3 Security coverage and limits
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table::
   :header-rows: 1
   :widths: 49 51

   * - Provides when correctly configured
     - Does not automatically provide
   * - Network admission with certificate-backed mutual authentication.
     - Strong security for the cloud/API/backhaul outside the FAN.
   * - Link-layer confidentiality and authenticity.
     - Protection against all radio jamming or physical denial of service.
   * - Replay resistance based on counters and keys.
     - Secure application authorization or safe device actuation.
   * - Controlled key renewal mechanisms.
     - Automatic protection if device private keys are exposed.

**Note.** Read the FCS/CRC result and the cryptographic MIC result separately in a trace. A frame can pass the FCS check and fail MIC validation.

.. raw:: latex

   \clearpage
   \begingroup\small\fvset{fontsize=\footnotesize,baselinestretch=0.90}

7. Certificate inspection in C
------------------------------

The following C example is a host-side certificate inspection helper using OpenSSL. It verifies that a certificate parses and reports identity/validity metadata, but does NOT perform Wi-SUN EAP-TLS authentication, validate a certificate chain or replace embedded stack APIs.

7.1 Inspect an X.509 certificate
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. literalinclude:: _static/examples/cert_inspect.c
   :language: text

Build on a host with a C compiler, pkg-config and OpenSSL development headers. Supply a public development certificate in PEM format.

.. code-block:: text

   gcc -std=c11 -Wall -Wextra cert_inspect.c -o cert_inspect $(pkg-config --cflags --libs openssl)
   ./cert_inspect node-cert.pem

The output contains the subject and validity dates. Check the chain, intended use and admission policy separately. Confirm private-key availability through the FG28 security interface.

7.2 Useful host commands
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: text

   openssl x509 -in node-cert.pem -noout -subject -issuer -dates
   openssl x509 -in node-cert.pem -noout -text
   openssl verify -CAfile trusted-ca.pem node-cert.pem

**Warning.** Only run certificate tests with authorised materials. Never copy a production private key onto a development PC just to troubleshoot a join problem.

.. raw:: latex

   \endgroup
   \clearpage

8. Troubleshooting and validation
---------------------------------

.. list-table::
   :header-rows: 1
   :widths: 29 71

   * - Observation
     - Checks / likely layer
   * - No PAN found
     - RF band/PHY region settings, PAN advertisement, antenna, discovery states.
   * - PAN found, EAP fails
     - CA trust chain, X.509 certificate, key pairing, authenticator/relay reachability.
   * - Handshake repeats
     - Packet loss, key state mismatch, stale time/counter state, configuration mismatch.
   * - Authenticated, no IPv6 traffic
     - GTK install/state, 6LoWPAN, IPv6 addressing, RPL and route availability.
   * - Traffic stops after reboot
     - Counter/key persistence, rekey synchronization, clock/reset behavior.
   * - Intermittent join
     - RF quality, parent/relay availability, timeout policy and auth workload.

8.1 Secure engineering practices
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

- Log join-state transitions, error categories and certificate fingerprints only if allowed by project policy.

- Synchronise device credential provision, Border Router trust store and authorised device inventory.

- Confirm key storage and anti-rollback behavior on the selected EFR32 device and SDK.

- Test reboot recovery, credential rejection, expired certificate handling and deliberate RF link interruption.

- Record exact Wi-SUN FAN version, SoC, SDK version, region and test configuration for reproducibility.

8.2 Technical summary
~~~~~~~~~~~~~~~~~~~~~

Wi-SUN security spans identity, authenticated network access, key establishment and protected wireless frames. X.509 certificates with EAP-TLS support mutual authentication; PMK/PTK/GTK support subsequent key management; AES-CCM* protects MAC traffic. Security troubleshooting should isolate certificate validation, key handshakes, counters, radio connectivity and the higher-level IPv6/RPL network path.

8.3 References
~~~~~~~~~~~~~~

- `Silicon Labs — Wi-SUN FAN Security Concepts and Design Considerations <https://docs.silabs.com/wisun/latest/wisun-security-concepts-design-considerations/>`_

- `Texas Instruments — Wi-SUN FAN Stack Software Overview <https://www.ti.com/document-viewer/lit/html/SWRA714B>`_

- `TI — Wi-SUN FAN 1.0 Stack User Guide (EAPOL layer) <https://software-dl.ti.com/simplelink/esd/simplelink_cc13xx_cc26xx_sdk/7.10.02.23/exports/docs/ti_wisunfan/html/wisun-stack/networklayer.html>`_

- `IETF — RFC 8376, LPWAN Overview <https://www.rfc-editor.org/rfc/rfc8376.html>`_

- `Wi-SUN Alliance <https://wi-sun.org/faqs/>`_

- `Silicon Labs — Limited Function Nodes and group keys <https://docs.silabs.com/wisun/2.11.0/wisun-lfn/>`_

**Note.** This guide is educational. Production deployments must follow the exact applicable Wi-SUN certification profile and the approved vendor stack/security provisioning workflow.

.. END:main_content:0:0
