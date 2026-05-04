# NUCLEO-F756ZG LED Blink (STM32 HAL + CMake)

Chase-blinks the three onboard LEDs on a **NUCLEO-F756ZG** (STM32F756ZGTx) using STM32 HAL, a hand-written CMake build system, and the GNU Arm Embedded toolchain — **no STM32CubeMX GUI required**.

## Hardware

| LED | Colour | Pin  |
|-----|--------|------|
| LD1 | Green  | PB0  |
| LD2 | Blue   | PB7  |
| LD3 | Red    | PB14 |

## Behaviour

The three LEDs toggle in sequence with 300 ms between each step, creating a chasing effect that cycles continuously.

## Clock Configuration

| Domain  | Value    |
|---------|----------|
| SYSCLK  | 216 MHz  |
| HCLK    | 216 MHz  |
| PCLK1   | 54 MHz   |
| PCLK2   | 108 MHz  |
| Source  | HSI → PLL (PLLM=8, PLLN=216, PLLP=2) + Over-Drive |

## Prerequisites

| Tool | Version tested |
|------|---------------|
| [STM32CubeCLT](https://www.st.com/en/development-tools/stm32cubeclt.html) | 1.21.0 |
| CMake (bundled with CLT) | 3.20+ |
| Ninja (bundled with CLT) | latest |
| arm-none-eabi-gcc (bundled with CLT) | 14.3.1 |
| [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html) | bundled with CLT |

## Project Structure

```
NUCLEO_F756ZG_LED/
├── Core/
│   ├── Inc/
│   │   ├── main.h                  # LED pin definitions
│   │   └── stm32f7xx_hal_conf.h    # HAL module enables
│   └── Src/
│       └── main.c                  # Application + clock config
├── Drivers/                        # Populated by setup.ps1
│   ├── CMSIS/
│   │   ├── Core/Include/           # ARM CMSIS Core headers
│   │   └── Device/ST/STM32F7xx/   # STM32F7 device headers + startup
│   └── STM32F7xx_HAL_Driver/      # ST HAL driver source
├── cmake/
│   ├── gcc-arm-none-eabi.cmake     # Toolchain file
│   └── vscode_generated.cmake      # Sources, includes, CPU flags
├── .vscode/
│   ├── tasks.json                  # Build + flash tasks
│   └── launch.json                 # ST-Link GDB debug config
├── CMakeLists.txt
├── CMakePresets.json               # Debug / Release presets
├── STM32F756ZGTx_FLASH.ld          # Linker script (1 MB Flash, 320 KB RAM)
└── setup.ps1                       # One-time driver download script
```

## Quick Start

### 1. Download drivers

```powershell
cd NUCLEO_F756ZG_LED
.\setup.ps1
```

This clones three GitHub repos into `Drivers/`:
- `ARM-software/CMSIS_5` (Core headers)
- `STMicroelectronics/cmsis-device-f7`
- `STMicroelectronics/stm32f7xx-hal-driver`

### 2. Build

```powershell
C:\ST\STM32CubeCLT_1.21.0\CMake\bin\cmake.exe --preset Debug
C:\ST\STM32CubeCLT_1.21.0\CMake\bin\cmake.exe --build --preset Debug
```

Output: `build/Debug/NUCLEO_F756ZG_LED.elf`

### 3. Flash

Connect the NUCLEO board via USB (ST-Link CN1), then:

```powershell
C:\ST\STM32CubeCLT_1.21.0\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe `
    -c port=SWD -w build/Debug/NUCLEO_F756ZG_LED.elf -v -rst
```

Or use the VS Code task **Flash: ST-Link** (`Ctrl+Shift+B` → select task).

### 4. Debug in VS Code

Open the folder in VS Code with the [STM32 VS Code Extension](https://marketplace.visualstudio.com/items?itemName=stmicroelectronics.stm32-vscode-extension) installed, then press **F5**.

## Key Implementation Notes

- **`SysTick_Handler`** — must be defined to call `HAL_IncTick()`; the startup file only provides a weak alias to `Default_Handler` (infinite loop). Omitting it causes `HAL_Delay` to hang forever.
- **Over-Drive** — `HAL_PWREx_EnableOverDrive()` is required to reach 216 MHz at VOS1. Without it the maximum safe SYSCLK is 180 MHz.
- **Flash latency** — 7 wait states required at 216 MHz / VOS1 with Over-Drive (STM32F7 RM0385 Table 7).
