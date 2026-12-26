# SAM C21 Xplained Pro — Linux Development Setup

## 1. Hardware

| Component | Role |
|-----------|------|
| SAM C21 Xplained Pro | Target board with ATSAMC21J18A MCU (Cortex-M0+, 48 MHz) |
| SEGGER J-Link | External debug/flash probe (S/N: 713688317) |
| USB cable | Connects J-Link to laptop (data + power) |
| SWD jumper wires | J-Link to board SWD header (4 pins) |

### SWD Wiring

| J-Link Pin | Board Pin | Function |
|-----------|-----------|----------|
| GND | GND | Common ground |
| SWDIO | PB30 | Two-wire serial data (bidirectional) |
| SWCLK | PB31 | Two-wire serial clock |
| 3V3 | 3V3 | Target power reference |

SWD (Serial Wire Debug) is a 2-wire protocol defined by ARM. The J-Link acts as a host that talks to the MCU's Debug Access Port (DAP) over these two lines. It can read/write registers, halt/resume the CPU, and program flash without the MCU's firmware cooperating.

## 2. Toolchain

| Package | What it does |
|---------|--------------|
| gcc-arm-none-eabi | Cross-compiles C for ARM Cortex-M0+ (bare-metal) |
| build-essential | Provides make, ld, ar |
| openocd | Alternative flash/debug tool (not used due to J-Link driver issues) |

### GCC pipeline

1. Preprocess — expands #include, resolves #define
2. Compile — C to ARM Thumb assembly
3. Assemble — assembly to machine code (.o)
4. Link — combines .o + startup + linker script into .elf

Flags: -mcpu=cortex-m0plus -mthumb -Os -ffunction-sections -mlong-calls -g3 -D__SAMC21J18A__

## 3. Project Structure (Atmel Start export)

- gcc/Makefile — build system
- main.c — application code
- atmel_start.h / atmel_start_pins.h — generated headers
- driver_init.c/h — generated hardware init
- config/ — peripheral configs
- hal/ — Hardware Abstraction Layer (portable API)
- hpl/ — Hardware Peripheral Library (per-chip)
- hri/ — Hardware Register Interfaces (bit-banded)
- CMSIS/ — ARM core headers (NVIC, SysTick)
- samc21/include/ — peripheral headers
- samc21/gcc/gcc/startup_samc21.c — vector table + Reset_Handler
- samc21/gcc/gcc/samc21j18a_flash.ld — linker script

### Layer hierarchy

| Layer | Purpose |
|-------|---------|
| CMSIS | ARM core access (NVIC, SysTick) |
| HRI | Direct register bit-banding (fastest) |
| HPL | Per-chip C functions wrapping HRI |
| HAL | Portable API across SAM families |
| Atmel Start | Web code generator |

### Linker script memory map

FLASH: 0x00000000 - 0x0001FFFF (128 KB)
SRAM: 0x20000000 - 0x20007FFF (32 KB)

### Startup file

- Vector table (initial SP, Reset_Handler)
- Reset_Handler: copy .data FLASH to SRAM, zero .bss, call SystemInit(), call main()

## 4. Final main.c (Blink)

```c
#include "atmel_start.h"
#include "hal_gpio.h"

#define LED_PIN   PIN_PA15

int main(void)
{
    system_init();

    gpio_set_pin_direction(LED_PIN, GPIO_DIRECTION_OUT);
    gpio_set_pin_level(LED_PIN, true);

    while (1)
    {
        gpio_toggle_pin_level(LED_PIN);
        delay_ms(500);
    }
}
-------------
