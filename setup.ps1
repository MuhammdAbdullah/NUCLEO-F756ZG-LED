$ErrorActionPreference = "Stop"
$root = $PSScriptRoot

Write-Host "Setting up NUCLEO-F756ZG drivers..." -ForegroundColor Cyan

# ARM CMSIS Core headers (branch 5.9.0, sparse - only Core/Include)
if (-not (Test-Path "$root\Drivers\CMSIS\Core\Include\cmsis_version.h")) {
    Write-Host "Cloning ARM CMSIS_5 core headers..."
    git -C "$root\Drivers\CMSIS" init 2>$null
    if (-not (Test-Path "$root\Drivers\CMSIS")) { New-Item -ItemType Directory "$root\Drivers\CMSIS" | Out-Null }
    Push-Location "$root\Drivers\CMSIS"
    git init
    git remote add origin https://github.com/ARM-software/CMSIS_5.git 2>$null
    git config core.sparseCheckout true
    "CMSIS/Core/Include/" | Set-Content .git/info/sparse-checkout
    git fetch --depth=1 origin 5.9.0
    git checkout FETCH_HEAD
    # Move up one level so path becomes Drivers/CMSIS/Core/Include/
    if (Test-Path "CMSIS\Core") {
        Copy-Item "CMSIS\Core" -Destination "." -Recurse -Force
        Remove-Item "CMSIS" -Recurse -Force
    }
    Pop-Location
}

# CMSIS Device F7 (chip headers, startup, system file)
if (-not (Test-Path "$root\Drivers\CMSIS\Device\ST\STM32F7xx\Include\stm32f756xx.h")) {
    Write-Host "Cloning cmsis-device-f7..."
    git clone --depth=1 https://github.com/STMicroelectronics/cmsis-device-f7.git `
        "$root\Drivers\CMSIS\Device\ST\STM32F7xx"
}

# STM32F7xx HAL driver
if (-not (Test-Path "$root\Drivers\STM32F7xx_HAL_Driver\Src\stm32f7xx_hal.c")) {
    Write-Host "Cloning stm32f7xx-hal-driver..."
    git clone --depth=1 https://github.com/STMicroelectronics/stm32f7xx-hal-driver.git `
        "$root\Drivers\STM32F7xx_HAL_Driver"
}

Write-Host ""
Write-Host "Done. Drivers ready:" -ForegroundColor Green
Write-Host "  CMSIS Core:   $root\Drivers\CMSIS\Core\Include\"
Write-Host "  CMSIS Device: $root\Drivers\CMSIS\Device\ST\STM32F7xx\"
Write-Host "  HAL Driver:   $root\Drivers\STM32F7xx_HAL_Driver\"
