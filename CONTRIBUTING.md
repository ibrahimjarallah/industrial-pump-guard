# Contributing and development rules

This is an engineering-learning repository. Prefer small, reviewable changes with evidence.

## Coding rules

- Use C11 for portable C modules unless a target-specific constraint requires otherwise.
- Use fixed-width integer types when the width is part of the interface or protocol.
- Check pointer arguments and allocation results; document ownership and lifetime.
- Keep interrupt handlers short. Defer non-trivial work to a task or main-loop context.
- Do not use `volatile` as a substitute for synchronization or atomic operations.
- Keep hardware access behind clear driver/HAL interfaces; keep portable decision logic host-testable.
- Comments inside source code must be written in English.
- Do not add secrets, private keys, access tokens, personal data or unreviewed generated build files.

## Local validation

```bash
./scripts/local-ci.sh
```

Before committing:

```bash
git diff --check
git status --short
git diff --stat
```

## Commit style

Use concise Conventional Commit-style subjects, for example:

- `chore: initialize project structure`
- `feat: add pump state evaluation`
- `test: cover invalid sensor input`
- `docs: record STM32 board identification`
- `fix: handle telemetry frame timeout`

## Hardware evidence

For a hardware test, record:

- Exact board and PCB revision.
- MCU/module part number.
- Wiring diagram or pin table.
- Supply voltage and logic levels.
- Toolchain and firmware commit.
- Expected and observed result.
- Known limitations and safety precautions.

Never publish a test as passing if it was only simulated. Label host tests, QEMU tests and physical-hardware tests separately.
