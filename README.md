# NfcPcUnlock

Windows sign-in using an Android phone, a passive NDEF NFC trigger, and biometric-gated cryptographic authentication.

> **Status:** Phase 0 — repository and design baseline. No credential provider or authentication implementation exists yet.

## Security invariants

- NTAG215 is a launch trigger only. Its UID is never an authorization factor.
- The Android device holds the 256-bit secret `K`, wrapped by Android Keystore; use requires biometric authentication.
- A P-256 Android Keystore key authenticates the paired phone.
- Windows stores only the password ciphertext, protected by machine DPAPI and restrictive ACLs. Neither `K` nor a plaintext password is persisted on Windows.
- Authentication uses a fresh, single-use, short-lived challenge and a pinned TLS connection.
- The standard Windows sign-in providers remain enabled. A recovery sign-in method is mandatory.
- Credential Provider experiments run only in a Windows 11 VM with a snapshot and a dedicated test account.

See [docs/STATE.md](docs/STATE.md) for the authoritative project state and [docs/architecture.md](docs/architecture.md) for the design.
