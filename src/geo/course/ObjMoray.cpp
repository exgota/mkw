#include "field/KCollision.hpp"

#include "field/MatrixUtil.hpp"
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"

/// A moray eel that swims along its route.
class ObjMoray : public ObjectCollidable {
public:
  explicit ObjMoray(const System::MapdataGeoObj& gobj);
  ~ObjMoray() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  u32 getDrawPriority() const override {
    if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == System::CHAIN_CHOMP_ROULETTE) {
      return 5;
    }
    return 12;
  }
  virtual bool vfEc() { return true; }
  void loadAnimations() override {
    const char* names[] = {"swim"};
    AnmType types[] = {ANM_TYPE_CHR};
    u8 blends[] = {false};
    linkAnimations(names, types, 1, blends);
  }

private:
  /// Turns `forward` a little towards the direction of the route.
  EGG::Vector3f turnToRoute(const EGG::Vector3f& forward);
  void setForward(const EGG::Vector3f& forward) {
    updateMatrix();
    setUpAndForward(Field::getColumn(mTransform, 1), forward);
  }

  static u32 sCount;

  u32 mIndex; // 0xb0
};
static_assert(sizeof(ObjMoray) == 0xb4);

#include "field/VectorDivide.hpp"
#include "field/VectorUtil.hpp"

using namespace Field;

static f32 sAnimationSpeed = 35.0f; // units per frame that the animation is made for
static f32 sTurnRate = 0.05f;
static f32 sAnimationRate = 1.0f;
s32 sMorayUnused = 0x7fffffff;

u32 ObjMoray::sCount;

ObjMoray::ObjMoray(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x82\xa4\x82\xc2\x82\xda") { // "utsubo" (moray eel)
  mIndex = sCount;
  sCount++;
}

ObjMoray::~ObjMoray() { sCount--; }

void ObjMoray::onStart() {
  setVisible(true);
  mRail->init(0, 0.0f);
  mRail->enablePerPointVelocities();
  setPosition(mRail->getCurPos());
  updateMatrix();
  setUpAndForward(getColumn(mTransform, 1), mRail->getCurTangentDir());
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

inline EGG::Vector3f ObjMoray::turnToRoute(const EGG::Vector3f& forward) {
  EGG::Vector3f direction = mRail->getCurTangentDir();
  return interpolate(forward, direction, sTurnRate);
}

void ObjMoray::update() {
  mRail->calc();
  setPosition(mRail->getCurPos());
  updateMatrix();
  EGG::Vector3f forward = turnToRoute(getColumn(mTransform, 2));
  setForward(forward);
  f32 rate = sAnimationRate * mRail->getSpeedPerFrame() / sAnimationSpeed;
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate);
}
