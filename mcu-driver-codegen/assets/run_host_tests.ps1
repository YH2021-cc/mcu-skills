param(
    [string]$Root = ".",
    [string]$Compiler = "gcc"
)

$ErrorActionPreference = "Stop"
$rootPath = (Resolve-Path -LiteralPath $Root).Path
$buildDir = Join-Path $rootPath "build/host"
New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

$sources = @(
    (Join-Path $rootPath "common/err.c"),
    (Join-Path $rootPath "middleware/mw_fsm.c"),
    (Join-Path $rootPath "tests/test_template.c")
)

foreach ($s in $sources) {
    if (-not (Test-Path -LiteralPath $s)) {
        Write-Error "Missing test source: $s"
        exit 2
    }
}

$exe = Join-Path $buildDir "test_fsm.exe"
$compilerArgs = @(
    "-std=c99", "-Wall", "-Wextra", "-Werror",
    "-I$(Join-Path $rootPath 'common')",
    "-I$(Join-Path $rootPath 'middleware')"
) + $sources + @("-o", $exe)

& $Compiler @compilerArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

& $exe
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}
Write-Host "run_host_tests: OK"
exit 0
