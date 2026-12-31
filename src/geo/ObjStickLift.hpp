#pragma once

#include "geo/ObjectCollidable.hpp"

/// The barrier of a toll gate on Moonview Highway, and its ticket. It opens when a kart or a car comes close and closes
/// again on its own.
class ObjStickLift : public ObjectCollidable {
public:
  explicit ObjStickLift(const System::MapdataGeoObj& gobj);
  virtual ~ObjStickLift() {}

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision();
  virtual void updateCollision() {
    if (mState == STATE_CLOSED) {
      ObjectCollidable::updateCollision();
    }
  }
  virtual f32 getCollisionDiameter() const;
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual void onNormalCollision(Kart::KartObjectProxy* kart) {}

  void open();

private:
  enum State {
    STATE_CLOSED = 0,
    STATE_OPENING = 1,
    STATE_CLOSING = 3,
  };

  /// Turns the barrier away from its start position
  void rotate(const EGG::Vector3f& rotation);

  s32 mState;                   // 0xb0
  u32 mAngle;                   // 0xb4, degrees
  EGG::Vector3f mStartRotation; // 0xb8
  EGG::Matrix34f mStartMatrix;  // 0xc4
};
static_assert(sizeof(ObjStickLift) == 0xf4);
