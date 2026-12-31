#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <rvl/kpad/kpad.h>

namespace System {

struct KPadRaceInputState;

//! @brief Turns Wii Remote motion into race inputs.
class MotionController {
public:
  MotionController();

  void reset(bool driftIsAuto);
  void calcFreestyle(KPadRaceInputState* raceInputState,
                     const KPADStatus* kpadStatus, u32 unused);
  void calcCore(KPadRaceInputState* raceInputState,
                const KPADStatus* kpadStatus, u32 unused);

  u8 _00[0x94];
};

static_assert(sizeof(MotionController) == 0x94);

} // namespace System
