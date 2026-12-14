# 分层边界扫描：App/Driver/Middleware/Common 不应出现 HAL/引脚/句柄
# 用法：把本脚本放工程根目录或 scripts/；按项目调整 $dirs
$ErrorActionPreference = "Stop"

$root = Resolve-Path $PSScriptRoot
if (-not (Test-Path (Join-Path $root "App"))) {
    $root = Resolve-Path (Join-Path $root "..")
}
$dirs = @("App", "Driver", "Middleware", "Common")
$pattern = "HAL_|GPIO_PIN_|GPIO_TypeDef|huart"

$violations = @()
foreach ($d in $dirs) {
    $path = Join-Path $root $d
    if (-not (Test-Path $path)) { continue }
    $found = Get-ChildItem $path -Recurse -File -Include *.c, *.h |
        Select-String -Pattern $pattern -ErrorAction SilentlyContinue
    if ($found) { $violations += $found }
}

if ($violations.Count -gt 0) {
    $violations | ForEach-Object { "{0}:{1}: {2}" -f $_.Path, $_.LineNumber, $_.Line.Trim() }
    Write-Host "LAYER CHECK FAILED" -ForegroundColor Red
    exit 1
}

Write-Host "LAYER CHECK PASSED (App/Driver/Middleware/Common clean)" -ForegroundColor Green
