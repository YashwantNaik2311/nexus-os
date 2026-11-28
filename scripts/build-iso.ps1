# build-iso.ps1 - Reproducible NEXUS OS bootable ISO generation (Limine v12.11.2).
#
# Produces a hybrid BIOS/UEFI ISO using the official Limine procedure:
#   1. stage iso_root/{boot,EFI/BOOT}
#   2. xorriso -as mkisofs ... --efi-boot ... -efi-boot-part --efi-boot-image
#   3. limine bios-install <iso>
#
# xorriso and limine are invoked from the working directory with relative paths
# so that spaces in the project path never reach their argument lists.

param(
    [Parameter(Mandatory=$true)][string]$ProjectRoot,
    [Parameter(Mandatory=$true)][string]$KernelElf,
    [Parameter(Mandatory=$true)][string]$WorkDir,
    [Parameter(Mandatory=$true)][string]$LimineDir,
    [Parameter(Mandatory=$true)][string]$LimineTool,
    [Parameter(Mandatory=$true)][string]$Xorriso,
    [string]$Version = '0.1.0'
)

$ErrorActionPreference = 'Stop'

function Assert-File($path, $what) {
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        throw "$what not found: $path"
    }
}

Assert-File $KernelElf  'Kernel ELF'
Assert-File $LimineTool 'Limine host tool'
Assert-File $Xorriso    'xorriso'

$limineFiles = @('limine-bios.sys', 'limine-bios-cd.bin', 'limine-uefi-cd.bin', 'BOOTX64.EFI', 'BOOTIA32.EFI')
foreach ($f in $limineFiles) {
    Assert-File (Join-Path $LimineDir $f) "Limine file '$f'"
}

$confSrc = Join-Path $ProjectRoot 'limine.conf'
Assert-File $confSrc 'limine.conf'

# --- Stage the ISO tree ------------------------------------------------------
$isoRoot   = Join-Path $WorkDir 'iso_root'
if (Test-Path -LiteralPath $isoRoot) { Remove-Item -LiteralPath $isoRoot -Recurse -Force }

$bootDir      = Join-Path $isoRoot 'boot'
$limineIsoDir = Join-Path $bootDir 'limine'
$efiBootDir   = Join-Path $isoRoot 'EFI\BOOT'
New-Item -ItemType Directory -Force -Path $bootDir, $limineIsoDir, $efiBootDir | Out-Null

Copy-Item -LiteralPath $KernelElf -Destination (Join-Path $bootDir 'nexus-kernel.elf64') -Force
Copy-Item -LiteralPath $confSrc   -Destination (Join-Path $limineIsoDir 'limine.conf') -Force

foreach ($f in @('limine-bios.sys', 'limine-bios-cd.bin', 'limine-uefi-cd.bin')) {
    Copy-Item -LiteralPath (Join-Path $LimineDir $f) -Destination (Join-Path $limineIsoDir $f) -Force
}
foreach ($f in @('BOOTX64.EFI', 'BOOTIA32.EFI')) {
    Copy-Item -LiteralPath (Join-Path $LimineDir $f) -Destination (Join-Path $efiBootDir $f) -Force
}

# --- Build the ISO -----------------------------------------------------------
$isoName = "nexus-os-v$Version.iso"
$isoPath = Join-Path $WorkDir $isoName
if (Test-Path -LiteralPath $isoPath) { Remove-Item -LiteralPath $isoPath -Force }

$prevCwd = [Environment]::CurrentDirectory
Set-Location -LiteralPath $WorkDir
[Environment]::CurrentDirectory = (Get-Location).Path
try {
    $xorrisoArgs = @(
        '-as', 'mkisofs', '-R', '-r', '-J',
        '-b', 'boot/limine/limine-bios-cd.bin',
        '-no-emul-boot', '-boot-load-size', '4', '-boot-info-table',
        '-hfsplus', '-apm-block-size', '2048',
        '--efi-boot', 'boot/limine/limine-uefi-cd.bin',
        '-efi-boot-part', '--efi-boot-image', '--protective-msdos-label',
        'iso_root', '-o', $isoName
    )
    Write-Output ("Running: xorriso " + ($xorrisoArgs -join ' '))
    & $Xorriso @xorrisoArgs
    if ($LASTEXITCODE -ne 0) { throw "xorriso failed (exit $LASTEXITCODE)" }

    Write-Output "Running: limine bios-install $isoName"
    & $LimineTool 'bios-install' $isoName
    if ($LASTEXITCODE -ne 0) { throw "limine bios-install failed (exit $LASTEXITCODE)" }
}
finally {
    Set-Location -LiteralPath $prevCwd
    [Environment]::CurrentDirectory = $prevCwd
}

if (-not (Test-Path -LiteralPath $isoPath -PathType Leaf)) {
    throw "ISO was not produced: $isoPath"
}
$size = (Get-Item -LiteralPath $isoPath).Length
Write-Output ("ISO produced: $isoPath ($size bytes)")
