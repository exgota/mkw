// Fence that sinks or rises once at a fixed time of the race. Class layout worked out from the game.
#pragma legacy_struct_alignment off
#include <nw4r/math/mathTypes.hpp>

#include "geo/ObjExternKcl.hpp"

namespace nw4r {
namespace math {
f32 CosFIdx(f32 index);
}
}

class ObjSaku : public GeoObj::ObjExternKcl {
public:
  explicit ObjSaku(const System::MapdataGeoObj& gobj);
  virtual ~ObjSaku() {}

  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }

private:
  f32 calcHeight(s32 time);

  f32 mStartHeight;    // 0x104
  s32 mSetting2;       // 0x108
  bool mIsPastMiddle;  // 0x10c
  bool mHasArrived;    // 0x10d
};

static s16 sFenceStartTime = 900;
static s16 sFenceDuration = 120;
static f32 sFenceDistance = 1000.0f;

ObjSaku::ObjSaku(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj) {
  0.0f;
  sFenceStartTime = gobj.getSetting(0);
  sFenceDistance = gobj.getSetting(1);
  mSetting2 = gobj.getSetting(2);
  mStartHeight = mPosition.y;
  mIsPastMiddle = true;
  mHasArrived = false;
}

void ObjSaku::update() {
  s32 time = System::RaceManager::spInstance->timer;
  if (time < sFenceStartTime + sFenceDuration / 2) {
    if (mIsPastMiddle) {
      mIsPastMiddle = false;
    }
  } else if (!mIsPastMiddle) {
    mIsPastMiddle = true;
  }

  EGG::Matrix34f transform = getTransform();
  transform(1, 3) = calcHeight(time);
  setTransformAndPosition(transform);
}

f32 ObjSaku::calcHeight(s32 time) {
  if (time <= sFenceStartTime) {
    return mStartHeight;
  }
  if (sFenceStartTime + sFenceDuration <= time) {
    if (!mHasArrived) {
      startNewSoundLimited(0x308, 0.0f);
      mHasArrived = true;
    }
    return mStartHeight + sFenceDistance;
  }

  holdSoundLimited(0x307, 0.0f);
  time -= sFenceStartTime;
  f32 progress = time % sFenceDuration;
  f32 angle = 3.1415927f * (progress - 0.5f) / sFenceDuration;
  f32 cosine = nw4r::math::CosFIdx(40.743664f * angle);
  return mStartHeight + 0.5 * sFenceDistance * (1.0f - cosine);
}
