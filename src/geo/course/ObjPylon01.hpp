// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/Pylon01.hpp
#pragma once

#include "geo/ObjectCollidable.hpp"

namespace Field {
struct ColInfo;
}

/// A traffic cone. A slow kart pushes it aside, a fast one or an item sends it flying.
class ObjPylon01 : public ObjectCollidable {
public:
  enum State {
    STATE_STANDING,
    STATE_PUSHED,
    STATE_HIDDEN,
    STATE_APPEARING,
    STATE_VANISHING,
    STATE_FLYING,
  };

  /// In a race against a ghost every cone exists twice, so the ghost does not disturb the ones of the player.
  enum Kind {
    KIND_NORMAL,
    KIND_GHOST,
  };

  enum { NEIGHBOUR_COUNT = 2 };

  ObjPylon01(const System::MapdataGeoObj& gobj, u32 kind = KIND_NORMAL);
  virtual ~ObjPylon01() {}
  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels();
  virtual void loadAnimations();
  virtual u32 getDrawPriority() const;
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed);
  virtual void onNormalCollision(Kart::KartObjectProxy* kart);

private:
  bool checkCourse(const EGG::Vector3f& nextPosition, Field::ColInfo& colInfo, u32& typeMask);
  void pushAside(const EGG::Vector3f& push);
  void launch(Kart::KartObjectProxy* kart, EGG::Vector3f& push, f32 speed);
  void updateLight(u32* typeMask);
  u32 getStateFrames() const { return System::RaceManager::spInstance->timer - mStateStart; }
  void setState(s32 state) {
    mState = state;
    mStateStart = System::RaceManager::spInstance->timer;
  }

  s32 mState;                                // 0xb0
  f32 mColor;                                // 0xb4, frame of the colour animation
  ObjPylon01* mNeighbours[NEIGHBOUR_COUNT];  // 0xb8
  EGG::Vector3f mStartPosition;              // 0xc0
  EGG::Vector3f mStartScale;                 // 0xcc
  EGG::Vector3f mStartRotation;              // 0xd8
  u32 mStateStart;                           // 0xe4
  s32 mBounceCount;                          // 0xe8
  EGG::Vector3f mVelocity;                   // 0xec
  EGG::Vector3f mSpin;                       // 0xf8
  ObjPylon01* mGhostPylon;                   // 0x104
  s32 mKind;                                 // 0x108
  u8 _10c[0xc];
};
static_assert(sizeof(ObjPylon01) == 0x118);
