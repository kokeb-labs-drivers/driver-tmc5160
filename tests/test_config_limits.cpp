// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_config_limits.cpp
 * @brief The public contract of the configuration: enumerator values, documented defaults, the
 * first refused value past each limit of `Validate()`, the advice and acknowledgement thresholds,
 * and the unit conversions with values computed by hand from the datasheet formulas.
 */
#include <array>
#include <cstdint>

#include "fixture.hpp"

using namespace tmc5160;
using namespace tmc5160_test;
namespace u = tmc5160::units;

namespace {

template <typename Edit>
Error With(Edit edit) {
  Config c = BaseConfig();
  edit(c);
  return Validate(c);
}

template <typename Edit>
bool Accepts(Edit edit) {
  return With(edit) == Error::Ok;
}

template <typename Edit>
uint32_t AdviceOf(Edit edit) {
  Config c = BaseConfig();
  edit(c);
  return Advise(c);
}

bool Has(uint32_t bits, Advice a) {
  return (bits & static_cast<uint32_t>(a)) != 0U;
}

constexpr uint32_t V(auto e) {
  return static_cast<uint32_t>(e);
}

} // namespace

TEST_CASE("the values of the public enumerations do not move") {
  CHECK(V(Error::Unsupported) == 9U);
  CHECK(V(Error::LimitExceeded) == 20U);
  CHECK(V(LogLevel::Error) == 0U);
  CHECK(V(CtrlPin::DrvEnn) == 0U && V(CtrlPin::DcEnable) == 1U && V(CtrlPin::DcIn) == 2U);
  CHECK(V(InputPin::Diag0) == 0U && V(InputPin::Diag1) == 1U && V(InputPin::DcOut) == 2U);
  CHECK(V(BusStatus::Timeout) == 2U);
  CHECK(V(Verify::Counter) == 3U);
  CHECK(V(Microsteps::M256) == 0U && V(Microsteps::M128) == 1U && V(Microsteps::M64) == 2U);
  CHECK(V(Microsteps::M32) == 3U && V(Microsteps::M16) == 4U && V(Microsteps::M8) == 5U);
  CHECK(V(Microsteps::M4) == 6U && V(Microsteps::M2) == 7U && V(Microsteps::Full) == 8U);
  CHECK(V(OtLevel::C136) == 2U);
  CHECK(V(tmc5160::Freewheel::Freewheel) == 1U && V(tmc5160::Freewheel::ShortLowSide) == 2U);
  CHECK(V(StopKind::Ramp) == 0U && V(StopKind::Immediate) == 1U && V(StopKind::Emergency) == 3U);
  CHECK(V(Ack::HoldAboveRun) == 1U && V(Ack::ShortProtectionOff) == 2U);
  CHECK(V(Ack::LowOtLevel) == 4U && V(Ack::HardStopWithStealthChop) == 8U);
  CHECK(V(Ack::VstartAboveVstop) == 16U && V(Ack::VoltageModeNoCurrentLimit) == 64U);
  CHECK(V(Advice::IrunBelow16) == 1U && V(Advice::GlobalScalerBelow129) == 2U);
  CHECK(V(Advice::VstopBelow10) == 4U && V(Advice::PwmLimBelow5) == 8U);
  CHECK(V(Advice::PwmFrequency) == 16U && V(Advice::ToffBelow2) == 32U);
  CHECK(V(Advice::ExternalClock) == 64U && V(Advice::TblOutside) == 128U);
  CHECK(V(Advice::HoldAbove70) == 256U);
}

TEST_CASE("the documented defaults of a configuration") {
  const Config c{};
  CHECK(c.motor.rated_rms_ma == 0U && c.motor.coil_resistance_mohm == 0U);
  CHECK(c.motor.fullsteps_per_rev == 200U);
  CHECK(c.board.rsense_mohm == 0U && c.board.supply_mv == 0U);
  CHECK(c.current.run_ma == 0U && c.current.hold_ma == 0U);
  CHECK(c.standstill.hold_delay == 1U && c.standstill.power_down_delay == 10U);
  CHECK(c.thresholds.high == 0U);
  CHECK(!c.bridge.declared && c.bridge.bbm_clks == 4U);
  CHECK(!c.protection.declared && c.protection.s2vs_level == 6U);
  CHECK(c.protection.s2g_level == 6U && c.protection.filter == 1U);
  CHECK(c.ramp.a1 == 1000U && c.ramp.amax == 500U && c.ramp.dmax == 700U);
  CHECK(c.ramp.d1 == 1400U && c.ramp.vstop == 10U && c.ramp.zero_wait == 0U);
  CHECK(c.encoder.scale.integer == 1 && c.encoder.scale.fraction == 0U);
  CHECK(!c.encoder.declared && c.encoder.deviation == 0U);
  CHECK(c.table.w[0] == 2U && c.table.w[1] == 1U && c.table.w[2] == 1U && c.table.w[3] == 1U);
  CHECK(c.table.x1 == 128U && c.table.x2 == 255U && c.table.x3 == 255U);
  CHECK(c.uart.send_delay == 8U);
  CHECK(kUartRecoveryBits == 12U);
  const Config made = MakeConfig(Motor{.rated_rms_ma = 2000}, Board{.rsense_mohm = 75});
  CHECK(made.current.run_ma == 1700U); // 85 % of the ceiling
  CHECK(made.current.hold_ma == 510U); // 30 % of the run current
}

