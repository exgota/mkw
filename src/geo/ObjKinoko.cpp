// Bouncy mushrooms of Mushroom Gorge. Class layout and most names from Pulsar (Objects/KCL/ExternalKCL/Kinoko.hpp).
#pragma legacy_struct_alignment off
#include <egg/math/eggMath.hpp>

#include "geo/ObjExternKcl.hpp"
#include "geo/ObjectCollidable.hpp"

extern "C" const EGG::Vector3f lbl_802A4148; // unit vector along z

namespace Audio {
class GroupBankRequester {
public:
  void requestLoad(u16 objId);
};
}
extern "C" Audio::GroupBankRequester* lbl_1_bss_4FB0;

/// The stem of a mushroom
static inline f32 multiply(f32 a, f32 b) { return a * b; }

class ObjKinokoNmCollider : public ObjectCollidable {
public:
  ObjKinokoNmCollider(const System::MapdataGeoObj& gobj, s16 kind) : ObjectCollidable(gobj), mKind(kind) {}
  virtual ~ObjKinokoNmCollider() {}
  virtual u32 getPropertiesBitfield() { return 0; }
  virtual void updateModelScale() {}
  virtual const char* getSubFileName() const { return mKind != 0 ? "kinoko_d_kuki" : "kinoko_kuki"; }
  // two overloads: the compiler lists them in reverse order
  virtual void vfEC(s32) {}
  virtual void vfEC() {}

  s16 mKind; // 0xb0, picks the texture
};


/// Mushroom that swells and shrinks a little
class ObjKinoko : public GeoObj::ObjExternKcl {
public:
  explicit ObjKinoko(const System::MapdataGeoObj& gobj);
  virtual ~ObjKinoko() {}

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return mKind != 0 ? "kinoko_d_r" : "kinoko_r"; }
  virtual void updateCollisionScale(u32 timeOffset) {}
  virtual void updateCurrentCollisionScale() {}
  virtual void move() = 0; // 0x150

protected:
  s16 mKind;                    // 0x104, picks the texture
  EGG::Vector3f mStartPosition; // 0x108
  EGG::Vector3f mStartScale;    // 0x114
  EGG::Vector3f mStartRotation; // 0x120
  ObjKinokoNmCollider* mStem;   // 0x12c
  s16 mSwellTime;               // 0x130
  s16 mSwellPause;              // 0x132
  s16 mSwellDuration;           // 0x134
  s16 mSwellPauseDuration;      // 0x136
  f32 mSwellAmplitude;          // 0x138
  u8 _13c[0x140 - 0x13c];
  f32 mSwellDecay;              // 0x140
  f32 mSwellFrequency;          // 0x144
  s16 mSwellCount;              // 0x148, half waves per cycle
};

/// Mushroom that moves up and down
class ObjKinokoUd : public ObjKinoko {
public:
  explicit ObjKinokoUd(const System::MapdataGeoObj& gobj);
  virtual ~ObjKinokoUd() {}

  virtual const char* getSubFileName() const { return _154 != 0 ? "kinoko_d_r" : "kinoko_r"; }
  virtual void updateCollisionScale(u32 timeOffset) {}
  virtual void updateCurrentCollisionScale() {}
  virtual void move();

private:
  s16 mTime;          // 0x14a
  s16 mPause;         // 0x14c
  s16 mPeriod;        // 0x14e
  s16 mPauseDuration; // 0x150
  s16 mAmplitude;     // 0x152
  s16 _154;
  f32 mFrequency;     // 0x158
};

/// Mushroom that sways from side to side
class ObjKinokoBend : public ObjKinoko {
public:
  explicit ObjKinokoBend(const System::MapdataGeoObj& gobj);
  virtual ~ObjKinokoBend() {}

  virtual void move();

private:
  EGG::Vector3f mBase; // 0x14c
  s16 mTime;           // 0x158
  s16 mPeriod;         // 0x15a
  f32 mMaxAngle;       // 0x15c
  s16 mStemLength;     // 0x160
  f32 mFrequency;      // 0x164
};

static inline f32 calcFrequency(f32 halfWaves, f32 halfTurn, s16 duration) {
  return (halfWaves * halfTurn) / duration;
}

ObjKinoko::ObjKinoko(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mKind(gobj.getSetting(0)), mStartPosition(mPosition), mStartScale(mScale),
      mStartRotation(getRotation()) {
  0.0f;
  mSwellPause = 0;
  mSwellCount = 6;
  mSwellDuration = 40;
  mSwellPauseDuration = 10;
  mSwellTime = managerIdx * managerIdx % mSwellDuration;
  mSwellAmplitude = 0.1f;
  mSwellFrequency = calcFrequency(mSwellCount, 3.1415927f, mSwellDuration);
  mSwellDecay = 0.0008f;
  mStem = new ObjKinokoNmCollider(gobj, mKind);
  mStem->init();
}

void ObjKinoko::onStart() { lbl_1_bss_4FB0->requestLoad(getId()); }

void ObjKinoko::update() {
  if (mSwellPause == 0) {
    mSwellTime++;
  }
  if (mSwellTime == mSwellDuration) {
    mSwellPause++;
  }
  if (mSwellPause > mSwellPauseDuration) {
    mSwellPause = 0;
  }
  if (mSwellTime > mSwellDuration) {
    mSwellTime = 0;
  }

  mSwellAmplitude = mSwellDecay * (mSwellDuration - mSwellTime);
  f32 scale = 1.0f + mSwellAmplitude * EGG::Mathf::sin(mSwellFrequency * mSwellTime);
  mDirtyFlags |= DIRTY_SCALE;
  mScale.x = scale;
  mScale.y = scale;
  mScale.z = scale;
  move();
}

ObjKinokoUd::ObjKinokoUd(const System::MapdataGeoObj& gobj)
    : ObjKinoko(gobj), mTime(gobj.getSetting(3)), mPause(0), mPeriod(gobj.getSetting(2)),
      mPauseDuration(gobj.getSetting(4)), mAmplitude(gobj.getSetting(1)) {
  if (mPeriod < 2) {
    mPeriod = 2;
  }
  mFrequency = 6.2831855f / mPeriod;
}

void ObjKinokoUd::move() {
  setPositionY(mStartPosition.y + mAmplitude * (1.0f + EGG::Mathf::cos(mFrequency * mTime)) / 2.0f);

  if (mPause == 0) {
    mTime++;
  }
  if (mTime == mPeriod / 2) {
    mPause++;
  }
  if (mPause > mPauseDuration) {
    mPause = 0;
  }
  if (mTime > mPeriod) {
    mTime = 0;
  }
}

ObjKinokoBend::ObjKinokoBend(const System::MapdataGeoObj& gobj)
    : ObjKinoko(gobj), mTime(gobj.getSetting(3)), mPeriod(gobj.getSetting(2)),
      mMaxAngle(multiply(gobj.getSetting(1), 0.017453292f)), mStemLength(gobj.getSetting(4)) {
  if (mPeriod < 2) {
    mPeriod = 2;
  }
  mFrequency = 6.2831855f / mPeriod;
  mBase = mStartPosition;
  mBase.y -= mStemLength;
}

void ObjKinokoBend::move() {
  EGG::Vector3f axis = Vec3_scale(lbl_802A4148, EGG::Mathf::sin(mFrequency * mTime));
  EGG::Vector3f angle = Vec3_scale(axis, mMaxAngle);
  EGG::Vector3f rotation = Vec3_add(mStartRotation, angle);
  setRotation(getTransform().multVector33(rotation));

  if (mTime++ >= mPeriod) {
    mTime = 0;
  }
}
