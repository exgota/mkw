// The Mii that stands on the globe: its body and head, the ring under it, and its poses.
// Class layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggMath.hpp>

#include "geo/course/EggEffect.hpp"
#include "model/ModelDirector.hpp"
#include "model/AnmDirector.hpp"
#include "model/MiiHeadsModel.hpp"
#include "system/Mii.hpp"
#include "system/MiiManager.hpp"
#include "system/SaveDataManager.hpp"
#include "util/Random.hpp"

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, last one first.
inline void retainGlobeMiiDiagnostics() {
  const char* const resourceFile = "g3d_resfile_ac.h";
  const char* const alignmentError = "NW4R:Failed assertion !((u32)p & 0x1f)";
}

extern "C" {
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
u32 OSGetTick();
extern const EGG::Vector3f RKSystem_ex;
extern const f32 lbl_1_rodata_137C0; // latitude of the Mii in degrees
extern const f32 lbl_1_rodata_137C4; // radius of the globe

void fn_1_2CBF24(MiiHeadsModel* self, u32 type, ModelDirector* body, u32 id, System::Mii* mii); // follow another body
void MiiHeadsModel_updateParams(MiiHeadsModel* self, u32 type, ModelDirector* body, u32 id, System::Mii* mii); // show another Mii
void MiiHeadsModel_setExpression(MiiHeadsModel* self, s32 expression);
void fn_1_2CC314(MiiHeadsModel* self); // blinks
}

class GlobeMii {
public:
  enum { MODEL_MALE, MODEL_FEMALE, MODEL_COUNT };
  enum { ANIMATION_WAIT, ANIMATION_POSE_1, POSE_COUNT = 5 };

  enum HeadId { HEAD_MALE = 6, HEAD_FEMALE = 7 }; // for MiiHeadsModel

  GlobeMii();
  virtual void init();                               // 0x08
  virtual void update();                             // 0x0c
  virtual void setMii(const System::Mii& mii);       // 0x10
  virtual void show(s32 view);                       // 0x14
  virtual void reset();                              // 0x18
  virtual const EGG::Vector3f& getPosition() const;  // 0x1c

  HeadId getHeadId(const System::Mii& mii) const;

  ModelDirector* mModels[MODEL_COUNT]; // 0x04
  MiiHeadsModel* mHeads;               // 0x0c
  u32 mSex;                            // 0x10
  System::Mii mMii;                    // 0x14
  System::Mii mNextMii;                // 0xcc
  Util::Random* mRandom;               // 0x184
  u8 _188[4];
  EGG::Vector3f mPosition;             // 0x18c, on the globe
  EGG::Effect* mRing;                  // 0x198
  bool mHasNextMii;                    // 0x19c
  s32 mDelay;                          // 0x1a0, frames until the Mii can change
  s32 mPoseTimer;                      // 0x1a4
};
static_assert(sizeof(GlobeMii) == 0x1a8);

static f32 sAngle1 = 42.0f;
static f32 sAngle2 = 70.0f;
static f32 sAngle3 = 52.0f;
static f32 sAngle4 = 68.0f;
static f32 sScale1 = 0.0057f;
static f32 sScale2 = 0.0015f;
static f32 sScale3 = 0.005f;
static f32 sScale4 = 0.0015f;
static s32 sPoseLoops = 3;

static EGG::Vector3f sDefaultScale(0.005f, 0.005f, 0.005f);
static EGG::Vector3f sDefaultPosition(0.0f, 2.12f, 2.12f);

inline f32 toRadians(f32 degrees) {
  degrees *= 0.017453292f;
  return degrees;
}

GlobeMii::GlobeMii() : mMii(System::Mii::TYPE_STORE_DATA + 1), mNextMii(System::Mii::TYPE_STORE_DATA + 1) {
  retainGlobeMiiDiagnostics();
  f32 angle = 0.0f;
  f32 latitude = lbl_1_rodata_137C0;
  angle = toRadians(latitude);
  mPosition.set(0.0f, lbl_1_rodata_137C4 * EGG::Mathf::sin(angle), lbl_1_rodata_137C4 * EGG::Mathf::cos(angle));
  for (int i = 0; i < MODEL_COUNT; i++) {
    mModels[i] = new ModelDirector(0, 0);
  }

  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 5, "ma_mii_m.brres");
  mModels[MODEL_MALE]->load("model", file, nullptr);
  mModels[MODEL_MALE]->linkAnimation(0, file, "wait", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_MALE]->linkAnimation(1, file, "pose01", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_MALE]->linkAnimation(2, file, "pose02", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_MALE]->linkAnimation(3, file, "pose03", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_MALE]->linkAnimation(4, file, "pose04", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_MALE]->linkAnimation(5, file, "pose05", ANM_TYPE_CHR, true, nullptr, 9);
  ModelDirector::bindResFile(file, 5, "ma_mii_f.brres");
  mModels[MODEL_FEMALE]->loadWithOption("model", file, 0x100, nullptr);
  mModels[MODEL_FEMALE]->linkAnimation(0, file, "wait", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_FEMALE]->linkAnimation(1, file, "pose01", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_FEMALE]->linkAnimation(2, file, "pose02", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_FEMALE]->linkAnimation(3, file, "pose03", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_FEMALE]->linkAnimation(4, file, "pose04", ANM_TYPE_CHR, true, nullptr, 9);
  mModels[MODEL_FEMALE]->linkAnimation(5, file, "pose05", ANM_TYPE_CHR, true, nullptr, 9);

  mMii = *System::MiiManager::spInstance->createDefault(static_cast<u16>(0), nullptr);
  mHeads = new MiiHeadsModel(3, mModels[MODEL_MALE], mMii.mInfo.sex == RFLSex_Male ? HEAD_MALE : HEAD_FEMALE, &mMii, 0);
  mRing = new EGG::Effect("rk_miiHamon", 0);
  u32 tick = OSGetTick();
  mRandom = new Util::Random(tick << 24 | tick >> 8);
}

