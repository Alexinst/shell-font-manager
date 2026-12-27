# Requires PowerShell 7.3+ and a local Windhawk installation.
#Requires -Version 7.3
param(
    [string]$WindhawkRoot = (Join-Path $env:ProgramFiles 'Windhawk'),
    [switch]$Test
)

$ErrorActionPreference = 'Stop'
$PSNativeCommandArgumentPassing = 'Standard'
$ini = Get-Content -LiteralPath (Join-Path $WindhawkRoot 'windhawk.ini') -Raw

function Resolve-WindhawkDirectory([string]$Key) {
    if ($ini -notmatch "(?im)^$Key\s*=\s*(.+)$") { throw "Missing $Key in windhawk.ini" }
    $path = [Environment]::ExpandEnvironmentVariables($Matches[1].Trim())
    return [IO.Path]::GetFullPath($path, $WindhawkRoot)
}

$compiler = Resolve-WindhawkDirectory 'CompilerPath'
$engine = Resolve-WindhawkDirectory 'EnginePath'
$clang = Join-Path $compiler 'bin/clang++.exe'
$source = Join-Path $PSScriptRoot 'shell-font-manager.wh.cpp'
$metadata = Get-Content -LiteralPath $source -Raw
if ($metadata -notmatch '(?m)^// @id +([a-z0-9-]+)\s*$') { throw 'Missing module ID' }
$id = $Matches[1]
if ($metadata -notmatch '(?m)^// @version +([\d.]+)\s*$') { throw 'Missing module version' }
$version = $Matches[1]
$output = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Path $output -Force | Out-Null

# Use the compiler's own Windows SDK flags. Only tests use the editor API stubs.
$flags = Get-Content -LiteralPath (Join-Path $compiler 'compile_flags.txt')
$common = $flags | Where-Object { $_ -notin '-DWH_EDITING', '-target' -and $_ -notmatch '-w64-mingw32$' }
$libraries = @('-lgdi32', '-luxtheme', '-ldwrite')
foreach ($bits in '64', '32') {
    $arch = if ($bits -eq '64') { 'x86_64' } else { 'i686' }
    $lib = Join-Path $engine "$bits/windhawk.lib"
    $dll = Join-Path $output "$id-$bits.dll"
    & $clang -O2 -shared "-DWH_MOD_ID=L`"$id`"" "-DWH_MOD_VERSION=L`"$version`"" $lib @common $source -target "$arch-w64-mingw32" '-Wl,--export-all-symbols' -o $dll @libraries
    if ($LASTEXITCODE -ne 0) { throw "Build failed for $arch" }
    Write-Output "PASS $id $version ($arch)"
}

if ($Test) {
    $exe = Join-Path $output 'verify.exe'
    & $clang @flags -O1 (Join-Path $PSScriptRoot 'tests/verify.cpp') -o $exe @libraries
    if ($LASTEXITCODE -ne 0) { throw 'Test compilation failed' }
    # Windhawk links its C++ runtime under .whl aliases. Keep those local to the test.
    foreach ($lib in 'libc++', 'libunwind') {
        Copy-Item -LiteralPath (Join-Path $compiler "x86_64-w64-mingw32/bin/$lib.dll") -Destination (Join-Path $output "$lib.whl")
    }
    & $exe
    if ($LASTEXITCODE -ne 0) { throw "Test failure ($LASTEXITCODE)" }
}
