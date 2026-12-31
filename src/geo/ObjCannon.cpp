// Cannons that launch karts: the barrel, the ghost ship's ring of stars and the tree.

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "kart/KartState.hpp"
#include "model/AnmDirector.hpp"

#pragma opt_common_subs off

extern "C" void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect*, const EGG::Matrix34f&);
extern "C" int strcmp(const char* a, const char* b);

extern "C" void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
    const void* model, EGG::Matrix34f* out, s32 type, u32 nodeIdx);

/// Sound actor of a kart.
struct KartSoundActor : public Audio::LinkedRaceActor {
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual void vf9c();
  virtual void vfa0();
  virtual void vfa4();
  virtual void vfa8();
  virtual void vfac();
  virtual void vfb0();
  virtual void vfb4();
  virtual void vfb8();
  virtual void vfbc();
  virtual void vfc0();
  virtual void vfc4();
  virtual void vfc8();
  virtual void vfcc();
  virtual void vfd0();
  virtual void vfd4();
  virtual void vfd8();
  virtual void vfdc();
  virtual BOOL startCannonSound(u32 soundId, f32 volume); // 0xe0

  u8 _20[0xe0 - 0x20];
  bool mIsLocal; // 0xe0
};

/// Which music plays; 0x32 to 0x34 are the race end jingles.
struct RaceMusicView {
  u8 _00[0x10];
  u32 mState; // 0x10

  bool isEnding() const { return mState - 0x32 <= 2; }
};

extern RaceMusicView* sInstance__Q25Audio14RaceRSARPlayer;


class ObjDonkyCannon : public ObjectCollidable {
public:
  enum Kind { KIND_BARREL, KIND_BARREL_GC, KIND_TREE, KIND_STAR_RING };

  explicit ObjDonkyCannon(const System::MapdataGeoObj& gobj);
  ~ObjDonkyCannon() override;

  void onStart() override;
  void update() override;
  void loadAnimations() override;
  u32 getDrawPriority() const override;
  u32 getPropertiesBitfield() override;
  virtual u32 getAnimationCount();

  void shoot();
  void processKart(Kart::KartObject* kart, bool& isShooting) {
    u32 isStarting = (kart->kartState()->field(1) >> (Kart::KART_FLAG_CANNON_START - 32)) & 1;
    if (mKind == KIND_STAR_RING && isStarting) {
      KartSoundActor* sound = (KartSoundActor*)kart->kartSnd();
      if (sound->mIsLocal) {
        if (sound->startCannonSound(0x2f9, mVolume)) {
          mHasPlayedSound = true;
        }
        if (mVolume < 3) {
          mVolume++;
        }
        mVolumeTimer = 80;
      }
    }
    isShooting |= isStarting;
  }
  nw4r::g3d::ResMdl getResMdl() const { return *(nw4r::g3d::ResMdl*)&mModel->mResMdl; }
  u32 getNodeIdx(const char* name) {
    nw4r::g3d::ResMdl resMdl = *(nw4r::g3d::ResMdl*)&mModel->mResMdl;
    return resMdl.GetResNode(name).GetID();
  }

  AnmHolder* getChrAnm() const { return mModel->getAnmDirector()->getActive(ANM_TYPE_CHR); }
  bool isAnmAtStart() const { return getChrAnm()->mIdx == 0 && getChrAnm()->getFrame() == 0.0f; }
  bool canShoot() const { return isAnmAtStart() && mIdx == 0; }
  bool isWaiting() const { return getChrAnm()->mIdx == 1 && mIdx == 0; }

  EGG::Matrix34f mBarrelMtx; // 0xb0
  s32 mKind;                 // 0xe0
  f32 mShotFrames;           // 0xe4
  u8 mIdx;                   // 0xe8, only the first cannon moves
  bool mIsHidden;            // 0xe9
  u16 mVolumeTimer;          // 0xea
  u16 mVolume;               // 0xec, rises with every shot in a row
  bool mHasPlayedSound;      // 0xee

  // The counter occupies an eight-byte slot in the original BSS.
  struct Counter { u8 value; } __attribute__((aligned(8)));
  static Counter sCount;
};
static_assert(sizeof(ObjDonkyCannon) == 0xf0);

ObjDonkyCannon::Counter ObjDonkyCannon::sCount;

