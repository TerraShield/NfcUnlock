# Project state

## Current phase
Phase 0 — repository bootstrap and design baseline. Awaiting user validation.

## Repository
- GitHub: https://github.com/TerraShield/NfcUnlock
- Default branch: `main`
- Visibility: private
- Initial commit: `76ce7d71ba16ce804c786045beaeb8d705328547`

## Decisions fixed by the user
- NTAG215 stores a custom NDEF URI and only launches Android app; UID is not trusted or used for authorization.
- Android stores random 256-bit `K`, wrapped by biometric-gated AES Android Keystore key.
- Android P-256 Keystore signing key authenticates the paired phone.
- Windows stores password ciphertext only, AES-256-GCM under `K`, additionally protected with machine DPAPI and ACL (SYSTEM/Administrators).
- Rust Windows service starts before interactive session, serves HTTPS with certificate pinning, issues 30-second single-use challenges, verifies signatures, decrypts credentials transiently, and hands them to Credential Provider over SYSTEM-only named pipe.
- Native C++/COM Credential Provider returns standard Windows credential serialization. Built-in providers remain enabled.
- One-time QR pairing from an authenticated Windows session; generated secrets/certificates stay local and are never committed.
- No custom LSA authentication package and no simulated keystrokes.
- Credential Provider tests only in Windows 11 VM with snapshot and dedicated test account.
- One phase at a time; next phase requires explicit user OK.

## Files introduced in Phase 0
- `.gitignore`, root `Cargo.toml`, `Cargo.lock`, `core/Cargo.toml`, `core/src/lib.rs`
- `android/README.md`
- `windows/service/README.md`
- `windows/credential-provider/README.md`
- `protocol/README.md`
- `scripts/README.md`
- `docs/architecture.md`, `docs/security.md`, `docs/protocol.md`, `docs/test-plan.md`
- `.github/workflows/ci.yml`, `.github/dependabot.yml`

## Commits
- `76ce7d7` — `Initial commit`
- `6e60f6f` — `chore: bootstrap NfcPcUnlock phase 0`
- `4859e0d` — `build: add reproducible workspace lockfile`
- `48fd173` — `docs: record successful phase 0 CI validation` (records the successful CI run and final Phase 0 status).

## Tests
- GitHub Actions run `47583060120`: **success**.
- Passed: `cargo fmt --all -- --check`, `cargo check --workspace --locked`, `cargo test --workspace --locked`, and `cargo clippy --workspace --all-targets --locked -- -D warnings`.
- Repository visibility and default branch confirmed via GitHub.
- Local clone has not been tested from the user's machine.

## Known risks / open questions
- Phase 1 must prove the precise Windows Credential Provider serialization and handoff contract against Microsoft's official SampleCredentialProvider before the wider system is built.
- Password is necessarily plaintext transiently inside the trusted Windows sign-in path during a successful authentication; the guarantee is protection from PC-only or phone-only offline recovery, not a fully compromised live endpoint.
- NDEF URI dispatch and Android biometric key invalidation behavior must be verified against supported Android versions in Phase 4.
- The credential account type and Windows serialization details must be pinned down during Phase 1.

## Next action
User clones the private repository and validates Phase 0. Do not start Phase 1 without explicit OK.
