// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file delay_us_wrong_parameters.cpp
 * @brief Must NOT compile: a `DelayUs` hook with the wrong parameters is a mistake, not "no hook"
 * (handbook KB-CPP20-007).
 *
 * EXPECT: DelayUs hook must be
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
  void DelayUs() noexcept {}
};

int main() {
  WrongHookPort port;
  tmc5160::TMC5160<WrongHookPort> sensor(port);
  return static_cast<int>(sensor.EnsureInitialized().error);
}
