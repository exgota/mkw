// Rotating arms and rings of fire share the same fireball object.
#pragma legacy_struct_alignment off
#include <egg/core/eggBuffer.hpp>
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/SphereTest.hpp"
#include "model/AnmDirector.hpp"

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f&, int);
}

extern "C" {
void rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f&, EGG::Vector3f&, f32);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f&, const EGG::Vector3f&);
f32 lbl_1_data_1B570[2] = {8.0f, 5.0f};
}

class FireBall;

namespace EGG {
template <> inline void TBuffer<FireBall*>::errRangeOver() {}
}

class ObjFireBar : public ObjectCollidable {
public:
  ObjFireBar(const System::MapdataGeoObj& gobj);
  void onStart() override;
  void fn_1_257A4C();
  void update() override;

  u32 getPropertiesBitfield() override { return 1; }
  const char* getSubFileName() const override {
    if (getId() == 0x195) {
      return "WLfirebarGC";
    }
    return "koopaFirebar";
  }
  const char* getBrresName() const override {
    if (getId() == 0x195) {
      return "WLfirebarGC";
    }
    return "koopaFirebar";
  }

  EGG::TBuffer<FireBall*> balls;
  int count;
  int arms;
  float speed;
  float angle;
  EGG::Vector3f axis, radial;
};

class ObjFireRing : public ObjectCollidable {
public:
  ObjFireRing(const System::MapdataGeoObj& gobj);
  void onStart() override;
  void fn_1_258050();
  void update() override;

  u32 getPropertiesBitfield() override { return 1; }
  void loadModels() override {}
  void loadAnimations() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  EGG::TBuffer<FireBall*> balls;
  int count;
  float speed;
  float angle;
  EGG::Vector3f axis, radial;
  float amplitude, phase;
};

class FireBall : public ObjectCollidable {
public:
  FireBall(const System::MapdataGeoObj& gobj);
  void onStart() override;
  void update() override;

  u32 getPropertiesBitfield() override { return 1; }
  const char* getSubFileName() const override { return "fireBPlane"; }
  const char* getBrresName() const override { return "WLfirebarGC"; }
  void loadAnimations() override {
    static const char fire[] __attribute__((aligned(4))) = "fireBPlane";
    const char* names[] = {fire};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    u8 blends[] = {0};
    linkAnimations(names, types, 1, blends);
  }

  u32 unkB0;
  float radius;
  float phase;
};

static inline float radiansPerDegree() { return 0.017453292f; }

ObjFireBar::ObjFireBar(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, nullptr) {
  100.0f;
  1.0f;
  360.0f;
  1.5707964f;
  int numArms = mGobj->getSetting(3);
  arms = numArms ? numArms : 1;
  int length = mGobj->getSetting(0);
  count = !length ? 1 : length * arms;
  speed = mGobj->getSetting(1);
  float spacing = mGobj->getSetting(2) * 100.0f;
  balls.allocate(count, 0);
  for (int i = 0; i < count; i++) {
    FireBall* ball = new FireBall(gobj);
    balls(i) = ball;
    balls(i)->init();
    float step = (float)i / arms;
    float distance = (step >= 0.0f ? (int)step : (int)step - 1) + 1.0f;
    balls(i)->radius = distance * spacing;
    float ph = (360.0f / arms) * (i % arms);
    balls(i)->phase = ph;
  }
  EGG::Matrix34f rotation;
  rotation.makeR(getRotation());
  axis = Field::getColumn(rotation, 2);
  axis.normalise();
  EGG::Vector3f x(1.0f, 0.0f, 0.0f);
  EGG::Vector3f normal = axis;
  rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(x, normal, 1.5707964f);
  radial = VEC3_fromCross(axis, normal);
  radial.normalise();
}

void ObjFireBar::onStart() {
  angle = 0.0f;
  linkSound(0);
}

void ObjFireBar::fn_1_257A4C() {}

void ObjFireBar::update() {
  angle += speed / 60.0f;
  if (angle > 360.0f) angle -= 360.0f;
  else if (angle < 0.0f) angle += 360.0f;
  for (int i = 0; i < count; ++i) {
    EGG::Vector3f offset = Vec3_scale(radial, balls(i)->radius);
    f32 ph = balls(i)->phase;
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(axis, offset, (angle + ph) * radiansPerDegree());
    EGG::Vector3f position = Vec3_add(mPosition, offset);
    balls(i)->setPosition(position);
  }
  holdSoundLimited(0x1f0, 0.0f);
}

ObjFireRing::ObjFireRing(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, nullptr) {
  int n = mGobj->getSetting(0);
  count = n ? n : 1;
  speed = mGobj->getSetting(1);
  float radius = mGobj->getSetting(3) * 100.0f;
  balls.allocate(count, 0);
  for (int i = 0; i < count; i++) {
    FireBall* ball = new FireBall(gobj);
    balls(i) = ball;
    balls(i)->init();
    balls(i)->radius = radius;
    float ph = i * (360.0f / count);
    balls(i)->phase = ph;
  }
  EGG::Matrix34f rotation;
  rotation.makeR(getRotation());
  axis = Field::getColumn(rotation, 2);
  axis.normalise();
  EGG::Vector3f x(1.0f, 0.0f, 0.0f);
  EGG::Vector3f normal = axis;
  rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(x, normal, 1.5707964f);
  radial = VEC3_fromCross(axis, normal);
  radial.normalise();
  amplitude = mGobj->getSetting(2) * 0.1f;
  loadSound();
}

void ObjFireRing::onStart() {
  angle = 0.0f;
  linkSound(0);
}

void ObjFireRing::fn_1_258050() {}

static inline void setBallPosition(ObjFireRing* self, int i, const EGG::Vector3f& offset) {
  EGG::Vector3f position = Vec3_add(self->mPosition, offset);
  self->balls(i)->setPosition(position);
}

static inline void moveBall(ObjFireRing* self, int i, const EGG::Vector3f& offset) { setBallPosition(self, i, offset); }

void ObjFireRing::update() {
  phase += 1.0f;
  float change = amplitude * EGG::Math<float>::sin(phase * radiansPerDegree());
  angle += speed / 60.0f;
  if (angle > 360.0f) angle -= 360.0f;
  else if (angle < 0.0f) angle += 360.0f;
  for (int i = 0; i < count; ++i) {
    EGG::Vector3f offset = Vec3_scale(Vec3_scale(radial, balls(i)->radius), 1.0f + change);
    f32 ph = balls(i)->phase;
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(axis, offset, (angle + ph) * radiansPerDegree());
    moveBall(this, i, offset);
  }
  holdSoundLimited(0x1ef, 0.0f);
}

FireBall::FireBall(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "fireBall") {}

void FireBall::onStart() { mModel->mAnmDirector->play(0, 0.0f, 1.0f); }

void FireBall::update() {}
