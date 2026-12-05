$ErrorActionPreference = "Stop"
$project = Join-Path $PSScriptRoot "..\windows\credential-provider\NfcPcUnlockCredentialProvider.vcxproj"
$project = [IO.Path]::GetFullPath($project)
if (-not (Test-Path $project)) { throw "Project not found: $project" }

$vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
if (-not (Test-Path $vswhere)) { throw "Visual Studio Installer / vswhere.exe not found. Install Visual Studio 2022 with Desktop development with C++." }
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe | Select-Object -First 1
if (-not $msbuild -or -not (Test-Path $msbuild)) { throw "MSBuild not found." }

& $msbuild $project /m /t:Build /p:Configuration=Release /p:Platform=x64 /p:WarningLevel=Level4
if ($LASTEXITCODE -ne 0) { throw "Credential Provider build failed (exit $LASTEXITCODE)." }
Write-Host "Build succeeded. Locate NfcPcUnlockCredentialProvider.dll under windows\credential-provider\x64\Release."