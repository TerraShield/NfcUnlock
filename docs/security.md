# Security model

## Assets

- Windows account password and its encrypted representation.
- Phone secret `K`, Android Keystore AES wrapping key, and P-256 private key.
- Pairing metadata, PC identity, certificate pin, challenge state, and named-pipe credential handoff.

## Trust boundaries

- NTAG215 / NFC: untrusted trigger only; UID is cloneable and ignored for authorization.
- Android app process: handles sensitive material only after biometric authorization; minimize lifetime and never log secrets.
- Android Keystore: protects non-exportable keys and gates cryptographic operations on biometric authentication.
- Local network: hostile. TLS certificate pinning, challenge-response, expiry, and replay prevention are mandatory.
- Windows service and Credential Provider: trusted computing base during sign-in. A local administrator/SYSTEM compromise can inspect process memory during a valid authentication.
- Git repository / CI: public-key and source material only; no credentials or private certificates.

## Required controls

- CSPRNG for `K`, nonces, challenge IDs, and one-time pairing secrets.
- P-256 ECDSA signatures over a canonical, versioned, domain-separated message.
- AES-256-GCM with unique nonces and authenticated metadata.
- Constant-time comparison for secret-derived authenticators where applicable.
- 30-second, single-use challenges; atomically mark a challenge consumed before credential release.
- TLS certificate pinning established during authenticated one-time pairing.
- Restrictive filesystem ACLs and SYSTEM-only named-pipe DACL.
- Zeroize transient secret buffers where supported; never log password, `K`, full nonce, or signature payloads.
- Fail closed on network, service, biometric, validation, or IPC errors.
- Preserve built-in Windows sign-in providers and a tested recovery path.

## Explicit limitations

- The NTAG215 is not a security factor and can be copied. It only launches the app.
- A compromised/rooted Android device or compromised Windows kernel/SYSTEM context can defeat protections at runtime.
- During a successful sign-in, the Windows service necessarily handles the decrypted password transiently so the standard Windows credential serialization can be produced. The design protects against recovery from either device/storage alone, not against a fully compromised endpoint while authentication is in progress.
- Machine DPAPI is defense in depth for the stored ciphertext; it is not a substitute for keeping `K` exclusively on the phone.
- Biometric enrollment changes must invalidate the relevant Keystore key and force re-pairing.

## Out of scope / prohibited

- Custom LSA authentication package.
- Simulated keyboard input or password typing automation.
- Disabling Windows Hello, password, or other built-in providers.
- Logging secrets or committing generated credentials/certificates.
- Testing Credential Provider registration on the primary PC before Phase 6 approval.