void GlobeMii::init() {
  EGG::Matrix34f pose;
  pose.setAxisRotation(RKSystem_ex, toRadians(sAngle1));
  pose.setBase(3, mPosition);
  for (int i = 0; i < MODEL_COUNT; i++) {
    ModelDirector*& model = mModels[i];
    model->setMtx(pose);
    model->setScale(sScale1);
    model->setVisible(false);
    model->getAnmDirector()->play(ANIMATION_WAIT, 0.0f, 1.0f);
  }
  mHasNextMii = false;
  mDelay = 0;
  mPoseTimer = 0;
}

void GlobeMii::update() {
  if (mDelay > 0 && --mDelay == 0 && mHasNextMii) {
    setMii(mNextMii);
    mHasNextMii = false;
  }
  fn_1_2CC314(mHeads);
  if (mPoseTimer > 0 && --mPoseTimer == 0) {
    mModels[mSex]->getAnmDirector()->playBlend(ANIMATION_WAIT, true, 0.0f, 1.0f);
    MiiHeadsModel_setExpression(mHeads, 3);
  }
}

void GlobeMii::setMii(const System::Mii& mii) {
  if (mDelay == 0) {
    u32 sex = mii.mInfo.sex;
    ModelDirector* body = mModels[sex];
    mSex = sex;
    RFLSex oldSex = (RFLSex)mMii.mInfo.sex;
    fn_1_2CBF24(mHeads, 3, body, oldSex == RFLSex_Male ? HEAD_MALE : HEAD_FEMALE, &mMii);
    mMii = mii;
    RFLSex newSex = (RFLSex)mMii.mInfo.sex;
    MiiHeadsModel_updateParams(mHeads, 3, body, newSex == RFLSex_Male ? HEAD_MALE : HEAD_FEMALE, &mMii);
  } else {
    mHasNextMii = true;
    mNextMii = mii;
  }
}

GlobeMii::HeadId GlobeMii::getHeadId(const System::Mii& mii) const {
  return mii.mInfo.sex == RFLSex_Male ? HEAD_MALE : HEAD_FEMALE;
}

void GlobeMii::show(s32 view) {
  ModelDirector** models = mModels;
  for (int i = 0; i < MODEL_COUNT; i++) {
    models[i]->setVisible(false);
  }

  f32 scale;
  f32 angle;
  switch (view) {
  case 1:
    scale = sScale1;
    angle = sAngle1;
    break;
  case 2:
    scale = sScale2;
    angle = sAngle2;
    break;
  case 3:
    scale = sScale3;
    angle = sAngle3;
    break;
  case 4:
    scale = sScale4;
    angle = sAngle4;
    break;
  }
  EGG::Matrix34f pose;
  pose.setAxisRotation(RKSystem_ex, toRadians(angle));
  pose.setBase(3, mPosition);
  mModels[mSex]->setScale(scale);
  mModels[mSex]->setVisible(true);
  mModels[mSex]->setMtx(pose);
  mHeads->setVisible(true);
  mHeads->setScale(Vec3_scale(EGG::Vector3f(1.0f, 1.0f, 1.0f), 1.1f));

  mRing->create();
  mRing->setMtx(&pose);
  mRing->setScale(scale);
  mRing->calc();

  mModels[mSex]->getAnmDirector()->play(ANIMATION_WAIT, 0.0f, 1.0f);
  if (view != 1 || !System::LicenseMgr_generate5688Bitfield(System::SaveDataManager::spInstance->getCurrentLicense())) {
    u16 pose = mRandom->nextU32(POSE_COUNT) + ANIMATION_POSE_1;
    mModels[mSex]->getAnmDirector()->play(pose, 0.0f, 1.0f);
    f32 length = mModels[mSex]->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount();
    mPoseTimer = sPoseLoops * length;
    s32 expression;
    switch (mRandom->nextU32(2)) {
    case 0:
      expression = 3;
      break;
    case 1:
      expression = 2;
      break;
    }
    MiiHeadsModel_setExpression(mHeads, expression);
  }
}

void GlobeMii::reset() {
  mModels[mSex]->setVisible(false);
  mHeads->setVisible(false);
  mRing->kill();
  mDelay = 2;
}

inline EGG::Vector3f::~Vector3f() {}

// Aligns the virtual table by 8. The functions above copy Miis byte by byte, so it stands at the end.
#pragma legacy_struct_alignment off
