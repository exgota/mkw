// Lakitu plays the victory animation and attaches the tail effect to the root bone.
#pragma legacy_struct_alignment off

#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "model/AnmDirector.hpp"

#pragma opt_common_subs off

// Assert texts of nw4r/g3d/res/g3d_resnode_ac.h, one copy for the whole module.

extern "C" void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
    const void* model, EGG::Matrix34f* out, s32 type, u32 nodeIdx);

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column);
}

struct Ceremony {
  u8 _00[0x25];
  bool mPlayWin;
};

extern "C" extern Ceremony* spInstance__17RKAwardDemoCamera;

class ObjDemoJugemu : public ObjectCollidable {
public:
  explicit ObjDemoJugemu(const System::MapdataGeoObj& gobj);
  ~ObjDemoJugemu() override;
  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override;

  EGG::Effect* mTail;
  u32 mRoot;
  bool mPlayOnStart;

  u32 getNodeMatrixId(const char* name) {
    nw4r::g3d::ResMdl model = *(nw4r::g3d::ResMdl*)&mModel->mResMdl;
    return model.GetResNode(name).GetID();
  }

  void playWin() {
    mModel->mAnmDirector->play(0, 0.0f, 1.0f);
    startSoundLimited(0x216, 0.0f);
  }

  void getRootMatrix(EGG::Matrix34f& matrix) {
    EGG::ScnMdlEx* model = mModel->mCurScnMdl;
    GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
        model->mType == 1 ? model->mScnObj : nullptr, &matrix, 1, mRoot);
  }
};

ObjDemoJugemu::ObjDemoJugemu(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, nullptr) {
  mTail = new EGG::Effect("rk_JugemTail", 0);
  loadSound();
}

ObjDemoJugemu::~ObjDemoJugemu() {}

void ObjDemoJugemu::onStart() {
  nw4r::g3d::ResFile file;
  ModelDirector::bindResFile(file, 1, "DemoJugemu.brres");
  mModel->linkAnimation(0, file, "o_jg-demowin", ANM_TYPE_CHR, false, nullptr, 9);
  mRoot = getNodeMatrixId("root");
  linkSound(0);
  EGG::Matrix34f matrix;
  getRootMatrix(matrix);
  mPlayOnStart = false;
  const int camera = System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode;
  if (u32(camera - System::RaceConfig::Settings::CAMERA_MODE_SOLO_VS_WIN) <= 2) {
    mPlayOnStart = true;
  }
}

extern "C" void fn_1_24E5D4() {}

void ObjDemoJugemu::update() {
  if (spInstance__17RKAwardDemoCamera->mPlayWin || mPlayOnStart) {
    playWin();
    mTail->create();
    mPlayOnStart = false;
  }
  EGG::Matrix34f matrix;
  getRootMatrix(matrix);
  mTail->setPos(Field::getColumn(matrix, 3));
  mTail->calc();
}

extern "C" void fn_1_24E6E0(ObjDemoJugemu* self) { self->playWin(); }

u32 ObjDemoJugemu::getPropertiesBitfield() {
  4503601774854144.0; // Integer conversion bias retained in the constant pool.
  return 1;
}
