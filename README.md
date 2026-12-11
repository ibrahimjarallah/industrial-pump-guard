# Industrial Pump Guard

An educational embedded-systems project that will grow into a documented pump-monitoring prototype across three layers:

1. **MCU firmware** on the STM32F407 Discovery board (bare-metal C first, then FreeRTOS).
2. **Telemetry link** between the MCU and a Linux gateway (UART/USB-UART or a documented test harness).
3. **Embedded Linux gateway** built with Yocto and tested in QEMU.

> **Project status:** early scaffold / learning prototype. This repository does not currently control a real pump, drive a motor, or provide a safety-rated protection function. Do not connect it to mains voltage or industrial machinery. All hardware experiments must use verified pinouts, voltage levels, current limits, isolation and appropriate lab equipment.

## Current capabilities

- Portable C11 pump-state decision logic.
- Host-side unit tests using CMake and CTest.
- GitHub Actions CI for GCC and Clang builds.
- Engineering documentation and hardware-inventory records.

The STM32 firmware, FreeRTOS application, telemetry protocol and Yocto Linux gateway are staged for later milestones. They are not represented as implemented yet.

## Repository layout

```text
industrial-pump-guard/
├── .github/workflows/ci.yml   # Host build and unit-test CI
├── docs/
│   ├── architecture/          # System and data-flow design
│   ├── decisions/             # Architecture decision records
│   ├── engineering-log/       # Daily evidence and milestone notes
│   ├── hardware/              # Board/module inventory and wiring notes
│   └── testing/               # Test strategy and test evidence
├── firmware/
│   ├── common/                # Portable C logic shared across targets
│   ├── stm32/                 # STM32F407 firmware (planned)
│   └── linux-gateway/         # Linux gateway application (planned)
├── tests/unit/                # Host-runnable unit tests
├── scripts/local-ci.sh        # Run the same checks locally
├── CMakeLists.txt
└── README.md
```

## Build and test on Fedora

Required tools: `gcc` or `clang`, `cmake`, and `make` (or another CMake generator).

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Or run the helper:

```bash
./scripts/local-ci.sh
```

To use Clang:

```bash
CC=clang BUILD_DIR=build-clang ./scripts/local-ci.sh
```

## Engineering workflow

1. Create a focused branch for a change.
2. Implement one small feature or fix.
3. Build with warnings enabled and run unit tests.
4. Add or update tests and documentation.
5. Review `git diff` and `git status` before committing.
6. Push the branch and open a pull request; GitHub Actions runs the host CI workflow.
7. Record hardware-only test evidence separately, including board revision, wiring, firmware revision and observed result.

See [CONTRIBUTING.md](CONTRIBUTING.md), [Fedora/GitHub setup](docs/github-setup-fedora.md), [system overview](docs/architecture/system-overview.md), [test strategy](docs/testing/test-strategy.md), and [hardware inventory](docs/hardware/hardware-inventory.md).

## Current engineering limitations

- The current CI validates portable host C only. It does not yet build or flash STM32 firmware.
- No automated hardware-in-the-loop runner is configured.
- No release/deployment workflow is configured. The present GitHub Actions workflow is **continuous integration (CI)**, not automatic deployment to hardware.
- The exact Discovery-board PCB revision and fitted MEMS part must be read from the physical board and matched to the correct ST schematic before choosing a sensor driver.

## Roadmap

This repository is the flagship implementation and evidence store for the 90-day Embedded Development roadmap. The planned milestones are:

- Portable Embedded C logic and tests.
- STM32F407 GPIO, timers, interrupts and sensor drivers.
- FreeRTOS tasks, queues, synchronization and diagnostics.
- Robust telemetry framing and fault handling.
- Linux gateway application and Yocto image.
- Integration, reproducible builds, tests and portfolio demonstration.
# industrial-pump-guard
