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
function Get-ModField([string]$Name) {
    if ($metadata -notmatch "(?m)^// @$Name[ \t]+([^\r\n]+)") {
        throw "Missing @$Name in $source"
    }
    return $Matches[1].Trim()
}

$id = Get-ModField 'id'
$version = Get-ModField 'version'
$libraries = (Get-ModField 'compilerOptions') -split '\s+'
if ($id -notmatch '^[a-z0-9-]+$' -or $version -notmatch '^\d+(\.\d+)+$') {
    throw 'Invalid module ID or version'
}
if ($libraries -notmatch '^-l[a-zA-Z0-9_+-]+$') {
    throw 'Expected only -l library flags in @compilerOptions'
}

$output = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Path $output -Force | Out-Null

# Use the compiler's own Windows SDK flags. Only tests use the editor API stubs.
$flags = Get-Content -LiteralPath (Join-Path $compiler 'compile_flags.txt')
$common = $flags | Where-Object { $_ -notin '-DWH_EDITING', '-target' -and $_ -notmatch '-w64-mingw32$' }
$warnings = @('-Wall', '-Wextra', '-Wpedantic')
$defines = @(('-DWH_MOD_ID=L"{0}"' -f $id), ('-DWH_MOD_VERSION=L"{0}"' -f $version))

foreach ($bits in '64', '32') {
    $arch = if ($bits -eq '64') { 'x86_64' } else { 'i686' }
    $lib = Join-Path $engine "$bits/windhawk.lib"
    $dll = Join-Path $output "$id-$bits.dll"
    & $clang @common @warnings @defines -target "$arch-w64-mingw32" -O2 -shared `
        '-Wl,--export-all-symbols' $source -x none $lib -o $dll @libraries
    if ($LASTEXITCODE -ne 0) { throw "Build failed for $arch" }
    Write-Output "PASS $id $version ($arch)"
}

if ($Test) {
    $exe = Join-Path $output 'verify.exe'
    & $clang @flags @warnings -O1 (Join-Path $PSScriptRoot 'tests/verify.cpp') -o $exe @libraries
    if ($LASTEXITCODE -ne 0) { throw 'Test compilation failed' }
    # Windhawk links its C++ runtime under .whl aliases. Keep those local to the test.
    foreach ($lib in 'libc++', 'libunwind') {
        Copy-Item -LiteralPath (Join-Path $compiler "x86_64-w64-mingw32/bin/$lib.dll") -Destination (Join-Path $output "$lib.whl")
    }
    & $exe
    if ($LASTEXITCODE -ne 0) { throw "Test failure ($LASTEXITCODE)" }
}
