// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
/**
 * @file test_register_bits.cpp
 * @brief Every named bit and field of the register map at its position in the datasheet, and the
 * values of the register census the decoders and builders do not reach on their own.
 */
#include <cstdint>

#include "fixture.hpp"

using namespace tmc5160;

TEST_CASE("register bits sit at their datasheet positions") {
  CHECK(reg::kGconfRecalibrate == 0x00000001U);
  CHECK(reg::kGconfFastStandstill == 0x00000002U);
  CHECK(reg::kGconfEnPwmMode == 0x00000004U);
  CHECK(reg::kGconfMultistepFilt == 0x00000008U);
  CHECK(reg::kGconfShaft == 0x00000010U);
  CHECK(reg::kGconfDiag0Error == 0x00000020U);
  CHECK(reg::kGconfDiag0Otpw == 0x00000040U);
  CHECK(reg::kGconfDiag0Stall == 0x00000080U);
  CHECK(reg::kGconfDiag1Stall == 0x00000100U);
  CHECK(reg::kGconfDiag1Index == 0x00000200U);
  CHECK(reg::kGconfDiag1OnState == 0x00000400U);
  CHECK(reg::kGconfDiag1StepsSkipped == 0x00000800U);
  CHECK(reg::kGconfDiag0PushPull == 0x00001000U);
  CHECK(reg::kGconfDiag1PushPull == 0x00002000U);
  CHECK(reg::kGconfSmallHysteresis == 0x00004000U);
  CHECK(reg::kGconfStopEnable == 0x00008000U);
  CHECK(reg::kGconfDirectMode == 0x00010000U);
  CHECK(reg::kGconfTestMode == 0x00020000U);
  CHECK(reg::kGstatReset == 0x00000001U);
  CHECK(reg::kGstatDrvErr == 0x00000002U);
  CHECK(reg::kGstatUvCp == 0x00000004U);
  CHECK(reg::kIoinSdMode == 0x00000040U);
  CHECK(reg::kSwStopLeft == 0x00000001U);
  CHECK(reg::kSwStopRight == 0x00000002U);
  CHECK(reg::kSwPolLeft == 0x00000004U);
  CHECK(reg::kSwPolRight == 0x00000008U);
  CHECK(reg::kSwSwap == 0x00000010U);
  CHECK(reg::kSwLatchLeftActive == 0x00000020U);
  CHECK(reg::kSwLatchLeftInactive == 0x00000040U);
  CHECK(reg::kSwLatchRightActive == 0x00000080U);
  CHECK(reg::kSwLatchRightInactive == 0x00000100U);
  CHECK(reg::kSwLatchEncoder == 0x00000200U);
  CHECK(reg::kSwStopStall == 0x00000400U);
  CHECK(reg::kSwSoftStop == 0x00000800U);
  CHECK(reg::kRampStopLeftActive == 0x00000001U);
  CHECK(reg::kRampStopRightActive == 0x00000002U);
  CHECK(reg::kRampLatchLeft == 0x00000004U);
  CHECK(reg::kRampLatchRight == 0x00000008U);
  CHECK(reg::kRampEventStopLeft == 0x00000010U);
  CHECK(reg::kRampEventStopRight == 0x00000020U);
  CHECK(reg::kRampEventStopStall == 0x00000040U);
  CHECK(reg::kRampEventPosReached == 0x00000080U);
  CHECK(reg::kRampVelocityReached == 0x00000100U);
  CHECK(reg::kRampPositionReached == 0x00000200U);
  CHECK(reg::kRampVzero == 0x00000400U);
  CHECK(reg::kRampZeroWaitActive == 0x00000800U);
  CHECK(reg::kRampSecondMove == 0x00001000U);
  CHECK(reg::kRampStatusSg == 0x00002000U);
  CHECK(reg::kDrvS2vsA == 0x00001000U);
  CHECK(reg::kDrvS2vsB == 0x00002000U);
  CHECK(reg::kDrvStealth == 0x00004000U);
  CHECK(reg::kDrvFsActive == 0x00008000U);
  CHECK(reg::kDrvStallGuard == 0x01000000U);
  CHECK(reg::kDrvOt == 0x02000000U);
  CHECK(reg::kDrvOtpw == 0x04000000U);
  CHECK(reg::kDrvS2gA == 0x08000000U);
  CHECK(reg::kDrvS2gB == 0x10000000U);
  CHECK(reg::kDrvOlA == 0x20000000U);
  CHECK(reg::kDrvOlB == 0x40000000U);
  CHECK(reg::kDrvStst == 0x80000000U);
}

