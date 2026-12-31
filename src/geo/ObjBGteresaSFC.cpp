#include "field/CourseModel.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "util/Random.hpp"
#include <nw4r/g3d/g3d_scnmdl.hpp>
#include <nw4r/g3d/g3d_resmat.hpp>

using EGG::Vector3f;
using EGG::Matrix34f;

extern "C" {
Util::Random* Object_getRaceinfoRandom();
extern const Vector3f RKSystem_ex, lbl_802A4148;
void* GetResTexSrtEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(nw4r::g3d::ScnMdl::CopiedMatAccess*);
void GetEffectMtx__Q34nw4r3g3d9ResTexSrtCFUlPQ34nw4r4math5MTX34(void*, int, Matrix34f*);
void SetEffectMtx__Q34nw4r3g3d9ResTexSrtFUlPCQ34nw4r4math5MTX34(void*, int, const Matrix34f*);
}

static int sMinDuration = 180;
static int sMaxDuration = 420;
static float sSpawnXMin = -1000, sSpawnXMax = 1000;
static float sSpawnYMin = -1000, sSpawnYMax = 1000;
static float sSpawnZMin = -1000, sSpawnZMax = 1000;
static float sAmplitudeXMin = -1000, sAmplitudeXMax = 1000;
static float sAmplitudeYMin = -1000, sAmplitudeYMax = 1000;
static float sAmplitudeZMin = -1000, sAmplitudeZMax = 1000;
static float sAngleStep = 1;
static int sFadeInStep = 5, sFadeOutStep = 5;
static float sFadeSpeedMin = 1, sFadeSpeedMax = 3;
static int sMaxDelay = 180;

static inline float radians(float value) {
  value *= 0.017453292f;
  return value;
}

class ObjBGteresaSFC : public ObjectCollidable {
public:
  explicit ObjBGteresaSFC(const System::MapdataGeoObj& gobj);
  ~ObjBGteresaSFC() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return 1; }
  void loadModels() override;
  virtual int getAnimationCount() { return 2; }
  void loadAnimations() override {
    const char* names[] = {"BGteresaSFC", "BGteresaSFC\0\0\0\0"};
    AnmType types[] = {ANM_TYPE_CHR, ANM_TYPE_TEX_PAT};
    u16 blends __attribute__((aligned(8))) = 0;
    linkAnimations(names, types, 2, (u8*)&blends);
  }

  void waitGhost();
  void fadeIn();
  void pulse();
  void fadeOut();
  void moveGhost();
  void chooseSpawn() __attribute__((never_inline));
  void appear();
  void startFadeOut();
  void startWaiting();

  void applyPosition(const Vector3f& pos) { setPosition(pos); }
  Vector3f positionOffset() { return Vec3_add(mOrigin, mOffset); }

  void moveGhostInline() {
    if ((mAngle += sAngleStep) > 360.0f) mAngle = 0.0f;
    mOscillation = Vec3_scale(mAmplitude, EGG::Mathf::cos(radians(mAngle)));
    Vector3f intermediate = positionOffset();
    applyPosition(Vec3_add(intermediate, mOscillation));
    if (--mDuration == 0) mState = 2;
  }

  void waitGhostInline() {
    if (--mTimer == 0) chooseSpawn();
    mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
  }

  void appearInline() {
    mFadeAngle = 0.0f;
    mState = 1;
    mFadeSpeed = sFadeSpeedMin + Object_getRaceinfoRandom()->nextF32(sFadeSpeedMax - sFadeSpeedMin);
  }

  void fadeInInline() {
    mAlpha += sFadeInStep;
    if (mAlpha > 255 - sFadeInStep) {
      mAlpha = 255;
      appearInline();
    }
    mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
    moveGhostInline();
  }

  void pulseInline() {
    if ((mFadeAngle += mFadeSpeed) > 360.0f) mFadeAngle = 0.0f;
    mAlpha = (int)(191.0f + 64.0f * EGG::Mathf::cos(radians(mFadeAngle)));
    mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
    moveGhostInline();
  }

  void fadeOutInline() {
    mAlpha -= sFadeOutStep;
    if (mAlpha < sFadeInStep) {
      mAlpha = 0;
      mState = 3;
      mTimer = mDelay;
    }
    mModel->setCurrentKColorAlpha(GX_KCOLOR3, mAlpha);
    moveGhostInline();
  }

  void beginFade() { fadeInInline(); }
  void endFade() { fadeOutInline(); }
  void updateAlpha() { pulseInline(); }

  int mState;
  Vector3f mOrigin;
  Vector3f mAmplitude;
  Vector3f mUnused;
  Vector3f mOffset;
  Vector3f mOscillation;
  float mAngle;
  float mFadeAngle;
  float mFadeSpeed;
  int mDuration;
  int mTimer;
  int mDelay;
  u8 mAlpha;
};

