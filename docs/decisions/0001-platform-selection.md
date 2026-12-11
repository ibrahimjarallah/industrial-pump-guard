# ADR 0001: Initial development platforms

- **Status:** Accepted for the learning prototype
- **Date:** 2026-12-11

## Decision

- STM32F407VGT6 on the STM32F4DISCOVERY board is the primary platform for bare-metal Cortex-M work and the first Vanilla FreeRTOS implementation.
- ESP32-WROOM-32 with ESP-IDF is a secondary platform for a later FreeRTOS/IoT comparison.
- Yocto Linux will first be built and exercised in QEMU; no unsupported assumption is made that the STM32F407 itself can run the Linux gateway.

## Rationale

The STM32F407 is a Cortex-M MCU suitable for register-level peripheral work, interrupts, timers, DMA and RTOS concepts. The ESP32 provides a useful second platform with its own SDK and FreeRTOS integration. QEMU allows Linux-image and userspace development before selecting a dedicated Linux-capable SBC.

## Consequences

- Keep portable application logic separate from platform code.
- Record exact board revision and fitted MEMS part before selecting a sensor driver.
- Do not claim an end-to-end physical gateway integration until the MCU-to-Linux transport has been tested on real hardware or through a clearly documented test harness.
