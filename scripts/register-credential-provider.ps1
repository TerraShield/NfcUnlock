[CmdletBinding(SupportsShouldProcess = $true)]
param(
    [Parameter(Mandatory = $true)]
    [ValidateScript({ Test-Path -LiteralPath $_ -PathType Leaf })]
    [string]$DllPath
)
$ErrorActionPreference = "Stop"
$identity = [Security.Principal.WindowsIdentity]::GetCurrent()
$principal = [Security.Principal.WindowsPrincipal]::new($identity)
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) { throw "Run from an elevated PowerShell session inside the disposable VM." }
if (-not [Environment]::Is64BitOperatingSystem) { throw "This prototype is built for x64 Windows only." }
if (-not [Environment]::Is64BitProcess) { throw "Run this script from 64-bit PowerShell to avoid registry redirection." }

$clsid = "{D4B2C7F1-9E31-4A86-9C52-6E1A0B7D3F40}"
$dll = [IO.Path]::GetFullPath($DllPath)
$providerKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows\CurrentVersion\Authentication\Credential Providers\$clsid"
$comKey = "Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Classes\CLSID\$clsid"
if (Test-Path $providerKey) { throw "Provider key already exists. Unregister the prototype first." }
if (Test-Path $comKey) { throw "COM CLSID already exists. Refusing to overwrite an existing registration." }

if ($PSCmdlet.ShouldProcess($clsid, "Register NfcPcUnlock test Credential Provider")) {
    New-Item -Path $providerKey -Force | Out-Null
    Set-Item -Path $providerKey -Value "NfcPcUnlock test prototype"
    New-Item -Path $comKey -Force | Out-Null
    Set-Item -Path $comKey -Value "NfcPcUnlock Credential Provider"
    New-Item -Path "$comKey\InprocServer32" -Force | Out-Null
    Set-Item -Path "$comKey\InprocServer32" -Value $dll
    New-ItemProperty -Path "$comKey\InprocServer32" -Name ThreadingModel -Value Apartment -PropertyType String -Force | Out-Null
    Write-Host "Registered only NfcPcUnlock CLSID $clsid. Built-in providers were not modified."
    Write-Warning "VM ONLY. Keep the pre-registration snapshot until unregistration and reboot are verified."
}