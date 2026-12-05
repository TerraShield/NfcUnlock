# Recovery procedure — Credential Provider experiments

> **Scope:** disposable Windows 11 virtual machine only. Never register this provider on the primary Windows installation.

## Before every experiment

1. Shut down the Windows 11 VM cleanly.
2. Create a named VirtualBox snapshot, for example `before-nfcpcunlock-provider`.
3. Confirm that a separate local test account exists and that its password is disposable.
4. Keep a second administrator account available for recovery.
5. Keep the provider unregistered until the build and registration scripts have been reviewed.

## If LogonUI becomes unstable or sign-in is unavailable

1. Do not repeat registration or attempt to repair the provider from the locked session.
2. Restore the last known-good VirtualBox snapshot. This is the preferred recovery path.
3. If snapshot restoration is unavailable, boot the VM into Windows Recovery Environment and enter Safe Mode.
4. Sign in with the separate local administrator account.
5. Run the project's provider-unregistration script from an elevated terminal, if Windows loads sufficiently to do so.
6. Reboot and verify that the built-in password/PIN sign-in providers are available.
7. If Safe Mode or sign-in remains unavailable, use Windows Recovery Environment to restore the VM backup or reinstall the disposable VM.

## Unregistration

The unregistration script must:
- remove only the NfcPcUnlock test provider's CLSID registration;
- never modify or disable Microsoft credential providers;
- be idempotent (safe to run more than once);
- require an elevated terminal;
- print the exact registry key it removes;
- not delete unrelated files or credentials.

The provider must be unregistered before deleting its DLL.

## Hard safety rules

- No registration, DLL deployment, or Credential Provider testing on the host's primary Windows installation.
- No use of a personal Windows account or its password in the prototype.
- No production password, private key, certificate, or pairing secret in source control.
- Keep the VM snapshot until the test provider is fully unregistered and the VM has rebooted successfully.
- If the provider causes a sign-in regression, restore the snapshot; do not improvise registry edits on the primary machine.

## Phase 1 acceptance boundary

Phase 1 is not complete until the provider has been tested in the disposable VM, the provider tile is visible, the test account can authenticate through the documented serialization path, built-in sign-in remains available, and unregistration/recovery has been verified.
