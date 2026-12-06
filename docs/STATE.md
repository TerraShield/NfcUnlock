# Project state

## Current phase

Phase 1 — minimal Windows Credential Provider prototype. The first VM registration did not expose a tile for the selected `NfcTest` account. The prototype was unregistered, the VM rebooted, and the user confirmed both NfcPcUnlock registry keys are absent and normal sign-in through `NfcRecovery` works.

A likely cause was identified in the adapted sample: it created a credential only for user-array index 0. The implementation now enumerates every user. The revised source still requires a fresh Windows build and a controlled VM retest.

## Repository

- GitHub: https://github.com/TerraShield/NfcUnlock
- Default branch: `main`
- Working branch: `feature/phase-1-credential-provider`
- Draft PR: https://github.com/TerraShield/NfcUnlock/pull/2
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
- Uses Credential Provider v2 interfaces and the `ICredentialProviderUserArray`.
- The provider now creates one credential per user in the supplied user array, rather than only for index 0.
- Credential count now reflects successful allocations; invalid credential indices are rejected instead of dereferencing a null pointer.
- Provider state members are explicitly initialized.
- Local account serialization follows Microsoft's `KERB_INTERACTIVE_UNLOCK_LOGON` + Negotiate package path.
- Registration script writes the COM class friendly name and `InprocServer32` registration; unregister removes only the NfcPcUnlock CLSID keys.
- Build script targets Visual Studio 2022 / MSVC v143 / x64.
- No service or named-pipe handoff exists yet; password is entered manually for this proof.

## Validation status

- Previous source revision compiled locally with Visual Studio 2022 / MSVC v143 x64: zero warnings and zero errors.
- Previous revision passed GitHub CI, including Windows compile-only and Rust workspace checks.
- Previous revision was registered in the disposable VM, but no NfcPcUnlock tile was visible for the selected `NfcTest` account.
- User unregistered the provider, rebooted, confirmed normal sign-in through `NfcRecovery`, and confirmed both NfcPcUnlock registry keys return `False`.
- Revised per-user enumeration and COM registration changes are committed but **not yet rebuilt or runtime-tested**.
- Do not register the revised DLL until the new Windows CI/build succeeds and the user explicitly confirms the next VM registration test.

## Risks / open questions

- Exact Windows 11 LogonUI behavior remains unverified for the revised build.
- The first-user-only behavior was a strong candidate explanation for the missing tile, but it is not yet proven to be the only cause.
- If the tile remains absent, next diagnostic step is to verify COM activation of the registered CLSID and inspect relevant CredentialProviderFramework / Winlogon event logs before changing more code.
- The prototype still collects a disposable test password interactively; it is not integrated with the Rust service.
- Plaintext password exists transiently during the credential serialization path; the project guarantee is not protection against a compromised live endpoint.
- Microsoft sample code is retained with upstream copyright notices; see `windows/credential-provider/THIRD_PARTY_NOTICES.md`.

## Next action

Wait for the revised GitHub Actions Windows build and Rust checks. If they pass, ask the user to rebuild locally and transfer the new DLL to the disposable VM. Obtain explicit confirmation before re-registering. Then test with `NfcTest` selected while multiple accounts are listed. If still absent, gather COM activation and event-log diagnostics before further code changes.
