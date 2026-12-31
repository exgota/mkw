// Helpers for course objects with effects.
#pragma once

#include "geo/Object.hpp"
#include "geo/course/CourseRace.hpp"
#include "geo/course/EggEffect.hpp"

/// Effects of one player.
struct PlayerEffectsView {
  u8 _00[0xa8];
  bool mIsInLeaves;       // 0xa8
  bool mIsHitByPropeller; // 0xa9
  u8 _aa[0xad - 0xaa];
  bool mHasHitItembox;    // 0xad
  u8 _ae[0x100 - 0xae];
  EGG::Vector3f mItemboxPosition; // 0x100
};

struct EffectMgrView {
  u8 _00[0x68];
  PlayerEffectsView** mPlayers; // 0x68
};

inline PlayerEffectsView* getPlayerEffects(u8 playerIdx) {
  return ((EffectMgrView*)sInstance__Q27Effects3Mgr)->mPlayers[playerIdx];
}

/// Starts the oil effect of a kart.
extern "C" void fn_1_19AF88(PlayerEffectsView* effects);

/// True while no screen shows the object.
inline bool isHiddenOnAllScreens(Object* object) {
  return ((ClipInfoView*)object->getClipInfo())->isClippedOnAll(0x01010101) && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr);
}
