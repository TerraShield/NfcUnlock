# NfcPcUnlock — Credential Provider prototype (Phase 1)

**VM only. Do not register this DLL on the host's primary Windows installation.**

## Scope

This is a test-only adaptation of Microsoft's Windows-classic-samples
`Samples/CredentialProvider/cpp`. It retains the official Credential Provider
v2 COM interfaces, user enumeration, and serialization helpers. The project
uses a unique NfcPcUnlock CLSID and display label. The tile is reduced to a
password field and submit button for the currently selected Windows user.

For local accounts, `GetSerialization` uses the sample's
`KERB_INTERACTIVE_UNLOCK_LOGON` packing and Negotiate authentication package
lookup. Microsoft explicitly avoids `CredPackAuthenticationBuffer` for the
local-account unlock path because its message type is not documented for that
scenario. No custom LSA package or simulated keystrokes are used.

## Build

Requirements: Windows 11 VM, Visual Studio 2022, workload **Desktop development
with C++**, Windows 10/11 SDK, and x64 MSBuild.

From the repository root in PowerShell:

```powershell
.\scripts\build-credential-provider.ps1
```

Expected output:
`windows\credential-provider\x64\Release\NfcPcUnlockCredentialProvider.dll`.

## VM-only registration

1. Take a VirtualBox snapshot before registration.
2. Ensure a separate local administrator account can recover the VM.
3. Create a disposable local test account with a disposable password.
4. Build the x64 DLL.
5. In an elevated PowerShell session inside the VM:

```powershell
.\scripts\register-credential-provider.ps1 -DllPath .\windows\credential-provider\x64\Release\NfcPcUnlockCredentialProvider.dll
```

6. Lock or reboot the VM and confirm the NfcPcUnlock tile appears beside the
   built-in providers for the test account.
7. Enter the disposable test account password. Confirm Windows accepts it.
8. Test the built-in password/PIN providers independently.

## Unregister

From elevated PowerShell inside the VM:

```powershell
.\scripts\unregister-credential-provider.ps1
Restart-Computer
```

Verify built-in sign-in after reboot. Keep the snapshot until that verification
passes. If LogonUI becomes unstable, restore the snapshot rather than editing
registry keys manually.

## Current limitations

- No Rust service, named pipe, challenge, NFC, biometric, or phone integration.
- The prototype collects a password interactively; it proves only the Windows
  Credential Provider serialization boundary.
- The implementation is derived from Microsoft's sample; see
  `THIRD_PARTY_NOTICES.md`.
- This branch has not been built or executed in a Windows VM yet. Phase 1 is
  **not complete** until the manual acceptance checklist in `docs/test-plan.md`
  passes.

See `docs/recovery.md` before registration.
