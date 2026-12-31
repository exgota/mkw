// Class and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Effect/ItemEffects.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

namespace Effects {

// The effects of all item objects. idx is the effect number of the object.
class Items {
public:
  // Trail of a sliding shell. delta is its way since the last frame and age counts frames.
  void updateKouraGreen(s32 idx, const EGG::Vector3f& pos, f32 scale, const EGG::Vector3f& delta,
                        s32 age, bool isVisible);
  void fadeKouraGreen(s32 idx);
  void killKouraGreen(s32 idx);
  void createKouraGreenBreak(const EGG::Vector3f& pos, f32 scale);
  void updateKouraRed(s32 idx, const EGG::Vector3f& pos, f32 scale, const EGG::Vector3f& delta,
                      s32 age, bool isVisible);
  void fadeKouraRed(s32 idx);
  void killKouraRed(s32 idx);
  void createKouraRedBreak(const EGG::Vector3f& pos, f32 scale);
  // The player is the one the shell goes for, or -1.
  void updateKouraTogezo(s32 idx, const EGG::Vector3f& pos, const EGG::Vector3f& speed, s32 age,
                         bool isVisible, const EGG::Matrix34f& mtx, bool isNearTarget,
                         s32 playerIdx, f32 scale);
  void fadeKouraTogezo(s32 idx);
  void killKouraTogezo(s32 idx);
  void createKouraTogezoExplosion(const EGG::Vector3f& pos);
  // color: 0 without teams, 1 for the red and 2 for the blue one
  void createBombExplosion(const EGG::Vector3f& pos, f32 scale, s32 color);
  void updateBombFuse(s32 idx, const EGG::Matrix34f& mtx);
  void fadeBombFuse(s32 idx);
  void createDisappear(const EGG::Vector3f& pos);
  void createBanana(const EGG::Matrix34f& mtx, f32 scale);
};

class Player;

class Mgr {
public:
  static Mgr* sInstance;

  void init(u32 sceneId);
  void reset();

  u8 _00[0x14];
  bool mHasWater;    // 0x14
  u32 _18;
  f32 mWaterHeight;  // 0x1c
  u8 _20[0x68 - 0x20];
  Player** mPlayers; // 0x68
  u8 _6c[0x74 - 0x6c];
  Items* mItems;     // 0x74
};

} // namespace Effects