static_assert(sizeof(ObjBGteresaSFC) == 0x10c);

ObjBGteresaSFC::ObjBGteresaSFC(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, nullptr) {}

ObjBGteresaSFC::~ObjBGteresaSFC() {}

void ObjBGteresaSFC::loadModels() {
  ModelDirector::bindResFile(mResFile, 1, "BGteresaSFC.brres",
                             Field::CourseModel::spInstance->getCourseRes());
  mModel = new ModelDirector(6, getClipInfo(), 0);
  mModel->loadWithOption("BGteresaSFC", mResFile, 0x107, 0);
}

void ObjBGteresaSFC::onStart() {
  mState = 3;
  mModel->prepareAllAnimations();
  mAlpha = 0;
  mModel->setKColorAlpha(GX_KCOLOR3, 0);
  float z, y, x;
  x = mPosition.x;
  y = mPosition.y;
  z = mPosition.z;
  mOrigin.set(x, y, z);
  mAngle = 0.0f;
  mTimer = mDelay = Object_getRaceinfoRandom()->nextU32(sMaxDelay);
  if (!Object_getRaceinfoRandom()->nextU32(2)) {
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
      nw4r::g3d::ScnMdl* model = mModel->mScnMdls[i]->getScnMdl();
      for (u32 j = 0; j < mModel->getResMdl().GetResMatNumEntries(); ++j) {
        nw4r::g3d::ScnMdl::CopiedMatAccess access(model, j);
        Matrix34f matrix;
        void* texture = GetResTexSrtEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
        GetEffectMtx__Q34nw4r3g3d9ResTexSrtCFUlPQ34nw4r4math5MTX34(&texture, 0, &matrix);
        Vector3f col = getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 0);
        Vector3f flipped = Vec3_scale(col, -1.0f);
        matrix.mtx[0][0] = flipped.x;
        matrix.mtx[1][0] = flipped.y;
        matrix.mtx[2][0] = flipped.z;
        SetEffectMtx__Q34nw4r3g3d9ResTexSrtFUlPCQ34nw4r4math5MTX34(&texture, 0, &matrix);
      }
    }
  }
}

void ObjBGteresaSFC::update() {
  switch (mState) {
  case 3: waitGhostInline(); break;
  case 0: beginFade(); break;
  case 1: updateAlpha(); break;
  case 2: endFade(); break;
  }
}

void ObjBGteresaSFC::waitGhost() { waitGhostInline(); }
void ObjBGteresaSFC::fadeIn() { fadeInInline(); }
void ObjBGteresaSFC::pulse() { pulseInline(); }
void ObjBGteresaSFC::fadeOut() { fadeOutInline(); }
void ObjBGteresaSFC::moveGhost() { moveGhostInline(); }

void ObjBGteresaSFC::chooseSpawn() {
  mState = 0;
  // Choose where the ghost appears and how far it moves on each axis.
  Vector3f x = Vec3_scale(RKSystem_ex, (sSpawnXMin + Object_getRaceinfoRandom()->nextF32(sSpawnXMax - sSpawnXMin)));
  Vector3f y = Vec3_scale(RKSystem_ey, (sSpawnYMin + Object_getRaceinfoRandom()->nextF32(sSpawnYMax - sSpawnYMin)));
  Vector3f xy = Vec3_add(x, y);
  Vector3f z = Vec3_scale(lbl_802A4148, (sSpawnZMin + Object_getRaceinfoRandom()->nextF32(sSpawnZMax - sSpawnZMin)));
  Vector3f offset = Vec3_add(xy, z);
  mOffset = offset;
  Vector3f dx = Vec3_scale(RKSystem_ex, (sAmplitudeXMin + Object_getRaceinfoRandom()->nextF32(sAmplitudeXMax - sAmplitudeXMin)));
  Vector3f dy = Vec3_scale(RKSystem_ey, (sAmplitudeYMin + Object_getRaceinfoRandom()->nextF32(sAmplitudeYMax - sAmplitudeYMin)));
  Vector3f dxy = Vec3_add(dx, dy);
  Vector3f dz = Vec3_scale(lbl_802A4148, (sAmplitudeZMin + Object_getRaceinfoRandom()->nextF32(sAmplitudeZMax - sAmplitudeZMin)));
  Vector3f amplitude = Vec3_add(dxy, dz);
  mAmplitude = amplitude;
  mDuration = sMinDuration + Object_getRaceinfoRandom()->nextU32(sMaxDuration - sMinDuration);
}

void ObjBGteresaSFC::appear() { appearInline(); }
void ObjBGteresaSFC::startFadeOut() { mState = 2; }
void ObjBGteresaSFC::startWaiting() { mState = 3; mTimer = mDelay; }
