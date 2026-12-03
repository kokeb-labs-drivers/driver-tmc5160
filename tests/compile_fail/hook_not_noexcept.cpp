// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The driver-tmc5160 authors
/**
 * @file hook_not_noexcept.cpp
 * @brief Must NOT compile: a Transfer hook that is not noexcept breaks the port contract, so the
 * port concept rejects it (handbook KB-CPP20-006).
 *
 * EXPECT: SpiPort
 */
#include <cstddef>
#include <cstdint>

#include "tmc5160.hpp"

class ThrowingPort : public tmc5160::SpiInterface<ThrowingPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool Transfer(const uint8_t* tx, uint8_t* rx, std::size_t len) {
    static_cast<void>(tx);
    static_cast<void>(rx);
    return len > 0U;
  }
  void DelayUs(uint32_t us) noexcept {
    static_cast<void>(us);
  }
};

int main() {
  ThrowingPort port;
  tmc5160::TMC5160<ThrowingPort> sensor(port);
  return static_cast<int>(sensor.EnsureInitialized().error);
}
