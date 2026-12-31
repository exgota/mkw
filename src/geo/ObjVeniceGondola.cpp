// Gondola, driver and wake.
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#include "geo/ObjMonte.hpp"
#include "geo/obj/EffectUtil.hpp"

extern "C" {
extern const char lbl_1_data_19CE8[], lbl_1_data_19CC8[];
extern const EGG::Vector3f lbl_802A4100, lbl_802A4148;
extern EGG::Vector3f lbl_1_bss_568C, lbl_1_bss_56A4;
int snprintf(char*, unsigned long, const char*, ...);
f32 getWaterHeight__13MapObjManagerFv();

#pragma explicit_zero_data on
f32 lbl_1_data_1B998 __attribute__((aligned(8))) = 210.0f;
#pragma explicit_zero_data reset
}

struct ModelView {
  u8 _00[0xec];
  EGG::Matrix34f* matrices;
};

#pragma legacy_struct_alignment off
class ObjVeniceGondolaDriver : public ObjMonte {
public:
  explicit ObjVeniceGondolaDriver(const System::MapdataGeoObj& gobj);
  virtual ~ObjVeniceGondolaDriver();
  virtual void onStart();
  virtual void update();
  virtual void loadCollision() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "monte_a"; }
  virtual const char* getBrresName() const { return "monte_a"; }

  EGG::Vector3f mGondolaDir; // 0xdc
};
static_assert(sizeof(ObjVeniceGondolaDriver) == 0xe8);

class ObjVeniceGondola : public ObjectCollidable {
public:
  explicit ObjVeniceGondola(const System::MapdataGeoObj& gobj);
  virtual ~ObjVeniceGondola();
  virtual void onStart();
  virtual void update();
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "venice_gondola"; }
  virtual const char* getBrresName() const { return "venice_gondola"; }

private:
  void updateDirection();
  inline void positionDriver();

  ObjVeniceGondolaDriver* mDriver; // 0xb0
  EGG::Vector3f mDirection;        // 0xb4
  EGG::Effect* mWake;              // 0xc0
  u32 mNode;                       // 0xc4
};
static_assert(sizeof(ObjVeniceGondola) == 0xc8);

extern "C" {
nw4r::math::VEC3 fn_1_258ECC(const EGG::Vector3f&, const EGG::Vector3f&, float) NEVER_INLINE;
}

ObjVeniceGondola::ObjVeniceGondola(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, nullptr) {
  mWake = new EGG::Effect("rk_venice_gondola", 0);
}

ObjVeniceGondola::~ObjVeniceGondola() {
  1.0f;
}

void ObjVeniceGondola::onStart() {
  mDriver = new ObjVeniceGondolaDriver(*mGobj);
  mDriver->init();
  mRail->init(0, sObjMonteZero[0]);
  mDirection = mRail->getCurTangentDir();
  char name[16];
  snprintf(name, sizeof(name), "hune");
  nw4r::g3d::ResMdl model = *(nw4r::g3d::ResMdl*)&mModel->mResMdl;
  mNode = model.GetResNode(name).GetID();
  update();
  updateModel();
}

extern "C" void fn_1_258B58() {}

inline void ObjVeniceGondola::positionDriver() {
  updateMatrix();
  EGG::Matrix34f rotation;
  for (int row = 0; row < 3; ++row) {
    for (int col = 0; col < 4; ++col) rotation(row, col) = mTransform(row, col);
  }
  rotation(0, 3) = lbl_802A4100.x;
  rotation(1, 3) = lbl_802A4100.y;
  rotation(2, 3) = lbl_802A4100.z;
  EGG::Vector3f offset = rotation.multVector(lbl_1_bss_568C);
  EGG::Vector3f position = Vec3_add(mPosition, offset);
  mDriver->setPosition(position);
}

void ObjVeniceGondola::update() {
  mRail->calc();
  const EGG::Vector3f& pos = mRail->getCurPos();
  setPosition(pos.x, pos.y, pos.z);
  setPositionY(getWaterHeight__13MapObjManagerFv());
  updateDirection();
  positionDriver();
  if (!isHiddenOnAllScreens(this)) {
    EGG::Matrix34f* matrices = ((ModelView*)mModel->mCurScnMdl->getScnMdlSimple())->matrices;
    nw4r::g3d::ResMdl model = *(nw4r::g3d::ResMdl*)&mModel->mResMdl;
    nw4r::g3d::ResNode node = model.GetResNode(mNode);
    if (!node.IsValid()) Panic(lbl_1_data_19CE8, 0x53, lbl_1_data_19CC8);
    u32 index = node.IsValid() ? ((const u32*)node.ptr())[4] : 0;
    mWake->create();
    mWake->setMtx(&matrices[index]);
    mWake->calc();
  } else {
    mWake->fade();
  }
}

static inline void assignDirection(EGG::Vector3f& direction, const nw4r::math::VEC3& value) {
  direction.x = value.x;
  direction.y = value.y;
  direction.z = value.z;
}

void ObjVeniceGondola::updateDirection() {
  EGG::Vector3f tangent = mRail->getCurTangentDir();
  assignDirection(mDirection, fn_1_258ECC(mDirection, tangent, 0.2f));
  mDirection.normalise();
  setUpVector(mDirection);
}

extern "C" nw4r::math::VEC3 fn_1_258ECC(const EGG::Vector3f& start, const EGG::Vector3f& end,
                                        f32 ratio) {
  EGG::Vector3f delta = VEC3_sub(end, start);
  EGG::Vector3f step = Vec3_scale(delta, ratio);
  EGG::Vector3f result = Vec3_add(start, step);
  return result;
}

KartReaction ObjVeniceGondola::onCollision(Kart::KartObjectProxy*, KartReaction kartReaction,
                                           ObjectReaction, EGG::Vector3f& push) {
  EGG::Vector3f normal = push;
  normal.normalise2();
  if (normal.y > 0.9f) return static_cast<KartReaction>(29);
  return kartReaction;
}

ObjVeniceGondolaDriver::ObjVeniceGondolaDriver(const System::MapdataGeoObj& gobj)
    : ObjMonte(gobj) {}

ObjVeniceGondolaDriver::~ObjVeniceGondolaDriver() {}

void ObjVeniceGondolaDriver::onStart() {
  ObjMonte::onStart();
  mGondolaDir = lbl_802A4148;
  mDirtyFlags |= 8;
  mScale.set(3.0f, 3.0f, 3.0f);
  EGG::Vector3f target(lbl_1_bss_56A4.x, mPosition.y, lbl_1_bss_56A4.z);
  EGG::Vector3f direction = VEC3_sub(target, mPosition);
  direction.normalise();
  setUpVector(direction);
  linkSound(0);
}

void ObjVeniceGondolaDriver::update() {
  EGG::Vector3f target(lbl_1_bss_56A4.x, mPosition.y, lbl_1_bss_56A4.z);
  EGG::Vector3f direction = VEC3_sub(target, mPosition);
  assignDirection(mGondolaDir, fn_1_258ECC(mGondolaDir, direction, 0.2f));
  mGondolaDir.normalise();
  setUpVector(mGondolaDir);
}

EGG::Vector3f lbl_1_bss_568C(1.8f, 470.0f, 2000.0f);
EGG::Vector3f lbl_1_bss_56A4(-1000.0f, sObjMonteZero[0], 1000.0f);
inline EGG::Vector3f::~Vector3f() {}
