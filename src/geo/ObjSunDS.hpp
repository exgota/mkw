#pragma once

#include "geo/obj/MapObjProjectile.hpp"

class ObjSunDS : public Objects::MapObjShooter, public StatePtmfTrigger<ObjSunDS> {
public:
  enum State { STATE_STILL, STATE_REVOLVING };

  explicit ObjSunDS(const System::MapdataGeoObj& gobj);
  ~ObjSunDS() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadAnimations() override {
    const char* names[1] = {"sunDS"};
    AnmType types[1] = {ANM_TYPE_CHR};
    linkAnimations(names, types, 1, nullptr);
  }
  virtual u32 getAnimationCount() { return 1; }
  s32 getShotPoint() override {
    s32 pointIdx = -1;
    if (mCurrentState == STATE_STILL && mThrowDelay == mStateFrames) {
      pointIdx = mRail->mCurrPointIdx;
    }
    return pointIdx;
  }

  void enterStill();
  void calcStill();
  void calcPulse(u32 frame);
  void enterRevolving();
  void calcRevolving();

  void calcRail();
  void calcPosition();
  void initThrow();
  void checkStop();

  f32 mRevolutionSpeed; // 0xd0
  s32 mStartFrame;      // 0xd4, the sun does not move before this frame
  s16 mThrowDelay;      // 0xd8
  u32 mStillDuration;   // 0xdc

  // While it stands still the sun swells, shrinks and settles again.
  f32 mPulse;        // 0xe0, current scale
  u32 mSwellFrame;   // 0xe4
  u32 mShrinkFrame;  // 0xe8
  u32 mSettleFrame;  // 0xec
  u32 mEndFrame;     // 0xf0
  f32 mSettlePeriod; // 0xf4
  f32 mMaxPulse;     // 0xf8
  f32 mMinPulse;     // 0xfc

  static StatePtmfTrigger<ObjSunDS>::Entry sStates[2];
};
static_assert(sizeof(ObjSunDS) == 0x100);
