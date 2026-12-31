#pragma legacy_struct_alignment off
// Piles of leaves. A fast kart scatters the leaves and can release an item.
#include "geo/course/ObjItemDropper.hpp"
#include "geo/obj/SphereTest.hpp"
#include "model/AnmDirector.hpp"
#include "kart/KartObjectProxy.hpp"

struct ItemView {
  u8 _00[0x50];
  EGG::Vector3f velocity;
  u8 _5c[0x10];
  u8 owner;
  u8 _6d[0xb];
  u32 flags;
  f32 speed() const {
    return EGG::Math<float>::sqrt(velocity.z * velocity.z +
        (velocity.x * velocity.x + velocity.y * velocity.y));
  }
};

extern "C" {
extern const EGG::Vector3f RKSystem_ey;
Util::Random* Object_getRaceinfoRandom();
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);
}

static s32 sRespawnFrames = 0x8A;
static f32 sMaxPower = 70.0f;
static f32 sPowerRange[2] = {25.0f, 100.0f};
static f32 sDropAngleRange[2] = {10.0f, 0.0f};

static inline f32 radiansPerDegree() { return 0.017453292f; }

class ObjKarehayama : public ObjItemDropper {
public:
  explicit ObjKarehayama(const System::MapdataGeoObj& gobj);
  ~ObjKarehayama() override;

  void onStart() override;
  const char* getSubFileName() const override { return getParameter()->data.AssetsListing; }
  const char* getBrresName() const override { return getParameter()->data.AssetsListing; }
  void loadShadow() override;
  void onNormalCollision(Kart::KartObjectProxy*) override {}
  void loadEffects() override;
  void respawn() override;
  void dropItem(u8 playerIdx, const EGG::Vector3f& speed) override;
  void createBreakEffect() override;
  void onNormalHit(Kart::KartObjectProxy* kart) override;
  void onImperviousHit(Kart::KartObjectProxy* kart) override;
  void onNormalItemHit(Item::ItemObj* item, const EGG::Vector3f& speed) override;
  void onImperviousItemHit(Item::ItemObj* item, const EGG::Vector3f& speed) override;

  virtual u32 vf114() { return 1; }
  virtual void createCollisionEffectSoft(f32 speed);
  virtual void createCollisionEffect();

  void loadAnimations() override {
    static const char name[12] = "karehayama";
    const char* names[] = {name};
    AnmType types[] = {ANM_TYPE_CLR};
    u8 blends[] = {0};
    linkAnimations(names, types, 1, blends);
  }

  void hide() {
    setVisible(false);
    mState = STATE_BROKEN;
    disableCollision();
  }

  EGG::Effect* mLeaves;
  EGG::Effect* mDust;
};

static_assert(sizeof(ObjKarehayama) == 0xc8);

ObjKarehayama::ObjKarehayama(const System::MapdataGeoObj& gobj)
    : ObjItemDropper(gobj) {}

ObjKarehayama::~ObjKarehayama() {
  1.0f;
}

void ObjKarehayama::onStart() {
  ObjItemDropper::onStart();
  mModel->mAnmDirector->play(0, 0.0f, 100.0f);
  linkSound(0);
}

void ObjKarehayama::loadEffects() {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
    mLeaves = new EGG::Effect("rk_karehayamaS", 0);
    mDust = new EGG::Effect("rk_karehayama0S", 0);
  } else {
    mLeaves = new EGG::Effect("rk_karehayama", 0);
    mDust = new EGG::Effect("rk_karehayama0", 0);
  }
}

void ObjKarehayama::createCollisionEffectSoft(f32 speed) {
  f32 power = sPowerRange[0] + (sMaxPower - sPowerRange[0]) * speed;
  mLeaves->create();
  updateMatrix();
  mLeaves->setMtx(&mTransform);
  mLeaves->setPowerSpecDir(power);
  mLeaves->calc();
  startNewSoundLimited(0x2e7, 0.0f);
}

void ObjKarehayama::createCollisionEffect() {
  mDust->create();
  updateMatrix();
  mDust->setMtx(&mTransform);
  mDust->calc();
}

void ObjKarehayama::createBreakEffect() {}

void ObjKarehayama::respawn() {
  ObjItemDropper::respawn();
  mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  mShadowModel->prepareAllAnimations();
}

void ObjKarehayama::dropItem(u8 player, const EGG::Vector3f& speed) {
  EGG::Matrix34f rotation;
  f32 angle = Object_getRaceinfoRandom()->nextF32(sDropAngleRange[0]) - sDropAngleRange[0] / 2.0f;
  rotation.setAxisRotation(RKSystem_ey, angle * radiansPerDegree());
  EGG::Vector3f rotated;
  PSMTXMultVec(rotation.mtx, (const Vec*)&speed, (Vec*)&rotated);
  ObjItemDropper::dropItem(player, rotated);
}

void ObjKarehayama::onNormalHit(Kart::KartObjectProxy* kart) {
  if (kart->getSpeedRatioCapped() > 0.4f) {
    dropItem(kart->getPlayerIdx(), *playerPointers_getSpeed(kart));
  } else {
    hide();
  }
  createCollisionEffectSoft(kart->getSpeedRatioCapped());
  createCollisionEffect();
  mRespawnTimer = sRespawnFrames;
}

void ObjKarehayama::onImperviousHit(Kart::KartObjectProxy* kart) {
  if (kart->isGhost() && !System::RaceConfig::spInstance->isTimeAttackReplay()) return;
  if (kart->getSpeedRatioCapped() > 0.4f && !MapObjManager::spInstance->mIsTimeTrial) {
    dropItem(kart->getPlayerIdx(), *playerPointers_getSpeed(kart));
  } else {
    hide();
  }
  createCollisionEffectSoft(kart->getSpeedRatioCapped());
  createCollisionEffect();
  mRespawnTimer = sRespawnFrames;
}

void ObjKarehayama::onNormalItemHit(Item::ItemObj* itemObj, const EGG::Vector3f& speed) {
  ItemView* item = (ItemView*)itemObj;
  EGG::Vector3f velocity = VEC3_fromNeg(speed);
  u8 owner = !(item->flags & 0x8000) ? (u8)item->owner : (u8)12;
  dropItem(owner, velocity);
  item->speed();
  createCollisionEffect();
  mRespawnTimer = sRespawnFrames;
  startNewSoundLimited(0x2e7, 0.0f);
}

void ObjKarehayama::onImperviousItemHit(Item::ItemObj* itemObj, const EGG::Vector3f&) {
  ItemView* item = (ItemView*)itemObj;
  hide();
  item->speed();
  createCollisionEffect();
  mRespawnTimer = sRespawnFrames;
  startNewSoundLimited(0x2e7, 0.0f);
}

void ObjKarehayama::loadShadow() {
  mShadowModel = new ShadowModelDirector(getClipInfo(), 0, 0);
  ShadowModelManager::spInstance->insertModel(mShadowModel);
  mShadowModel->load("karehayama-shadow", mResFile, nullptr);
  mShadowModel->linkAnimation(0, mResFile, "karehayama-shadow", ANM_TYPE_CHR, false, nullptr, 9);
  mShadowModel->prepareAllAnimations();
}
