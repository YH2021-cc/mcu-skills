param(
    [string]$Root = "."
)

$ErrorActionPreference = "Stop"
$rootPath = (Resolve-Path -LiteralPath $Root).Path
$failures = New-Object System.Collections.Generic.List[string]
$warnings = New-Object System.Collections.Generic.List[string]

function Add-Failure {
    param([string]$File, [int]$Line, [string]$Message)
    $script:failures.Add(("{0}:{1}: {2}" -f $File, $Line, $Message)) | Out-Null
}

function Get-SourceFiles {
    param([string]$Dir)
    if (-not (Test-Path -LiteralPath $Dir)) { return @() }
    return Get-ChildItem -LiteralPath $Dir -Recurse -File |
        Where-Object { $_.Extension -in @(".c", ".h", ".cpp", ".hpp") }
}

function Test-LayerPatterns {
    param(
        [string]$Name,
        [string[]]$Patterns,
        [string]$Message
    )
    $dir = Join-Path $rootPath $Name
    foreach ($file in (Get-SourceFiles $dir)) {
        $lineNo = 0
        foreach ($line in (Get-Content -LiteralPath $file.FullName)) {
            $lineNo++
            $trim = $line.TrimStart()
            if ($trim.StartsWith("//") -or $trim.StartsWith("/*") -or $trim.StartsWith("*")) {
                continue
            }
            foreach ($pattern in $Patterns) {
                if ($line -match $pattern) {
                    Add-Failure $file.FullName $lineNo ("{0} (pattern: {1})" -f $Message, $pattern)
                }
            }
        }
    }
}

# 1. app: no vendor HAL/register/type details.
Test-LayerPatterns -Name "app" -Patterns @(
    "\bHAL_",
    "\bGPIO_PIN_",
    "\bGPIO[ABCDEFGH]\b",
    "_HandleTypeDef\b",
    "\bGPIO_TypeDef\b",
    "\bRCC_"
) -Message "app 不得出现 HAL/寄存器/厂商句柄"

# 2. drivers: no pins/registers/vendor handles; BSP IDs only.
Test-LayerPatterns -Name "drivers" -Patterns @(
    "\bHAL_",
    "\bGPIO_PIN_",
    "\bGPIO[ABCDEFGH]\b",
    "\bGPIO_TypeDef\b",
    "_HandleTypeDef\b",
    "bsp_pin_map\.h"
) -Message "drivers 不得出现引脚/寄存器/HAL/具体芯片句柄"

# 3. middleware: hardware independent, no upper-layer dependency.
Test-LayerPatterns -Name "middleware" -Patterns @(
    '#\s*include\s*[<"](?:\.\./)?(?:bsp|drivers|app|ui)/',
    '#\s*include\s*[<"].*(?:HAL_|stm32f[0-9]|stm32h[0-9]|gd32|nrf)'
) -Message "middleware 不得依赖 bsp/drivers/app/ui 或厂商头文件"

# 4. ui: no hardware/register access; LVGL source belongs in middleware/lvgl.
Test-LayerPatterns -Name "ui" -Patterns @(
    "\bHAL_",
    "\bGPIO_PIN_",
    "\bGPIO[ABCDEFGH]\b",
    "_HandleTypeDef\b",
    "\bGPIO_TypeDef\b",
    '#\s*include\s*[<"](?:\.\./)?(?:bsp|drivers)/'
) -Message "ui 不得直接访问 HAL/寄存器/BSP/驱动"

# 5. bsp: resource/board level only, no app/ui/middleware dependency.
Test-LayerPatterns -Name "bsp" -Patterns @(
    '#\s*include\s*[<"](?:\.\./)?(?:app|ui|middleware)/'
) -Message "bsp 不得依赖 app/ui/middleware"

# 6. common: no dependencies on project layers; no HAL/register.
Test-LayerPatterns -Name "common" -Patterns @(
    '#\s*include\s*[<"](?:\.\./)?(?:app|middleware|drivers|bsp|third_party|ui)/',
    "\bHAL_",
    "\bGPIO_PIN_",
    "_HandleTypeDef\b"
) -Message "common 不得依赖上层或硬件"

# 7. Project: CMake and MDK-ARM must not both provide a build.
$cmakeList = Join-Path $rootPath "Project/CMake/CMakeLists.txt"
$mdkDir = Join-Path $rootPath "Project/MDK-ARM"
$mdkFiles = @(Get-ChildItem -LiteralPath $mdkDir -Recurse -File -ErrorAction SilentlyContinue)
if ((Test-Path -LiteralPath $cmakeList) -and ($mdkFiles.Count -gt 0)) {
    Add-Failure "Project" 0 "Project/CMake 与 Project/MDK-ARM 同时存在内容，只能保留一种构建"
}

# 8. Optional third_party manifest check: third_party/MANIFEST.sha256
$manifest = Join-Path $rootPath "third_party/MANIFEST.sha256"
if (Test-Path -LiteralPath $manifest) {
    $manifestDir = Split-Path -Parent $manifest
    foreach ($line in (Get-Content -LiteralPath $manifest)) {
        $trim = $line.Trim()
        if (($trim.Length -eq 0) -or $trim.StartsWith("#")) { continue }
        $parts = $trim -split "\s+", 2
        if ($parts.Count -ne 2) {
            Add-Failure $manifest 0 "MANIFEST.sha256 行格式应为: <sha256> <third_party 相对路径>"
            continue
        }
        $expected = $parts[0].ToLowerInvariant()
        $rel = $parts[1]
        $target = Join-Path $manifestDir $rel
        if (-not (Test-Path -LiteralPath $target)) {
            Add-Failure $manifest 0 "manifest 记录的文件不存在: third_party/$rel"
            continue
        }
        $actual = (Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash.ToLowerInvariant()
        if ($actual -ne $expected) {
            Add-Failure $target 0 "third_party 文件哈希与 MANIFEST.sha256 不一致"
        }
    }
} elseif (Test-Path -LiteralPath (Join-Path $rootPath "third_party")) {
    $warnings.Add("未找到 third_party/MANIFEST.sha256；无法自动证明 third_party 未被修改") | Out-Null
}

# 9. Basic common required files (warning, not hard failure).
if (-not (Test-Path -LiteralPath (Join-Path $rootPath "common/err.h"))) {
    $warnings.Add("未找到 common/err.h；请确认项目错误码头文件位置") | Out-Null
}

foreach ($w in $warnings) { Write-Warning $w }
if ($failures.Count -gt 0) {
    Write-Host "check_layers: FAILED"
    foreach ($f in $failures) { Write-Host "  $f" }
    exit 1
}

Write-Host "check_layers: OK"
exit 0
