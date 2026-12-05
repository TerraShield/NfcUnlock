[CmdletBinding(SupportsShouldProcess = $true)]
param()
$ErrorActionPreference = "Stop"
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { throw "Run from an elevated PowerShell session inside the disposable VM." }
if (-not [Environment]::Is64BitProcess) { throw "Run this script from 64-bit PowerShell to target the x64 registry view." }

$clsid = "{D4B2C7F1-9E31-4A86-9C52-6E1A0B7D3F40}"
$providerKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion\Authentication\Credential Providers\$clsid"
$comKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\CLSID\$clsid"
foreach ($key in @($providerKey, $comKey)) {
    if (Test-Path $key) {
        if ($PSCmdlet.ShouldProcess($key, "Remove NfcPcUnlock prototype registration")) {
            Remove-Item -LiteralPath $key -Recurse -Force
            Write-Host "Removed $key"
        }
    } else {
        Write-Host "Already absent: $key"
    }
}
Write-Warning "Reboot the VM and verify that the built-in sign-in methods remain available before deleting the DLL."
}