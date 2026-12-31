#include "geo/ObjStickLift.hpp"

#include "field/ObjectCollisionCylinder.hpp"
#include "geo/obj/SphereTest.hpp"

extern "C" {
extern const EGG::Vector3f RKSystem_ex;
extern const EGG::Vector3f lbl_802A4148; // ez
}

ObjStickLift::ObjStickLift(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj), mState(STATE_OPENING), mAngle(5), mStartRotation(getRotation()) {
  mStartMatrix.makeR(getRotation());

  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::MOONVIEW_HIGHWAY) {
    registerManagedObject();
  }
}

// K_sticklift00 and Ksticketc
static const s32 sObjectIds[] = {0x148, 0x164};

void ObjStickLift::loadCollision() {
  mCollision = new Field::ObjectCollisionCylinder(1.05f * getCollisionSizeX(), getCollisionSizeY(),
                                                  EGG::Vector3f(675.0f, 0.0f, 0.0f));
  setRotation(Vec3_add(mStartRotation, Vec3_fromScale(RKSystem_ex, 1.5707964f)));
}

void ObjStickLift::onStart() {
  while (mAngle != 0) {
    update();
    updateModel();
  }

  mState = STATE_CLOSED;
  linkSound(0);
}

inline void ObjStickLift::rotate(const EGG::Vector3f& rotation) {
  EGG::Matrix34f mtx;
  mtx.makeR(rotation);
  mStartMatrix.multiplyTo(mtx, mtx);
  setTransform(mtx);
}

void ObjStickLift::update() {
  switch (mState) {
  case STATE_OPENING:
    if (mAngle == 0) {
      u16 id = getId();
      if (id == sObjectIds[1]) {
        startSoundLimited(0x2dc, 0.0f);
      } else if (id == sObjectIds[0]) {
        startSoundLimited(0x2b3, 0.0f);
      }
    }
    if (mAngle < 90) {
      mAngle += 5;
      rotate(Vec3_div(Vec3_scale(Vec3_scale(lbl_802A4148, 3.1415927f), mAngle), 180.0f));
    } else {
      mState = STATE_CLOSING;
    }
    break;
  case STATE_CLOSING:
    if (mAngle != 0) {
      mAngle -= 5;
      rotate(Vec3_div(Vec3_scale(Vec3_scale(lbl_802A4148, 3.1415927f), mAngle), 180.0f));
    }
    break;
  }
}

#include "field/VectorDivide.hpp"

KartReaction ObjStickLift::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                       ObjectReaction objectReaction, EGG::Vector3f& push) {
  open();
  return kartReaction;
}

void ObjStickLift::open() {
  if (mState != STATE_OPENING) {
    mState = STATE_OPENING;
  }
}

f32 ObjStickLift::getCollisionDiameter() const { return 2.0f * ObjectCollidable::getCollisionDiameter(); }
