# System overview

## Intended architecture

```text
Sensors / monitored inputs
          |
          v
STM32F407 MCU firmware
  - acquisition drivers
  - validation and filtering
  - pump-monitoring state machine
  - FreeRTOS tasks (later milestone)
          |
          | framed telemetry (UART first; transport may evolve)
          v
Linux gateway application
  - frame parser and validation
  - logging and health reporting
  - local service management
          |
          v
Yocto-built Linux image (QEMU first)
```

## Design boundaries

- `firmware/common` contains portable decision logic. It must not include STM32 HAL, FreeRTOS or Linux headers.
- `firmware/stm32` will contain target startup, board support and peripheral drivers.
- `firmware/linux-gateway` will contain Linux/POSIX-specific gateway code.
- `tests/unit` runs portable logic on the host.
- Hardware tests and QEMU tests must be reported separately from host unit tests.

## Initial state model

The initial host-testable function evaluates three inputs: sensor validity, over-temperature status and run request. Any invalid sensor input or over-temperature condition maps to `FAULT`; otherwise the run request selects `RUNNING` or `STOPPED`.

This is an educational decision-logic example, not a complete control/safety design. Fault latching, hysteresis, sensor plausibility, independent protection and actuator policy require explicit engineering requirements before implementation.
