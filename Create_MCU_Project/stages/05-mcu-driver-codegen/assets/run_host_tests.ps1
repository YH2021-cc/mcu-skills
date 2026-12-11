# Host 测试一键脚本（不依赖 Makefile / Keil）
# 用法：把本文件放到 tests/host/run_host_tests.ps1，按项目补充 $support 源文件。
$ErrorActionPreference = "Stop"

$root = Resolve-Path (Join-Path $PSScriptRoot "../..")
$build = Join-Path $root "build/host"
New-Item -ItemType Directory -Force $build | Out-Null

$gcc = "gcc"
if (-not (Get-Command $gcc -ErrorAction SilentlyContinue)) {
    throw "未找到 gcc，请先安装 MinGW/GCC 或修改 `$gcc 路径"
}

# 被测模块的支撑源文件（按项目补充，例如：）
# $support = @(
#     (Join-Path $root "App/app_example.c"),
#     (Join-Path $root "tests/host/hal_stub/hal_stub.c")
# )
$support = @()

$include = @(
    "-I$(Join-Path $root 'tests/host/hal_stub')",
    "-I$(Join-Path $root 'tests/host/fake')",
    "-I$(Join-Path $root 'BSP')",
    "-I$(Join-Path $root 'App')",
    "-I$(Join-Path $root 'Components')"
)

$tests = Get-ChildItem (Join-Path $PSScriptRoot "test_*.c")
if ($tests.Count -eq 0) {
    Write-Host "没有找到 tests/host/test_*.c"
    exit 1
}

$fail = 0
foreach ($t in $tests) {
    $exe = Join-Path $build ($t.BaseName + ".exe")
    Write-Host "== build $($t.Name)"
    & $gcc -std=c11 -Wall -Wextra @include $t.FullName @support -o $exe
    if ($LASTEXITCODE -ne 0) {
        $fail = 1
        continue
    }
    Write-Host "== run $($t.Name)"
    & $exe
    if ($LASTEXITCODE -ne 0) {
        $fail = 1
    }
}

if ($fail -ne 0) {
    Write-Host "HOST TESTS FAILED" -ForegroundColor Red
    exit 1
}
Write-Host "HOST TESTS PASSED" -ForegroundColor Green
