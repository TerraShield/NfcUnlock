# Test plan

## Phase 0
- Confirm repository is private and default branch is `main`.
- Clone the repository from GitHub.
- Run workspace formatting, check, tests, and Clippy.
- Confirm GitHub Actions runs on push and pull request.
- Inspect repository history and ensure no generated secret/certificate files are tracked.

## Phase 1 — VM-only Credential Provider proof

- Read `docs/recovery.md` before building or registering.
- Use a disposable Windows 11 VM; take and verify a VirtualBox snapshot.
- Confirm a separate local administrator recovery account.
- Create a dedicated local test account with a disposable password.
- Build x64 with `scripts/build-credential-provider.ps1` (Visual Studio 2022, Desktop development with C++).
- Resolve all compiler/linker warnings and errors before registration.
- Register only with `scripts/register-credential-provider.ps1`, passing the built DLL path.
- Confirm the NfcPcUnlock tile appears when the dedicated `NfcTest` account is selected, even when other accounts are also listed.
- Confirm the provider enumerates a tile for each account returned by `ICredentialProviderUserArray`, not only the first account.
- Submit the disposable password and confirm Windows accepts the standard credential serialization.
- Confirm the built-in password provider remains available and can sign in.
- If available, test PIN/Windows Hello fallback without changing their registration.
- Unregister with `scripts/unregister-credential-provider.ps1`.
- Reboot and confirm built-in sign-in works.
- Restore the snapshot if LogonUI becomes unstable or recovery is uncertain.
- Never perform these tests on the primary PC.

## Later phases
Detailed positive, negative, replay, timeout, offline-startup, biometric failure, pairing, and recovery scenarios are added alongside their implementations.