TEST_CASE("register fields cover their datasheet bits") {
  CHECK(reg::Toff::kMask == 0x0000000FU);
  CHECK(reg::Hstrt::kMask == 0x00000070U);
  CHECK(reg::Hend::kMask == 0x00000780U);
  CHECK(reg::Fd3::kMask == 0x00000800U);
  CHECK(reg::Disfdcc::kMask == 0x00001000U);
  CHECK(reg::Chm::kMask == 0x00004000U);
  CHECK(reg::Tbl::kMask == 0x00018000U);
  CHECK(reg::Vhighfs::kMask == 0x00040000U);
  CHECK(reg::Vhighchm::kMask == 0x00080000U);
  CHECK(reg::Tpfd::kMask == 0x00F00000U);
  CHECK(reg::Mres::kMask == 0x0F000000U);
  CHECK(reg::Intpol::kMask == 0x10000000U);
  CHECK(reg::Dedge::kMask == 0x20000000U);
  CHECK(reg::Diss2g::kMask == 0x40000000U);
  CHECK(reg::Diss2vs::kMask == 0x80000000U);
  CHECK(reg::Ihold::kMask == 0x0000001FU);
  CHECK(reg::Irun::kMask == 0x00001F00U);
  CHECK(reg::IholdDelay::kMask == 0x000F0000U);
  CHECK(reg::PwmOfs::kMask == 0x000000FFU);
  CHECK(reg::PwmGrad::kMask == 0x0000FF00U);
  CHECK(reg::PwmFreq::kMask == 0x00030000U);
  CHECK(reg::Freewheel::kMask == 0x00300000U);
  CHECK(reg::PwmReg::kMask == 0x0F000000U);
  CHECK(reg::PwmLim::kMask == 0xF0000000U);
  CHECK(reg::Semin::kMask == 0x0000000FU);
  CHECK(reg::Seup::kMask == 0x00000060U);
  CHECK(reg::Semax::kMask == 0x00000F00U);
  CHECK(reg::Sedn::kMask == 0x00006000U);
  CHECK(reg::Seimin::kMask == 0x00008000U);
  CHECK(reg::Sgt::kMask == 0x007F0000U);
  CHECK(reg::Sfilt::kMask == 0x01000000U);
  CHECK(reg::S2vsLevel::kMask == 0x0000000FU);
  CHECK(reg::S2gLevel::kMask == 0x00000F00U);
  CHECK(reg::ShortFilter::kMask == 0x00030000U);
  CHECK(reg::ShortDelay::kMask == 0x00040000U);
  CHECK(reg::Bbmtime::kMask == 0x0000001FU);
  CHECK(reg::Bbmclks::kMask == 0x00000F00U);
  CHECK(reg::Otselect::kMask == 0x00030000U);
  CHECK(reg::Drvstrength::kMask == 0x000C0000U);
  CHECK(reg::FiltIsense::kMask == 0x00300000U);
  CHECK(reg::NodeAddr::kMask == 0x000000FFU);
  CHECK(reg::SendDelay::kMask == 0x00000F00U);
  CHECK(reg::DcTime::kMask == 0x000003FFU);
  CHECK(reg::DcSg::kMask == 0x00FF0000U);
  CHECK(reg::StartSin::kMask == 0x000000FFU);
  CHECK(reg::StartSin90::kMask == 0x00FF0000U);
}