TEST_CASE("the first value past each configuration limit is refused") {
  CHECK(Accepts([](Config&) {}));
  CHECK(Accepts([](Config& c) { c.uart.multi_node = true, c.uart.node = 254; }));
  CHECK(!Accepts([](Config& c) { c.uart.multi_node = true, c.uart.node = 255; }));
  CHECK(!Accepts([](Config& c) { c.spi.chain_length = 0; }));
  CHECK(Accepts([](Config& c) { c.chopper.hstrt = 0, c.chopper.hend = 0; }));
  CHECK(Accepts([](Config& c) { c.chopper.hstrt = 0, c.chopper.hend = 15; }));
  CHECK(!Accepts([](Config& c) { c.chopper.hstrt = 0, c.chopper.hend = 16; }));
  CHECK(Accepts([](Config& c) { c.stealth.autoscale = false, c.stealth.reg = 0; }));
  CHECK(Accepts([](Config& c) { c.standstill.power_down_delay = 0; }));
  CHECK(Accepts([](Config& c) { c.standstill.power_down_delay = 255; }));
  CHECK(Accepts([](Config& c) { c.stealth.enable = false, c.standstill.power_down_delay = 1; }));
  CHECK(!Accepts([](Config& c) { c.stealth.enable = true, c.standstill.power_down_delay = 1; }));
  CHECK(Accepts([](Config& c) { c.thresholds.cool = 0, c.thresholds.pwm = 100; }));
  CHECK(Accepts([](Config& c) { c.thresholds.cool = 100, c.thresholds.pwm = 0; }));
  CHECK(Accepts([](Config& c) { c.thresholds.high = 50, c.thresholds.cool = 0; }));
  CHECK(Accepts([](Config& c) { c.thresholds.high = 0, c.thresholds.cool = 50; }));
  CHECK(!Accepts([](Config& c) { c.thresholds.high = 51, c.thresholds.cool = 50; }));
  CHECK(Accepts([](Config& c) { c.cool.semin = 15, c.thresholds.cool = 100; }));
  CHECK(!Accepts([](Config& c) { c.cool.semin = 16, c.thresholds.cool = 100; }));
  CHECK(Accepts([](Config& c) { c.dcstep.vdcmin = 0; }));
  const auto dc = [](Config& c) {
    c.chopper.high_fullstep = true;
    c.chopper.high_const_off = true;
    c.chopper.toff = 15;
    c.dcstep.dc_time = 1023;
  };
  CHECK(Accepts([&](Config& c) { dc(c), c.dcstep.vdcmin = 256; }));
  CHECK(!Accepts([&](Config& c) { dc(c), c.dcstep.vdcmin = 255; }));
  CHECK(
      !Accepts([&](Config& c) { dc(c), c.dcstep.vdcmin = 256, c.chopper.high_fullstep = false; }));
  CHECK(!Accepts([&](Config& c) { dc(c), c.dcstep.vdcmin = 256, c.chopper.toff = 16; }));
  CHECK(!Accepts([&](Config& c) { dc(c), c.dcstep.vdcmin = 256, c.dcstep.dc_time = 1024; }));
  // DC_TIME above tBLANK of each TBL code (16, 24, 36, 54 clocks).
  constexpr std::array<std::pair<int, int>, 4> kBlankClocks{{{0, 16}, {1, 24}, {2, 36}, {3, 54}}};
  for (const auto& entry : kBlankClocks) {
    const int tbl = entry.first;
    const int blank = entry.second;
    const auto at = [&](int time) {
      return Accepts([&](Config& c) {
        dc(c);
        c.dcstep.vdcmin = 256;
        c.chopper.tbl = static_cast<uint8_t>(tbl);
        c.dcstep.dc_time = static_cast<uint16_t>(time);
      });
    };
    CHECK(!at(blank));
    CHECK(at(blank + 1));
  }
}

