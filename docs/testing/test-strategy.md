# Test strategy

## Test levels

1. **Host unit tests:** portable C logic compiled with GCC and Clang on GitHub-hosted runners.
2. **Target build tests:** STM32 cross-compilation and linker/map inspection (to be added when the target project is introduced).
3. **Hardware tests:** flash and test the exact Discovery board; record board revision, wiring, toolchain, firmware commit and observed output.
4. **RTOS tests:** task timing, queue-full behavior, synchronization, stack margins and fault paths.
5. **Linux/QEMU tests:** boot the Yocto image, verify service startup, parser behavior, logs and recovery.
6. **Integration tests:** validate telemetry frames across the MCU-to-gateway boundary.

## Current host test cases

- Valid sensors and no run request -> STOPPED.
- Valid sensors and run request -> RUNNING.
- Invalid sensor data -> FAULT.
- Over-temperature -> FAULT.
- Null input pointer -> FAULT.

## Evidence requirements

A test report must say whether it was run on the host, QEMU or physical hardware. Keep exact command, commit hash, expected result, observed result and relevant logs. Do not label a host-only test as a hardware test.
