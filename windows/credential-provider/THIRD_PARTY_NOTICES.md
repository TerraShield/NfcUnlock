# Third-party notices

The C++ Credential Provider prototype is adapted from Microsoft's
[Windows-classic-samples — Samples/CredentialProvider/cpp](https://github.com/microsoft/Windows-classic-samples/tree/main/Samples/CredentialProvider/cpp).

Copyright © Microsoft Corporation. The upstream repository is distributed
under the MIT License; a copy is included in `LICENSE-MIT.txt`. The upstream
source files retain their Microsoft copyright and warranty notices.

The sample demonstrates the Windows Credential Provider v2 COM interfaces
and the local-account Kerberos interactive logon serialization path.

This project changes the provider CLSID and display strings, reduces the tile
to a password field and submit button, generates a small tile bitmap at runtime,
and updates the Visual C++ platform toolset to v143. The sample is provided
"AS IS" without warranty.