TEST_CASE("break-before-make time, short protection and encoder limits") {
  // BBM: the larger of BBMTIME * 8.3 ns and BBMCLKS * 83 ns, against 1.3 times the MOSFET time.
  const auto bbm = [](uint8_t time, uint8_t clks, uint16_t mosfet_ns) {
    return Accepts([&](Config& c) {
      c.bridge.bbm_time = time;
      c.bridge.bbm_clks = clks;
      c.bridge.mosfet_switching_ns = mosfet_ns;
    });
  };
  CHECK(bbm(0, 4, 255)); // 332 ns >= 331.5
  CHECK(!bbm(0, 4, 256));
  CHECK(bbm(24, 0, 153)); // 199 ns >= 198.9
  CHECK(!bbm(24, 0, 154));
  CHECK(bbm(24, 3, 191)); // the clocks win: 249 ns
  CHECK(!bbm(24, 3, 192));
  CHECK(bbm(0, 0, 0));
  const auto s2g = [](uint32_t supply_mv, uint32_t max_mv, uint8_t level) {
    return Accepts([&](Config& c) {
      c.board.supply_mv = supply_mv;
      c.board.supply_max_mv = max_mv;
      c.protection.s2g_level = level;
    });
  };
  CHECK(s2g(24'000, 52'000, 2));
  CHECK(!s2g(24'000, 52'001, 11));
  CHECK(s2g(24'000, 52'001, 12));
  CHECK(!s2g(53'000, 0, 11));
  CHECK(
      Accepts([](Config& c) { c.encoder.scale.decimal = true, c.encoder.scale.fraction = 9999; }));
  CHECK(!Accepts(
      [](Config& c) { c.encoder.scale.decimal = true, c.encoder.scale.fraction = 10000; }));
}

TEST_CASE("each advice bit turns on exactly past its threshold") {
  CHECK(Advise(BaseConfig()) == 0U);
  CHECK(Has(AdviceOf([](Config& c) { c.chopper.toff = 1; }), Advice::ToffBelow2));
  CHECK(!Has(AdviceOf([](Config& c) { c.chopper.toff = 2; }), Advice::ToffBelow2));
  CHECK(Has(AdviceOf([](Config& c) { c.chopper.tbl = 0; }), Advice::TblOutside));
  CHECK(!Has(AdviceOf([](Config& c) { c.chopper.tbl = 1; }), Advice::TblOutside));
  CHECK(!Has(AdviceOf([](Config& c) { c.chopper.tbl = 2; }), Advice::TblOutside));
  CHECK(Has(AdviceOf([](Config& c) { c.chopper.tbl = 3; }), Advice::TblOutside));
  CHECK(Has(AdviceOf([](Config& c) { c.ramp.vstop = 9; }), Advice::VstopBelow10));
  CHECK(!Has(AdviceOf([](Config& c) { c.ramp.vstop = 10; }), Advice::VstopBelow10));
  CHECK(Has(AdviceOf([](Config& c) { c.stealth.lim = 4; }), Advice::PwmLimBelow5));
  CHECK(!Has(AdviceOf([](Config& c) { c.stealth.lim = 5; }), Advice::PwmLimBelow5));
  const auto clock = [](uint32_t hz) {
    return Has(AdviceOf([&](Config& c) { c.clock.external = true, c.clock.hz = hz; }),
               Advice::ExternalClock);
  };
  CHECK(clock(9'999'999));
  CHECK(!clock(10'000'000));
  CHECK(!clock(16'000'000));
  CHECK(clock(16'000'001));
  CHECK(!Has(AdviceOf([](Config& c) { c.clock.hz = 9'000'000; }), Advice::ExternalClock));
  const auto hold = [](uint32_t run, uint32_t held) {
    return Has(AdviceOf([&](Config& c) { c.current.run_ma = run, c.current.hold_ma = held; }),
               Advice::HoldAbove70);
  };
  CHECK(!hold(100, 70));
  CHECK(hold(100, 71));
}

TEST_CASE("the low overtemperature level needs an acknowledgement above 24 V") {
  const auto acks = [](OtLevel level, uint32_t supply_mv, bool declared) {
    Config c = BaseConfig();
    c.bridge.declared = declared;
    c.bridge.ot_level = level;
    c.board.supply_mv = supply_mv;
    return CheckAcks(c);
  };
  CHECK(acks(OtLevel::C136, 24'000, true) == Error::Ok);
  CHECK(acks(OtLevel::C136, 24'001, true) == Error::Refused);
  CHECK(acks(OtLevel::C143, 48'000, true) == Error::Ok);
  CHECK(acks(OtLevel::C120, 12'000, true) == Error::Refused);
  CHECK(acks(OtLevel::C120, 12'000, false) == Error::Ok);
}

TEST_CASE("a microstep table outside the chip's range or order is refused") {
  MicrostepTable t{};
  t.x1 = 0;
  CHECK(CheckTable(t) == Error::InvalidArgument);
  t = {};
  t.x2 = t.x1;
  CHECK(CheckTable(t) == Error::InvalidArgument);
  t = {};
  t.x3 = 254;
  CHECK(CheckTable(t) == Error::InvalidArgument);
  // A flat table of +1 steps from start_sin: 248 is the last value allowed.
  t = {};
  t.words.fill(0U);
  t.w = {2, 2, 2, 2}; // every step is +1 with a 0 bit
  t.start_sin = 0;
  t.start_sin90 = 248;
  CHECK(CheckTable(t) == Error::InvalidArgument); // 255 steps leave the range
  t.w = {1, 1, 1, 1};                             // every step is 0 with a 0 bit
  t.start_sin = 248;
  CHECK(CheckTable(t) == Error::Ok);
  t.start_sin = 249;
  t.start_sin90 = 249;
  CHECK(CheckTable(t) == Error::InvalidArgument);
  t = {};
  t.w = {0, 1, 2, 3};
  t.x1 = 2;
  t.x2 = 4;
  t.x3 = 6;
  t.words.fill(0U);
  // Steps of -1 below x1, 0 below x2, +1 below x3, +2 from x3.
  CHECK(detail::TableEntry(t, 0) == 0);
  CHECK(detail::TableEntry(t, 1) == -1);
  CHECK(detail::TableEntry(t, 3) == -1);
  CHECK(detail::TableEntry(t, 5) == 1);
  CHECK(detail::TableEntry(t, 7) == 5);
  CHECK(detail::TableEntry(t, 255) == 501);
  CHECK(detail::TableEntry(t, 256) == 0); // the index wraps at 256
}

TEST_CASE("the current plan, computed by hand from section 9") {
  // I_rms = GLOBALSCALER/256 * (CS+1)/32 * 325 mV / R_sense / sqrt(2), 100 mOhm.
  CHECK(u::RmsMa(100, 256, 32) == 2298U);
  CHECK(u::RmsMa(0, 256, 32) == 0U);
  const Config c = BaseConfig();
  const auto p = u::PlanCurrent(c, 850, 255);
  CHECK(p.ok());
  CHECK(p.value.global_scaler == 129U);
  CHECK(p.value.global_scaler_reg == 129U);
  CHECK(p.value.irun == 22U);
  CHECK(p.value.ihold == 6U);
  CHECK(p.value.run_ma == 832U);
  CHECK(p.value.hold_ma == 253U);
  CHECK(p.value.full_scale_ma == 1158U);
  // No tolerance margin, a current above the 129 full scale: the scaler rises to reach it.
  Config big = c;
  big.motor.rated_rms_ma = 2298;
  big.include_tolerance = false;
  const auto top = u::PlanCurrent(big, 2298, 0);
  CHECK(top.ok());
  CHECK(top.value.global_scaler == 256U);
  CHECK(top.value.global_scaler_reg == 0U);
  CHECK(top.value.irun == 31U);
  CHECK(top.value.ihold == 0U);
  CHECK(top.value.hold_ma == 71U); // IHOLD 0 is 1/32 of full scale
  CHECK(u::PlanCurrent(big, 2299, 0).error == Error::LimitExceeded);
  CHECK(u::PlanCurrent(c, 0, 0).error == Error::InvalidArgument);
  Config no_sense = c;
  no_sense.board.rsense_mohm = 0;
  CHECK(u::PlanCurrent(no_sense, 100, 0).error == Error::InvalidArgument);
  CHECK(u::PlanCurrent(c, 35, 0).error == Error::LimitExceeded); // below 1/32 at scaler 129
  CHECK(u::PlanCurrent(c, 37, 0).value.irun == 0U);
  // The lower of rated and maximum current is the ceiling, less 5 percent.
  Config capped = c;
  capped.motor.max_rms_ma = 500;
  CHECK(u::PlanCurrent(capped, 476, 0).ok());
  CHECK(u::PlanCurrent(capped, 477, 0).error == Error::LimitExceeded);
  capped.motor.max_rms_ma = 1000;
  CHECK(u::PlanCurrent(capped, 952, 0).ok());
}

TEST_CASE("the StealthChop limits and guard") {
  // 2 * tBLANK * supply / (R_coil * PWM period), in mA.
  CHECK(u::StealthChopLowerLimitMa(0, 0, 24'000, 1000) == 750U);
  CHECK(u::StealthChopLowerLimitMa(1, 1, 24'000, 1000) == 1686U);
  CHECK(u::StealthChopLowerLimitMa(2, 2, 24'000, 1000) == 3375U);
  CHECK(u::StealthChopLowerLimitMa(3, 3, 24'000, 1000) == 6321U);
  CHECK(u::StealthChopLowerLimitMa(0, 0, 24'000, 0) == 0U);
  // (2^20 + 2 * 2^18) clocks in microseconds, times 1.1.
  CHECK(u::StealthChopAt1Us(12'000'000) == 144179U);
  CHECK(u::StealthChopAt1Us(0) == 0U);
  Config c = BaseConfig();
  c.stealth.enable = true;
  c.motor.coil_resistance_mohm = 1000;
  u::CurrentPlan plan{};
  plan.irun = 8;
  plan.run_ma = 3375;
  c.chopper.tbl = 2;
  c.stealth.freq = 2;
  CHECK(u::StealthGuard(c, plan) == Error::Ok);
  plan.irun = 7;
  CHECK(u::StealthGuard(c, plan) == Error::Refused);
  plan.irun = 8;
  plan.run_ma = 3374;
  CHECK(u::StealthGuard(c, plan) == Error::Refused);
}

TEST_CASE("velocity, acceleration and time conversions at their edges") {
  CHECK(u::VelocityRegFromHz(1000, 0).error == Error::InvalidArgument);
  CHECK(u::VelocityRegFromHz(255, 1).value == 0xFF000000U);
  CHECK(u::VelocityRegFromHz(256, 1).error == Error::InvalidArgument);
  CHECK(u::AccelRegFromHzPerS(0xFFFFFFU, 12'000'000).ok());
  CHECK(u::AccelRegFromHzPerS(0x1000000U, 12'000'000).error == Error::InvalidArgument);
  CHECK(u::AccelRegFromHzPerS(1, 0).error == Error::InvalidArgument);
  CHECK(u::HzPerSFromAccelReg(1000, 12'000'000) == 65483U);
  CHECK(u::StepTimeFromVelocity(16) == 0xFFFFFU);
  CHECK(u::StepTimeFromVelocity(17) == 986895U);
  CHECK(u::RampSteps(100'000, 500) == 78125U);
  CHECK(u::RampSteps(100'000, 0) == 0U);
  CHECK(u::RampTimeUs(100'000, 500, 12'000'000) == 2184533U);
  CHECK(u::RampTimeUs(100'000, 0, 12'000'000) == 0U);
  CHECK(u::RampTimeUs(100'000, 500, 0) == 0U);
  CHECK(u::OffTimeNs(3, 12'000'000) == 10000U);
  CHECK(u::OffTimeNs(3, 0) == 0U);
  CHECK(u::PowerDownUs(10, 12'000'000) == 218453U);
  CHECK(u::PowerDownUs(10, 0) == 0U);
  CHECK(u::HoldDelayUs(3, 12'000'000) == 65536U);
  CHECK(u::HoldDelayUs(3, 0) == 0U);
  CHECK(u::ZeroWaitUs(3, 12'000'000) == 128U);
  CHECK(u::ZeroWaitUs(3, 0) == 0U);
  CHECK(u::EncoderScaleFor(32'767, 1, false, false).ok());
  CHECK(u::EncoderScaleFor(32'768, 1, false, false).error == Error::InvalidArgument);
  CHECK(u::EncoderScaleFor(0, 1, false, false).error == Error::InvalidArgument);
  CHECK(u::EncConstWord(EncoderScale{
            .decimal = true, .integer = 2, .fraction = 0, .negative = true}) == 0xFFFE0000U);
  CHECK(u::EncConstWord(EncoderScale{
            .decimal = true, .integer = 2, .fraction = 2500, .negative = true}) == 0xFFFD1D4CU);
}
