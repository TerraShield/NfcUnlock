# Scripts

Repository automation and safe local-development scripts.

## Phase 1 — Windows Credential Provider

Run only inside the disposable Windows 11 VM:

- `build-credential-provider.ps1`: builds the x64 DLL with Visual Studio 2022/MSVC v143.
- `register-credential-provider.ps1`: registers only the NfcPcUnlock test CLSID; requires elevation and an explicit DLL path.
- `unregister-credential-provider.ps1`: removes only the NfcPcUnlock test CLSID keys; safe to run repeatedly.

Read `docs/recovery.md` and `windows/credential-provider/README.md` before registration. Never run registration on the host's primary Windows installation.