ObjDonkyCannon::ObjDonkyCannon(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f; // left over from a header function
  1.0f;
  if (strcmp(getName(), "DonkyCannon_wii") == 0) {
    mKind = KIND_BARREL;
  } else if (strcmp(getName(), "DonkyCannonGC") == 0) {
    mKind = KIND_BARREL_GC;
  } else if (strcmp(getName(), "tree_cannon") == 0) {
    mKind = KIND_TREE;
  } else if (strcmp(getName(), "StarRing") == 0) {
    mKind = KIND_STAR_RING;
  }
  mIdx = sCount.value;
  sCount.value++;
  mVolumeTimer = 0;
  mVolume = 0;
  mHasPlayedSound = false;
}

#pragma legacy_struct_alignment on
void ObjDonkyCannon::loadAnimations() {
  if (mKind == KIND_BARREL) {
    const char* names[1] = {"DonkyCannon_wii"};
    AnmType types[1] = {ANM_TYPE_CHR};
    linkAnimations(names, types, 1, nullptr);
  } else if (mKind == KIND_BARREL_GC) {
    const char* names[1] = {"DonkyCannonGC"};
    AnmType types[1] = {ANM_TYPE_CHR};
    linkAnimations(names, types, 1, nullptr);
  } else if (mKind == KIND_TREE) {
    const char* names[1] = {"tree_cannon"};
    AnmType types[1] = {ANM_TYPE_CHR};
    linkAnimations(names, types, 1, nullptr);
  } else if (mKind == KIND_STAR_RING) {
    const char* names[3] = {"StarRing_shot", "StarRing_wait", "StarRing"};
    AnmType types[3] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_TEX_SRT};
    u8 blends[3] = {true, true, false};
    linkAnimations(names, types, 3, blends);
  }
}

#pragma legacy_struct_alignment off
ObjDonkyCannon::~ObjDonkyCannon() { sCount.value = 0; }

void ObjDonkyCannon::onStart() {
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mShotFrames = getChrAnm()->getFrameCount();
  getChrAnm()->setFrameAndUpdateRate(0.0f);
  if (mKind == KIND_STAR_RING) {
    mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
    mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
  }
  mIsHidden = false;
  linkSound(0);
}

static inline bool isCannonHidden(Object* object) {
  bool result = false;
  if (((ClipInfoView*)object->getClipInfo())->isClippedOnAll(0x01010101) && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) {
    result = true;
  }
  return result;
}

void ObjDonkyCannon::update() {
  if (getClipInfo()) {
    mIsHidden = isCannonHidden(this);
  }

  bool isShooting = false;
  for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(i);
    processKart(kart, isShooting);
  }

  bool isReady = canShoot();
  bool isIdle = isWaiting();
  if ((isShooting && isReady) || (isShooting && isIdle)) {
    shoot();
    if (!mIsHidden) {
      if (mKind == KIND_STAR_RING) {
        EGG::Effect effect("rk_StarRing", 0);
        effect.create();
        setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&effect, getTransform());
        effect.calc();
      } else {
        EGG::Effect effect("rk_dkCannon", 0);
        effect.create();
        effect.setPos(mPosition);
        effect.calc();
        if (mKind == KIND_BARREL) {
          u32 nodeIdx = getNodeIdx("taru");
          EGG::ScnMdlEx* scnMdl = mModel->mCurScnMdl;
          GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
              scnMdl->mType == 1 ? scnMdl->mScnObj : nullptr, &mBarrelMtx, 1, nodeIdx);
          EGG::Effect snow("rk_dkCannonSnw", 0);
          snow.create();
          setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&snow, mBarrelMtx);
          snow.calc();
        }
      }
    }
  }

  if (getChrAnm()->mIdx == 0 && getChrAnm()->getFrame() >= mShotFrames - 1.0f) {
    getChrAnm()->setFrameAndUpdateRate(0.0f);
    if (mKind == KIND_STAR_RING) {
      mModel->getAnmDirector()->playBlend(1, true, 0.0f, 1.0f);
    }
  }

  if (mVolumeTimer) {
    mVolumeTimer--;
  } else {
    mVolumeTimer = 0;
    mVolume = 0;
  }
  mHasPlayedSound = false;
}

void ObjDonkyCannon::shoot() {
  if (mKind == KIND_STAR_RING) {
    mModel->getAnmDirector()->playBlend(0, true, 0.0f, 1.0f);
    if (!sInstance__Q25Audio14RaceRSARPlayer->isEnding()) {
      if (!mHasPlayedSound) {
        startSoundLimited(0x2f9, mVolume);
      }
      if (mVolume < 3) {
        mVolume++;
      }
      mVolumeTimer = 80;
    }
  } else {
    mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  }
}

u32 ObjDonkyCannon::getAnimationCount() { return 3; }

u32 ObjDonkyCannon::getPropertiesBitfield() { return PROPERTY_UPDATE; }

u32 ObjDonkyCannon::getDrawPriority() const { return 5; }
