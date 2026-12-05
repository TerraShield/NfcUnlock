# Architecture

## Goal

At Windows startup, the user presents an NFC sticker to an Android phone. The NDEF URI launches the app; the user confirms biometrics; the phone authenticates to the paired PC; Windows signs in using a custom Credential Provider. The Windows password must not be recoverable from the PC alone or the phone alone.

## Components

1. **NFC trigger:** NTAG215 contains a custom NDEF URI. Android intent filtering opens the application. The tag UID is clonable and is never read for authorization or included as a trusted identity claim.
2. **Android app:** Kotlin. Holds a random 256-bit secret `K`, encrypted at rest under an Android Keystore AES key requiring biometric authentication for each use. A separate P-256 signing key in Android Keystore authenticates the paired phone and is also biometric-gated. Enrollment invalidates/requires re-pairing when the relevant biometric enrollment changes.
3. **Windows service:** Rust, starts before interactive sign-in. Hosts a local HTTPS endpoint using a per-install self-signed certificate. The app pins the certificate during pairing. The service validates challenges and signatures, decrypts the credential blob only in memory after receiving `K`, and sends the credential material to the Credential Provider over a named pipe whose DACL grants access only to SYSTEM.
4. **Credential Provider:** Native C++/COM implementing the Windows Credential Provider interfaces. It exposes a distinct sign-in tile and returns standard Windows credential serialization. The built-in Windows providers are never disabled.
5. **Pairing tool:** Windows-side tool used only from an already authenticated session. Displays a QR code containing the PC address, certificate fingerprint, and a one-time pairing secret. The phone generates its keys; public material is registered on Windows. The user enters the account password into the pairing tool; a fresh `K` is generated, the password is encrypted with AES-256-GCM, and `K` is transferred to the phone. Plaintext password and `K` must be zeroized from transient buffers where feasible.

## Authentication sequence

1. Windows service generates a CSPRNG challenge: protocol version, random challenge ID, random nonce, PC ID, and a 30-second expiry. Challenges are single-use.
2. The Android app is launched by the NDEF URI and connects using TLS with the paired certificate fingerprint pinned.
3. After successful biometric authorization, the Android Keystore P-256 key signs a canonical, domain-separated encoding of protocol version, challenge ID, nonce, PC ID, and phone ID.
4. The app sends the signed response and `K` over the pinned TLS channel. `K` is never sent over NFC and is never written to Android logs or persistent plaintext storage.
5. The service checks pairing state, signature, challenge identity, PC/phone IDs, expiry, and single-use status. It rejects malformed, expired, unknown, or replayed challenges.
6. The service decrypts the AES-256-GCM password blob, applies DPAPI machine protection and ACL checks to the stored blob, and passes the transient credential to the provider over the restricted named pipe.
7. The Credential Provider submits the appropriate standard Windows credential serialization. Windows makes the final authentication decision.

## Windows sign-in integration boundary

A valid application signature is not itself a Windows logon credential. The Credential Provider must collect/submit a Windows-supported credential serialization for the dedicated account. The implementation must follow Microsoft's Credential Provider contract and the official Windows-classic-samples SampleCredentialProvider. No custom LSA authentication package, keystroke simulation, or disabling of built-in providers is allowed.

The precise serialization and provider/service handoff must be proven in Phase 1 with a hard-coded **test-only** account in a VM before implementing the remaining system.

## Data at rest

- Android: `K` is stored only as ciphertext wrapped by an Android Keystore AES key. Private P-256 key material remains non-exportable in Keystore.
- Windows: stores the AES-256-GCM ciphertext and metadata, additionally protected by machine DPAPI and restrictive ACLs (SYSTEM and Administrators). It stores public keys and pairing metadata, never `K`.
- No real secrets, credentials, or certificates are committed to Git.

## Operational constraints

- Network may be unavailable during early boot. Automatic sign-in fails closed; the normal Windows sign-in methods remain available.
- Credential Provider development and registration are restricted to a Windows 11 VM with a snapshot and dedicated test account until Phase 6 is explicitly approved.
- Recovery instructions are a prerequisite to the first provider registration and will be added in Phase 1.
