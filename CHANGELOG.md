# Changelog

All notable changes to this repository are listed here. Versions follow [Semantic Versioning](https://semver.org/).
Entries under **Breaking** need source changes in code that used the affected API; any of them calls for a major
version bump (a minor bump before 1.0).

## [Unreleased]

### Breaking

- A `GpioSet()`, `GpioGet()`, `SckHz()` or `Log()` hook with the wrong parameters is a compile error. It was taken
  for a missing hook and never called. A port with such a member under a hook's name must correct its signature or
  rename it.

### Added

- Tests of the register bit positions, the configuration defaults and limits, the advice thresholds and the unit
  conversions. CI now fails when fewer than 80 % of the mutants of `inc/` and `src/` are killed.
- TMC5160 and TMC5160A driver over SPI (including daisy chains), UART (single wire, several nodes) and STEP/DIR:
  lifecycle, current limited by the declared motor and sense resistor, ramp generator, StealthChop, SpreadCycle,
  StallGuard2, CoolStep, encoder, direct mode, diagnostics, guarded dangerous writes and a write-through shadow of the
  write-only registers.
- A chip model, host tests, a fuzz target, eleven host examples and two ESP32 examples.
- Declares its hardware level in `driver.yml` (`hardware.level: H0`, host model only) and in the README badge; nothing
  in this driver is verified on a chip.

### Changed

- The ESP32 examples build with espidf-tools v1.1.0, which takes ESP-IDF v5.5.7 (Mbed TLS 3.6.8 security fixes) instead
  of the moving `release/v5.5`; the CI container has the same commit.
- **plan-driver skill: the driver stands on its own.** The plan no longer surveys kb-core or proposes
  concepts to it; section 5 lists what the driver asks of its own port and board instead.
- Takes driver-template #45: `tools/preflight.sh --container` also runs the ESP32 example builds and the MISRA scan, and
  the host tests accept the GCC 10 floor.
- Builds and passes its tests with the declared compiler floor, GCC 10 and Clang 13 (`language.compilers`), as the
  weekly floor job checks.
