// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_fields.cpp
 * @brief The register table against the register census of docs/coverage.md, every bit of the
 * status decoders and every field of the word builders on its own, and the first and last value
 * `Validate()` accepts.
 */
#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>

#include "fixture.hpp"

using namespace tmc5160;
using namespace tmc5160_test;

namespace {

using reg::Access;

struct Census {
  uint8_t address;
  Access access;
  uint32_t bits;  ///< Width of the register.
  bool has_reset; ///< The reset value is a number, not an OTP or table value.
  uint32_t reset;
  bool output; ///< OUTPUT, the write side of address 0x04.
};

// docs/coverage.md, rows REG-00 to REG-73.
constexpr std::array<Census, 63> kCensus{{
    {0x00U, Access::ReadWrite, 18U, true, 0x00000000U, false},  // GCONF
    {0x01U, Access::Clear, 3U, true, 0x00000001U, false},       // GSTAT
    {0x02U, Access::ReadOnly, 8U, true, 0x00000000U, false},    // IFCNT
    {0x03U, Access::WriteOnly, 12U, true, 0x00000000U, false},  // NODECONF
    {0x04U, Access::ReadOnly, 32U, true, 0x30000000U, false},   // IOIN
    {0x04U, Access::WriteOnly, 1U, true, 0x00000001U, true},    // OUTPUT
    {0x05U, Access::WriteOnly, 32U, true, 0x00000000U, false},  // X_COMPARE
    {0x06U, Access::Forbidden, 16U, true, 0x00000000U, false},  // OTP_PROG
    {0x07U, Access::ReadOnly, 8U, false, 0x00000000U, false},   // OTP_READ
    {0x08U, Access::Forbidden, 5U, false, 0x00000000U, false},  // FACTORY_CONF
    {0x09U, Access::WriteOnly, 19U, false, 0x00000000U, false}, // SHORT_CONF
    {0x0AU, Access::WriteOnly, 22U, false, 0x00000000U, false}, // DRV_CONF
    {0x0BU, Access::WriteOnly, 8U, true, 0x00000000U, false},   // GLOBALSCALER
    {0x0CU, Access::ReadOnly, 16U, true, 0x00000000U, false},   // OFFSET_READ
    {0x10U, Access::WriteOnly, 20U, true, 0x00000000U, false},  // IHOLD_IRUN
    {0x11U, Access::WriteOnly, 8U, true, 0x0000000aU, false},   // TPOWERDOWN
    {0x12U, Access::ReadOnly, 20U, true, 0x000fffffU, false},   // TSTEP
    {0x13U, Access::WriteOnly, 20U, true, 0x00000000U, false},  // TPWMTHRS
    {0x14U, Access::WriteOnly, 20U, true, 0x00000000U, false},  // TCOOLTHRS
    {0x15U, Access::WriteOnly, 20U, true, 0x00000000U, false},  // THIGH
    {0x20U, Access::ReadWrite, 2U, true, 0x00000000U, false},   // RAMPMODE
    {0x21U, Access::ReadWrite, 32U, true, 0x00000000U, false},  // XACTUAL
    {0x22U, Access::ReadOnly, 24U, true, 0x00000000U, false},   // VACTUAL
    {0x23U, Access::WriteOnly, 18U, true, 0x00000000U, false},  // VSTART
    {0x24U, Access::WriteOnly, 16U, true, 0x00000000U, false},  // A1
    {0x25U, Access::WriteOnly, 20U, true, 0x00000000U, false},  // V1
    {0x26U, Access::WriteOnly, 16U, true, 0x00000000U, false},  // AMAX
    {0x27U, Access::WriteOnly, 23U, true, 0x00000000U, false},  // VMAX
    {0x28U, Access::WriteOnly, 16U, true, 0x00000000U, false},  // DMAX
    {0x2AU, Access::WriteOnly, 16U, true, 0x00000000U, false},  // D1
    {0x2BU, Access::WriteOnly, 18U, true, 0x00000001U, false},  // VSTOP
    {0x2CU, Access::WriteOnly, 16U, true, 0x00000000U, false},  // TZEROWAIT
    {0x2DU, Access::ReadWrite, 32U, true, 0x00000000U, false},  // XTARGET
    {0x33U, Access::WriteOnly, 23U, true, 0x00000000U, false},  // VDCMIN
    {0x34U, Access::ReadWrite, 12U, true, 0x00000000U, false},  // SW_MODE
    {0x35U, Access::Clear, 14U, true, 0x00000000U, false},      // RAMP_STAT
    {0x36U, Access::ReadOnly, 32U, true, 0x00000000U, false},   // XLATCH
    {0x38U, Access::ReadWrite, 11U, true, 0x00000000U, false},  // ENCMODE
    {0x39U, Access::ReadWrite, 32U, true, 0x00000000U, false},  // X_ENC
    {0x3AU, Access::WriteOnly, 32U, true, 0x00010000U, false},  // ENC_CONST
    {0x3BU, Access::Clear, 2U, true, 0x00000000U, false},       // ENC_STATUS
    {0x3CU, Access::ReadOnly, 32U, true, 0x00000000U, false},   // ENC_LATCH
    {0x3DU, Access::WriteOnly, 20U, true, 0x00000000U, false},  // ENC_DEVIATION
    {0x60U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[0]
    {0x61U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[1]
    {0x62U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[2]
    {0x63U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[3]
    {0x64U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[4]
    {0x65U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[5]
    {0x66U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[6]
    {0x67U, Access::WriteOnly, 32U, false, 0x00000000U, false}, // MSLUT[7]
    {0x68U, Access::WriteOnly, 32U, true, 0xffff8056U, false},  // MSLUTSEL
    {0x69U, Access::WriteOnly, 24U, true, 0x00f70000U, false},  // MSLUTSTART
    {0x6AU, Access::ReadOnly, 10U, true, 0x00000000U, false},   // MSCNT
    {0x6BU, Access::ReadOnly, 25U, true, 0x00000000U, false},   // MSCURACT
    {0x6CU, Access::ReadWrite, 32U, true, 0x10410150U, false},  // CHOPCONF
    {0x6DU, Access::WriteOnly, 25U, true, 0x00000000U, false},  // COOLCONF
    {0x6EU, Access::WriteOnly, 24U, true, 0x00000000U, false},  // DCCTRL
    {0x6FU, Access::ReadOnly, 32U, true, 0x00000000U, false},   // DRV_STATUS
    {0x70U, Access::WriteOnly, 32U, true, 0xc40c001eU, false},  // PWMCONF
    {0x71U, Access::ReadOnly, 17U, true, 0x00000000U, false},   // PWM_SCALE
    {0x72U, Access::ReadOnly, 16U, true, 0x00000000U, false},   // PWM_AUTO
    {0x73U, Access::ReadOnly, 20U, true, 0x00000000U, false},   // LOST_STEPS
}};

/// Each bit of a status word sets exactly one field: `read` of bit `bit` alone is true, and of
/// every other bit false.
template <typename Decode, typename Read>
void OnlyBit(Decode decode, Read read, uint32_t bit) {
  for (uint32_t i = 0; i < 32U; ++i) {
    CHECK_EQ(read(decode(1U << i)), i == bit);
  }
}

/// A configuration whose every register word is 0: each test sets one field.
Config Zero() {
  Config c{};
  c.standstill = Standstill{.hold_delay = 0, .power_down_delay = 0};
  c.chopper = Chopper{.toff = 0, .tbl = 0, .tpfd = 0, .hstrt = 0, .hend = 0};
  c.chopper.interpolate = false;
  c.stealth = StealthChop{.autoscale = false, .autograd = false};
  c.stealth.reg = 0;
  c.stealth.lim = 0;
  c.stealth.ofs = 0;
  c.protection.s2vs_level = 0;
  c.protection.s2g_level = 0;
  c.protection.filter = 0;
  c.bridge.bbm_clks = 0;
  return c;
}

/// One field set on the zero configuration must give exactly `word`.
template <typename Set, typename Word>
void Field(Set set, Word word_of, uint32_t word) {
  Config c = Zero();
  CHECK_EQ(word_of(c), 0U);
  set(c);
  CHECK_EQ(word_of(c), word);
}

/// `set` with `lo` and `hi` is accepted by `check`; one below and one above are not.
template <typename Check, typename Set>
void Limits(Check check, Set set, int64_t lo, int64_t hi) {
  for (const int64_t v : {lo - 1, lo, hi, hi + 1}) {
    if (v < 0 && lo == 0) {
      continue; // an unsigned field has no value below 0
    }
    Config c = BaseConfig();
    set(c, v);
    CHECK_EQ(check(c) == Error::Ok, (v >= lo) && (v <= hi));
  }
}

} // namespace

TEST_CASE("fields: the register table equals the register census") {
  CHECK_EQ(reg::kTable.size(), kCensus.size());
  for (std::size_t i = 0; i < kCensus.size(); ++i) {
    const Census& x = kCensus[i];
    const reg::RegInfo& row = reg::kTable[i];
    CHECK_EQ(row.address, x.address);
    CHECK(row.access == x.access);
    CHECK_EQ(row.is_output, x.output);
    // The census counts the width, or for a register of separate fields the bits in them.
    CHECK((std::bit_width(row.mask) == static_cast<int>(x.bits)) ||
          (std::popcount(row.mask) == static_cast<int>(x.bits)));
    if (x.has_reset) {
      CHECK_EQ(row.reset, x.reset);
    }
    CHECK_EQ(row.w1c != 0U, x.access == Access::Clear);
    CHECK_EQ(row.w1c & ~row.mask, 0U);
  }
}

TEST_CASE("fields: each status bit sets its own field and no other") {
  using detail::DecodeDriver;
  const auto drv = [](uint32_t raw) { return DecodeDriver(raw); };
#define DRV(field, bit) OnlyBit(drv, [](const DriverStatus& s) { return s.field; }, bit##U)
  DRV(s2vs_a, 12);
  DRV(s2vs_b, 13);
  DRV(stealth, 14);
  DRV(full_step, 15);
  DRV(stall, 24);
  DRV(over_temp, 25);
  DRV(over_temp_warning, 26);
  DRV(s2g_a, 27);
  DRV(s2g_b, 28);
  DRV(open_load_a, 29);
  DRV(open_load_b, 30);
  DRV(standstill, 31);
#undef DRV
  CHECK_EQ(DecodeDriver(0x03FFU).sg_result, 1023U);
  CHECK_EQ(DecodeDriver(0x001F0000U).cs_actual, 31U);
  const auto ramp = [](uint32_t raw) { return detail::DecodeRamp(raw); };
#define RAMP(field, bit) OnlyBit(ramp, [](const RampStatus& s) { return s.field; }, bit##U)
  RAMP(stop_left_active, 0);
  RAMP(stop_right_active, 1);
  RAMP(latch_left, 2);
  RAMP(latch_right, 3);
  RAMP(event_stop_left, 4);
  RAMP(event_stop_right, 5);
  RAMP(event_stop_stall, 6);
  RAMP(event_pos_reached, 7);
  RAMP(velocity_reached, 8);
  RAMP(position_reached, 9);
  RAMP(velocity_zero, 10);
  RAMP(zero_wait_active, 11);
  RAMP(second_move, 12);
  RAMP(stall, 13);
#undef RAMP
  const auto pins = [](uint32_t raw) { return detail::DecodeInputs(raw); };
#define PIN(field, bit) OnlyBit(pins, [](const InputPins& s) { return s.field; }, bit##U)
  PIN(refl_step, 0);
  PIN(refr_dir, 1);
  PIN(encb_dcen, 2);
  PIN(enca_dcin, 3);
  PIN(drv_enn, 4);
  PIN(encn_dco, 5);
  PIN(sd_mode, 6);
  PIN(swcomp_in, 7);
#undef PIN
  CHECK_EQ(detail::DecodeInputs(0x30000000U).version, 0x30U);
  const auto otp = [](uint32_t raw) { return detail::DecodeOtp(raw); };
  OnlyBit(otp, [](const OtpImage& s) { return s.s2_level_12; }, 5U);
  OnlyBit(otp, [](const OtpImage& s) { return s.bbm_clks_2; }, 6U);
  OnlyBit(otp, [](const OtpImage& s) { return s.tbl_01; }, 7U);
  CHECK_EQ(detail::DecodeOtp(0x1FFU).clock_trim, 31U);
  CHECK_EQ(detail::DecodeOtp(0x1FFU).raw, 0xFFU);
  const StealthChopState sc = detail::DecodeStealthChop(0x01FF00FFU, 0x00AB00CDU);
  CHECK_EQ(sc.scale_sum, 0xFFU);
  CHECK_EQ(sc.scale_auto, -1);
  CHECK_EQ(sc.ofs_auto, 0xCDU);
  CHECK_EQ(sc.grad_auto, 0xABU);
  CHECK_EQ(detail::DecodeStealthChop(0x00FF0000U, 0U).scale_auto, 255);
}

TEST_CASE("fields: a result nothing was read into reports nothing") {
  const DriverStatus d{};
  CHECK(!(d.s2vs_a || d.s2vs_b || d.stealth || d.full_step || d.stall || d.over_temp));
  CHECK(!(d.over_temp_warning || d.s2g_a || d.s2g_b || d.open_load_a || d.open_load_b));
  CHECK(!d.standstill && d.sg_result == 0U && d.cs_actual == 0U && d.raw == 0U);
  const GlobalStatus g{};
  CHECK(!(g.reset || g.drv_err || g.uv_cp));
  const RampStatus r{};
  CHECK(!(r.stop_left_active || r.stop_right_active || r.latch_left || r.latch_right));
  CHECK(!(r.event_stop_left || r.event_stop_right || r.event_stop_stall || r.event_pos_reached));
  CHECK(!(r.velocity_reached || r.position_reached || r.velocity_zero || r.zero_wait_active));
  CHECK(!(r.second_move || r.stall) && r.raw == 0U);
  const EncoderStatus e{};
  CHECK(!(e.n_event || e.deviation_warn));
  const InputPins p{};
  CHECK(!(p.refl_step || p.refr_dir || p.encb_dcen || p.enca_dcin || p.drv_enn || p.encn_dco));
  CHECK(!(p.sd_mode || p.swcomp_in) && p.version == 0U);
  const Offsets o{};
  CHECK(o.phase_a == 0 && o.phase_b == 0);
  const OtpImage t{};
  CHECK(!(t.s2_level_12 || t.bbm_clks_2 || t.tbl_01) && t.clock_trim == 0U && t.raw == 0U);
  const StealthChopState s{};
  CHECK(s.scale_sum == 0U && s.scale_auto == 0 && s.ofs_auto == 0U && s.grad_auto == 0U);
  const MicrostepCurrents m{};
  CHECK(m.cur_a == 0 && m.cur_b == 0);
  const Snapshot n{};
  CHECK(n.position == 0 && n.velocity == 0 && n.step_time == 0U && n.mscnt == 0U);
  const BeginReport b{};
  CHECK(!(b.sd_mode || b.uv_cp_seen || b.stall_latched));
  CHECK(b.version == 0U && b.advisories == 0U && b.current_run_ma == 0U && b.current_hold_ma == 0U);
}

TEST_CASE("fields: GCONF and CHOPCONF, one field at a time") {
  const auto g = [](const Config& c) { return detail::GconfWord(c, false); };
#define G(assign, bit) Field([](Config& c) { c.assign = true; }, g, 1U << bit##U)
  G(flags.recalibrate, 0);
  G(standstill.fast_standstill, 1);
  G(stealth.enable, 2);
  G(flags.multistep_filt, 3);
  G(flags.invert_direction, 4);
  G(diag.diag0_error, 5);
  G(diag.diag0_otpw, 6);
  G(diag.diag0_stall, 7);
  G(diag.diag0_step_output, 7);
  G(diag.diag1_stall, 8);
  G(diag.diag1_dir_output, 8);
  G(diag.diag1_index, 9);
  G(diag.diag1_on_state, 10);
  G(diag.diag1_steps_skipped, 11);
  G(diag.diag0_push_pull, 12);
  G(diag.diag1_push_pull, 13);
  G(thresholds.small_hysteresis, 14);
  G(flags.stop_input, 15);
#undef G
  CHECK_EQ(detail::GconfWord(Zero(), true), 1U << 16U);

  const auto w = [](const Config& c) { return detail::ChopconfWord(c, 0U); };
#define C(assign, value, word) Field([](Config& c) { c.assign = value; }, w, word)
  C(chopper.hstrt, 7, 7U << 4U);
  C(chopper.hend, 15, 15U << 7U);
  C(chopper.tbl, 3, 3U << 15U);
  C(chopper.high_fullstep, true, 1U << 18U);
  C(chopper.high_const_off, true, 1U << 19U);
  C(chopper.tpfd, 15, 15U << 20U);
  C(chopper.mres, Microsteps::Full, 8U << 24U);
  C(chopper.interpolate, true, 1U << 28U);
  C(chopper.double_edge, true, 1U << 29U);
  C(protection.disable_s2g, true, 1U << 30U);
  C(protection.disable_s2vs, true, 1U << 31U);
  C(chopper.tfd, 15, 0U); // SpreadCycle ignores the constant-off-time fields
  C(chopper.no_comparator, true, 0U);
#undef C
  Config off = Zero();
  off.chopper.mode = ChopperMode::ConstOffTime;
  CHECK_EQ(detail::ChopconfWord(off, 0U), 1U << 14U);
  off.chopper.tfd = 7; // fd2..0 in the HSTRT field
  CHECK_EQ(detail::ChopconfWord(off, 0U), (1U << 14U) | (7U << 4U));
  off.chopper.tfd = 8; // fd3 in bit 11
  CHECK_EQ(detail::ChopconfWord(off, 0U), (1U << 14U) | (1U << 11U));
  off.chopper.tfd = 0;
  off.chopper.offset = 15;
  CHECK_EQ(detail::ChopconfWord(off, 0U), (1U << 14U) | (15U << 7U));
  off.chopper.offset = 0;
  off.chopper.no_comparator = true;
  CHECK_EQ(detail::ChopconfWord(off, 0U), (1U << 14U) | (1U << 12U));
}

TEST_CASE("fields: the other word builders, one field at a time") {
  const units::CurrentPlan none{};
  units::CurrentPlan plan{};
  plan.irun = 31U;
  Standstill still{};
  still.hold_delay = 0;
  CHECK_EQ(detail::IholdIrunWord(plan, still, 0U), 31U << 8U);
  CHECK_EQ(detail::IholdIrunWord(none, still, 31U), 31U);
  still.hold_delay = 15;
  CHECK_EQ(detail::IholdIrunWord(none, still, 0U), 15U << 16U);

#define F(fn, expr, assign, value, word)                                                           \
  Field([](Config& c) { c.assign = value; }, [](const Config& c) { return detail::fn(expr); }, word)
#define PWM(a, v, word) F(PwmconfWord, c.stealth, stealth.a, v, word)
  PWM(ofs, 255, 255U);
  PWM(grad, 255, 255U << 8U);
  PWM(freq, 3, 3U << 16U);
  PWM(autoscale, true, 1U << 18U);
  PWM(autograd, true, 1U << 19U);
  PWM(freewheel, Freewheel::ShortHighSide, 3U << 20U);
  PWM(reg, 15, 15U << 24U);
  PWM(lim, 15, 15U << 28U);
#undef PWM
#define COOL(a, v, word)                                                                           \
  Field([](Config& c) { c.a = v; },                                                                \
        [](const Config& c) { return detail::CoolconfWord(c.cool, c.stall); }, word)
  COOL(cool.semin, 15, 15U);
  COOL(cool.seup, 3, 3U << 5U);
  COOL(cool.semax, 15, 15U << 8U);
  COOL(cool.sedn, 3, 3U << 13U);
  COOL(cool.min_quarter, true, 1U << 15U);
  COOL(stall.threshold, -1, 0x7FU << 16U);
  COOL(stall.threshold, -64, 0x40U << 16U);
  COOL(stall.filter, true, 1U << 24U);
#undef COOL
  F(DcctrlWord, c.dcstep, dcstep.dc_time, 1023, 1023U);
  F(DcctrlWord, c.dcstep, dcstep.dc_sg, 255, 255U << 16U);
  F(ShortconfWord, c.protection, protection.s2vs_level, 15, 15U);
  F(ShortconfWord, c.protection, protection.s2g_level, 15, 15U << 8U);
  F(ShortconfWord, c.protection, protection.filter, 3, 3U << 16U);
  F(ShortconfWord, c.protection, protection.long_delay, true, 1U << 18U);
  F(DrvconfWord, c.bridge, bridge.bbm_time, 24, 24U);
  F(DrvconfWord, c.bridge, bridge.bbm_clks, 15, 15U << 8U);
  F(DrvconfWord, c.bridge, bridge.ot_level, OtLevel::C120, 3U << 16U);
  F(DrvconfWord, c.bridge, bridge.drive_strength, 3, 3U << 18U);
  F(DrvconfWord, c.bridge, bridge.sense_filter, 3, 3U << 20U);
#define SW(a, bit) F(SwmodeWord, c.switches, switches.a, true, 1U << bit##U)
  SW(stop_left, 0);
  SW(stop_right, 1);
  SW(left_active_low, 2);
  SW(right_active_low, 3);
  SW(swap, 4);
  SW(latch_left_active, 5);
  SW(latch_left_inactive, 6);
  SW(latch_right_active, 7);
  SW(latch_right_inactive, 8);
  SW(latch_encoder, 9);
  SW(stop_on_stall, 10);
  SW(soft_stop, 11);
#undef SW
#define ENC(a, bit) F(EncmodeWord, c.encoder, encoder.a, true, 1U << bit##U)
  ENC(n_event.pol_a, 0);
  ENC(n_event.pol_b, 1);
  ENC(n_event.pol_n, 2);
  ENC(n_event.ignore_ab, 3);
  ENC(n_event.repeat, 4);
  ENC(n_event.once, 5);
  ENC(n_event.pos_edge, 6);
  ENC(n_event.neg_edge, 7);
  ENC(n_event.clear_counter, 8);
  ENC(n_event.latch_xactual, 9);
  ENC(scale.decimal, 10);
#undef ENC
#undef F
  MicrostepTable t{};
  t.w = {3, 0, 0, 0};
  t.x1 = 0;
  t.x2 = 0;
  t.x3 = 0;
  CHECK_EQ(detail::MslutselWord(t), 3U);
  t.w = {0, 3, 0, 0};
  CHECK_EQ(detail::MslutselWord(t), 3U << 2U);
  t.w = {0, 0, 3, 0};
  CHECK_EQ(detail::MslutselWord(t), 3U << 4U);
  t.w = {0, 0, 0, 3};
  CHECK_EQ(detail::MslutselWord(t), 3U << 6U);
  t.w = {0, 0, 0, 0};
  t.x1 = 1;
  t.x2 = 2;
  t.x3 = 3;
  CHECK_EQ(detail::MslutselWord(t), 0x03020100U);
  CHECK_EQ(detail::NodeconfWord(255U, 0U), 0xFFU);
  CHECK_EQ(detail::NodeconfWord(0U, 15U), 0xF00U);
}

TEST_CASE("fields: each MSLUT address takes its own word of the table") {
  Config c = BaseConfig();
  for (uint32_t i = 0; i < 8U; ++i) {
    c.table.words[i] = 0x11111111U * (i + 1U);
  }
  const units::CurrentPlan plan{};
  const detail::WordContext x{c, plan, false, false, false};
  for (uint32_t i = 0; i < 8U; ++i) {
    CHECK_EQ(detail::WordFor(x, static_cast<uint8_t>(0x60U + i)), 0x11111111U * (i + 1U));
  }
}

TEST_CASE("fields: Validate takes the first and last value of each field") {
  const auto clock = [](const Config& c) { return detail::ValidateClock(c); };
  const auto declared = [](const Config& c) { return detail::ValidateDeclared(c); };
  const auto chopper = [](const Config& c) { return detail::ValidateChopper(c); };
  const auto stealth = [](const Config& c) { return detail::ValidateStealth(c); };
  const auto thresholds = [](const Config& c) { return detail::ValidateThresholds(c); };
  const auto bridge = [](const Config& c) { return detail::ValidateBridge(c); };
  const auto ramp = [](const Config& c) { return detail::ValidateRamp(c); };
#define L(check, assign, lo, hi)                                                                   \
  Limits(check, [](Config& c, int64_t v) { c.assign = static_cast<decltype(c.assign)>(v); }, lo, hi)
  L(clock, uart.node, 0, 253);
  L(clock, uart.send_delay, 0, 15);
  L(clock, uart.baud, 9000, 750000); // fCLK / 16
  L(clock, spi.chain_length, 1, 8);
  L(declared, motor.rated_rms_ma, 1, 100000);
  L(declared, motor.max_rms_ma, 0, 100000);
  L(declared, motor.fullsteps_per_rev, 1, 1000000);
  L(declared, board.rsense_mohm, 1, 10000);
  L(declared, board.supply_mv, 10000, 55000);
  L(declared, current.run_ma, 1, 100000);
  L(declared, standstill.hold_delay, 0, 15);
  L(chopper, chopper.toff, 1, 15);
  L(chopper, chopper.tpfd, 0, 15);
  L(chopper, chopper.tfd, 0, 15);
  L(chopper, chopper.offset, 0, 15);
  L(stealth, stealth.freq, 0, 3);
  L(stealth, stealth.lim, 0, 15);
  L(stealth, stealth.reg, 1, 15); // autoscale on by default
  L(thresholds, thresholds.pwm, 0, 0xFFFFF);
  L(thresholds, cool.semax, 0, 15);
  L(thresholds, cool.seup, 0, 3);
  L(thresholds, cool.sedn, 0, 3);
  L(thresholds, stall.threshold, -64, 63);
  L(thresholds, dcstep.dc_time, 0, 1023);
  L(bridge, bridge.bbm_time, 0, 24);
  L(bridge, bridge.bbm_clks, 0, 15);
  L(bridge, bridge.drive_strength, 0, 3);
  L(bridge, bridge.sense_filter, 0, 3);
  L(bridge, protection.s2vs_level, 4, 15);
  L(bridge, protection.s2g_level, 2, 15);
  L(bridge, protection.filter, 0, 3);
  L(ramp, ramp.a1, 0, 0xFFFF);
  L(ramp, ramp.v1, 0, 0xFFFFF);
  L(ramp, ramp.amax, 0, 0xFFFF);
  L(ramp, ramp.dmax, 0, 0xFFFF);
  L(ramp, ramp.d1, 1, 0xFFFF);
  L(ramp, ramp.vstop, 1, 0x3FFFF);
  L(ramp, ramp.zero_wait, 0, 0xFFFF);
  L(ramp, ramp.vmax, 0, 0x7FFE00); // 2^23 - 512
#undef L

  Config c = BaseConfig();
  c.chopper.toff = 1;
  c.chopper.tbl = 1;
  CHECK(detail::ValidateChopper(c) != Error::Ok);
  c.chopper.tbl = 2;
  CHECK_EQ(detail::ValidateChopper(c), Error::Ok);
  c = BaseConfig();
  c.stealth.enable = true;
  c.standstill.power_down_delay = 1;
  CHECK(detail::ValidateStealth(c) != Error::Ok);
  c.standstill.power_down_delay = 2;
  CHECK_EQ(detail::ValidateStealth(c), Error::Ok);
  c = BaseConfig();
  c.thresholds.pwm = 100;
  c.thresholds.cool = 100;
  c.thresholds.high = 100;
  CHECK_EQ(detail::ValidateThresholds(c), Error::Ok);
  c.thresholds.cool = 101; // above TPWMTHRS
  CHECK(detail::ValidateThresholds(c) != Error::Ok);
  c.thresholds.cool = 99; // below THIGH
  CHECK(detail::ValidateThresholds(c) != Error::Ok);
}
