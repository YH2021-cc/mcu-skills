param(
    [ValidateSet("v8", "v9")] [string]$Version = "v8",
    [Parameter(Mandatory = $true)] [string]$LvglRoot,
    [string]$ConfDir = "",
    [string]$Compiler = "gcc"
)

$ErrorActionPreference = "Stop"

$skillRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$kit = Join-Path $skillRoot "assets\ui_kit\$Version"
$testSource = Join-Path $PSScriptRoot "host_$Version.c"
$lvgl = (Resolve-Path -LiteralPath $LvglRoot).Path
$conf = if ([string]::IsNullOrWhiteSpace($ConfDir)) { $lvgl } else { (Resolve-Path -LiteralPath $ConfDir).Path }
$buildDir = Join-Path $PSScriptRoot "build"
$rsp = Join-Path $buildDir "$Version.rsp"
$exe = Join-Path $buildDir "host_$Version.exe"
$assets = Join-Path $skillRoot "assets"

foreach ($p in @($kit, $testSource, (Join-Path $lvgl "src"))) {
    if (-not (Test-Path -LiteralPath $p)) {
        Write-Error "Missing required path: $p"
        exit 2
    }
}

New-Item -ItemType Directory -Path $buildDir -Force | Out-Null
$sources = @()
$sources += Get-ChildItem (Join-Path $lvgl "src") -Recurse -Filter *.c | ForEach-Object { $_.FullName }
$sources += Get-ChildItem $kit -Filter *.c | ForEach-Object { $_.FullName }
$sources += $testSource
$sources | ForEach-Object { $_ -replace '\\', '/' } | Set-Content -LiteralPath $rsp -Encoding ASCII

$args = @(
    "-std=c99", "-O0", "-DLV_CONF_INCLUDE_SIMPLE",
    "-I$lvgl", "-I$(Join-Path $lvgl 'src')", "-I$(Join-Path $lvgl 'include')",
    "-I$conf", "-I$kit", "-I$assets", "-I$PSScriptRoot",
    "@$rsp", "-o", $exe, "-lm"
)
& $Compiler @args
if ($LASTEXITCODE -ne 0) {
    Write-Error "UI kit host build failed"
    exit $LASTEXITCODE
}

& $exe
if ($LASTEXITCODE -ne 0) {
    Write-Error "UI kit host test failed"
    exit $LASTEXITCODE
}

Write-Host "UI kit host test: OK ($Version)"
exit 0
