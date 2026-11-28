# fetch-limine.ps1 - Fetch and pin the Limine bootloader binaries + protocol header.
#
# Pinned dependency:
#   Limine release : v12.11.2
#   Binary archive : limine-binary.zip (SHA256 verified)
#   Protocol header: limine-protocol @ 877c2d4c50e170575f8b8e7fbf7b8fa89b1dc157
#
# Run once before building the ISO:  powershell -File scripts/fetch-limine.ps1

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

$limineVer   = '12.11.2'
$binUrl      = "https://github.com/Limine-Bootloader/Limine/releases/download/v$limineVer/limine-binary.zip"
$binSha      = 'e8f6151a260bc0ded114f2425f4aaa21bf6d0085f8c39fb432a5b0713c9e8111'

$protoCommit = '877c2d4c50e170575f8b8e7fbf7b8fa89b1dc157'
$hdrUrl      = "https://raw.githubusercontent.com/limine-bootloader/limine-protocol/$protoCommit/include/limine.h"
$hdrSha      = 'bd2fa78d45353725952d7f9bd1fec17e3e19e4721af95f961d4d6b9285a1ffeb'

$root = Split-Path -Parent $PSScriptRoot
$tp   = Join-Path $root 'third_party\limine'
New-Item -ItemType Directory -Force -Path $tp | Out-Null

# --- Binary release ---
$zip = Join-Path $tp "limine-binary-$limineVer.zip"
if (-not (Test-Path $zip)) {
    Write-Output "Downloading $binUrl"
    Invoke-WebRequest -Uri $binUrl -OutFile $zip -UseBasicParsing
}
$sha = (Get-FileHash -Algorithm SHA256 -Path $zip).Hash.ToLower()
if ($sha -ne $binSha) { throw "limine-binary.zip SHA256 mismatch: expected $binSha got $sha" }
Write-Output "limine-binary.zip SHA256 OK"

$binDir = Join-Path $tp 'limine-binary'
if (Test-Path $binDir) { Remove-Item -Recurse -Force $binDir }
Expand-Archive -Path $zip -DestinationPath $tp -Force
Write-Output "Extracted Limine binaries to $binDir"

# --- Protocol header ---
$hdr = Join-Path $tp 'limine.h'
Write-Output "Downloading $hdrUrl"
Invoke-WebRequest -Uri $hdrUrl -OutFile $hdr -UseBasicParsing
$hsha = (Get-FileHash -Algorithm SHA256 -Path $hdr).Hash.ToLower()
if ($hsha -ne $hdrSha) { throw "limine.h SHA256 mismatch: expected $hdrSha got $hsha" }
Write-Output "limine.h SHA256 OK"

$verTxt = @"
Limine bootloader (pinned)
Release        : v$limineVer
Binary archive : $binUrl
Binary SHA256  : $binSha
Protocol header: $hdrUrl
Header commit  : $protoCommit
Header SHA256  : $hdrSha
"@
Set-Content -Path (Join-Path $tp 'VERSION.txt') -Value $verTxt -Encoding ASCII
Write-Output "Wrote $tp\VERSION.txt"
