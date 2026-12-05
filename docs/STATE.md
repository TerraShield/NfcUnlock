# Project state

## Current phase
Phase 1 — minimal Windows Credential Provider prototype. Implementation is committed on `feature/phase-1-credential-provider`; Windows VM build/runtime validation is pending.

## Repository
- GitHub: https://github.com/TerraShield/NfcUnlock
- Default branch: `main`
- Working branch: `feature/phase-1-credential-provider`
- Repository visibility: private

## Fixed user decisions
- NTAG215 stores a custom NDEF URI only; its UID is not trusted.
- Android stores random 256-bit `K` wrapped by a biometric-gated Android Keystore AES key.
- Android P-256 Keystore signing key authenticates the paired phone.
- Windows stores only AES-256-GCM ciphertext under `K`, additionally protected by machine DPAPI and restrictive ACLs.
- Rust service starts before interactive sign-in, issues 30-second single-use challenges, verifies phone signatures, and transfers transient credentials to the provider over a SYSTEM-only named pipe.
- Native C++/COM Credential Provider returns standard Windows credential serialization. Built-in providers remain enabled.
- No custom LSA authentication package and no simulated keystrokes.
- Credential Provider registration/testing is restricted to a disposable Windows 11 VM with a snapshot and dedicated test account.
- One phase at a time; next phase requires explicit user OK.

## Phase 0
- Bootstrap, architecture/security/protocol docs, Rust workspace, lockfile, CI and Dependabot are on `main`.
- GitHub Actions run `47583060120` passed fmt, check, test and Clippy.
- The user explicitly validated Phase 0 on 2026-12-06.

## Phase 1 implementation
- Added `docs/recovery.md` before any provider registration.
- Added a test-only C++ Credential Provider adapted from Microsoft's Windows-classic-samples `Samples/CredentialProvider/cpp`.
- Provider CLSID: `{D4B2C7F1-9E31-4A86-9C52-6E1A0B7D3F40}`.
- Uses Credential Provider v2 interfaces, user-array enumeration, a password field, and a submit button.
- Local account serialization follows Microsoft's `KERB_INTERACTIVE_UNLOCK_LOGON` + Negotiate package path.
- Build script targets Visual Studio 2022 / MSVC v143 / x64.
- Registration and unregistration scripts touch only the NfcPcUnlock CLSID keys and never disable built-in providers.
- No service or named-pipe handoff exists yet; password is entered manually for this proof.

## Important files
- `windows/credential-provider/NfcPcUnlockCredentialProvider.vcxproj`
- `windows/credential-provider/src/CSampleProvider.cpp`
- `windows/credential-provider/src/CSampleCredential.cpp`
- `windows/credential-provider/src/helpers.cpp`
- `scripts/build-credential-provider.ps1`
- `scripts/register-credential-provider.ps1`
- `scripts/unregister-credential-provider.ps1`
- `docs/recovery.md`
- `docs/test-plan.md`

## Validation status
- GitHub source commits created successfully.
- **Not yet built**: this environment cannot run Visual Studio/MSBuild or a Windows 11 VM.
- **Not registered or runtime-tested**: do not register until the user builds the DLL, creates a VM snapshot, and confirms a separate administrator recovery path.
- Phase 1 acceptance requires tile visibility, successful test-account logon through serialization, built-in provider fallback, unregistration, and reboot verification.

## Risks / open questions
- COM/SDK compile compatibility and exact Windows 11 LogonUI behavior remain unverified until the VM test.
- The prototype still collects a disposable test password interactively; it is not integrated with the Rust service.
- Microsoft sample code is retained with upstream copyright notices; see `windows/credential-provider/THIRD_PARTY_NOTICES.md`.
- Plaintext password exists transiently during the credential serialization path; the project guarantee is not protection against a compromised live endpoint.

## Next action
Build the x64 DLL inside the disposable Windows 11 VM. Do not register until compilation succeeds, the snapshot exists, and the recovery administrator is confirmed. Follow `windows/credential-provider/README.md` and `docs/recovery.md`.
