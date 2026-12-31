#pragma once

#include "geo/ObjExternKcl.hpp"
#include "geo/obj/EffectList.hpp"

/// One of the numbered gates of a mission, that have to be driven through in order.
class ObjStarGate : public GeoObj::ObjExternKcl, private EffectList {
public:
  explicit ObjStarGate(const System::MapdataGeoObj& gobj);
  virtual ~ObjStarGate();

  virtual void onStart();
  virtual void update();
  virtual void loadModels();
  virtual void updateShadow();

  virtual bool isEnabled(u32 typeMask, u32* typeMaskOut);
  virtual bool onHit(u32 typeMask, u32* typeMaskOut);
  virtual bool isEnabledPush(u32 typeMask, u32* typeMaskOut);
  virtual bool onHitPush(u32 typeMask, u32* typeMaskOut);

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void vf150() {}
  virtual void updateShadowScale();

private:
  enum State { STATE_WAITING, STATE_SHOWN, STATE_ACTIVE, STATE_PASSED };
  enum { EFFECT_GATE, EFFECT_PASSED, EFFECT_COUNT };

  void setState(s32 state);

  static u16 sCount;
  static u16 sPassedNumber;
  static u16 sNextNumber;

  u16 mIndex;          // 0x10c
  u16 mNumber;         // 0x10e
  u16 mShownAfter;     // 0x110, the gate appears once the one with this number was passed
  s32 mState;          // 0x114
  u32 mStep;           // 0x118
  u32 mStateFrame;     // 0x11c
  bool mHasHighShadow; // 0x120
};
static_assert(sizeof(ObjStarGate) == 0x124);
