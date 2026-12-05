# Test plan

## Phase 0
- Confirm repository is private and default branch is `main`.
- Clone the repository from GitHub.
- Run workspace formatting, check, tests, and Clippy.
- Confirm GitHub Actions runs on push and pull request.
- Inspect repository history and ensure no generated secret/certificate files are tracked.

## Phase 1 — VM-only Credential Provider proof
- Create a Windows 11 VM and take a snapshot before registering the provider.
- Create a dedicated local test account with a disposable password.
- Build and register the minimal provider only in the VM.
- Confirm the provider tile appears alongside standard Windows providers.
- Confirm the test credential serializes and Windows accepts it.
- Confirm built-in password/PIN/Windows Hello paths remain usable.
- Unregister the provider and restore the snapshot.
- Never perform these tests on the primary PC.

## Later phases
Detailed positive, negative, replay, timeout, offline-startup, biometric failure, pairing, and recovery scenarios are added alongside their implementations.
