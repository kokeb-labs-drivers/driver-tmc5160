// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file gpio_set_wrong_parameters.cpp
 * @brief Must NOT compile: a `GpioSet` hook with the wrong parameters is a mistake, not "no hook"
 * (handbook KB-CPP20-007).
 *
 * EXPECT: GpioSet hook must be
 */
#include <cstddef>
#include <cstdint>

#include "tmc5160.hpp"

class WrongHookPort : public tmc5160::SpiInterface<WrongHookPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool Transfer(const uint8_t* tx, uint8_t* rx, std::size_t len) noexcept {
    static_cast<void>(tx);
    static_cast<void>(rx);
    return len > 0U;
  }
  void DelayUs(uint32_t us) noexcept {
    static_cast<void>(us);
  }
  bool GpioSet(bool on) noexcept {
    return on;
  }
};

int main() {
  WrongHookPort port;
  tmc5160::TMC5160<WrongHookPort> sensor(port);
  return static_cast<int>(sensor.EnsureInitialized().error);
}
