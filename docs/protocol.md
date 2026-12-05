# Protocol specification (design baseline)

**Status:** draft, Phase 0. Canonical binary encoding and test vectors are Phase 2 deliverables.

## Conventions

- Protocol version: integer `1` for the first implementation.
- Transport: HTTPS over the local network with the service certificate pinned during pairing.
- All IDs are opaque random identifiers; do not treat IP addresses, Android hardware IDs, or NFC UIDs as authenticators.
- All signed fields use one canonical encoding, explicit lengths, a fixed field order, and a domain-separation prefix. JSON serialization itself is not signed unless a canonical JSON format is explicitly selected and tested.

## Pairing

QR payload (proposed fields):
- `version`
- `pc_id`
- `service_address`
- `certificate_sha256`
- `pairing_secret` (random, one-time, short expiry)

Phone sends:
- `phone_id`
- `phone_signing_public_key` (P-256)
- `protocol_versions`

Windows stores the public key and pairing metadata. The user supplies the Windows account password locally to the pairing tool. Windows generates random `K` (32 bytes), encrypts the password using AES-256-GCM, and transfers `K` to Android over the pinned pairing channel. Pairing secret is consumed atomically and cannot be reused.

## Challenge

Service-to-phone message:
- `version`
- `challenge_id` (random, unique)
- `nonce` (at least 256 bits from the OS CSPRNG)
- `pc_id`
- `expires_at` (30 seconds after issue, using a monotonic server-side deadline for validation)
- `purpose` (fixed value identifying Windows sign-in)

The service retains challenge state server-side. The client cannot extend expiry.

## Signed response

The P-256 signature covers a canonical, domain-separated encoding of:
- protocol domain string and `version`
- `challenge_id`
- `nonce`
- `pc_id`
- `phone_id`
- `purpose`

The request also carries:
- `phone_id`
- `K` (32 bytes, sent only after biometric-gated Keystore operations)
- `signature`

The secret `K` is transported only inside the pinned TLS session. The signature proves possession of the paired phone key; TLS protects the transport of `K`. The service must not release credential material unless both checks pass.

## Validation order

1. Enforce size limits and protocol version.
2. Resolve a currently paired phone ID and public key.
3. Locate an outstanding challenge; reject unknown or already consumed IDs.
4. Check server-side monotonic deadline and PC/purpose binding.
5. Verify the P-256 signature over the exact canonical bytes.
6. Atomically consume the challenge to prevent concurrent replay.
7. Validate `K` by attempting AES-GCM decryption of the stored credential blob; reject authentication-tag failure.
8. Send transient credentials to the Credential Provider only after all checks succeed.

## Credential blob

AES-256-GCM encrypted account password. Associated authenticated data binds at least the protocol version, PC ID, account identifier, and credential-blob version. A fresh unique 96-bit GCM nonce is required for every encryption under the same key. The ciphertext, nonce, and authentication tag are stored on Windows; the blob is additionally protected using machine DPAPI and restrictive ACLs.

## Error behavior

Externally return generic authentication failure. Internally log only non-sensitive reason codes. Never log `K`, password, full nonce, signature bytes, pairing secret, or decrypted credential data.
