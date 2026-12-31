#define NW4R_MATH_BROADWAY
#define VEC3_DTOR_INLINE
#include "item/ItemObjFib.hpp"

#include <egg/math/eggMath.hpp>

#include "geo/ClipInfo.hpp"
#include "item/ItemMath.hpp"
#include "item/ItemNormalize.hpp"
#include "item/ItemPlayer.hpp"
#include "model/AnmDirector.hpp"
#include "model/ScnMgr.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceGlobals.hpp"

// TODO: rename these once the files they live in name them.
extern "C" {
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 scale);
}

namespace Item {

ItemObj** ItemObjFib::create(s32 count) {
  ItemObj** objs = new ItemObj*[count];
  for (int i = 0; i < count; i++) {
    objs[i] = new ItemObjFib;
  }
  return objs;
}

extern const ItemBehavior fibBehavior = {
    true, true, OBJ_FIB, 1, 1, false, USE_TYPE_THROW, nullptr,
};

const ItemObjParam ItemObjFib::sParam = {
    ItemObjFib::create,
    6, 6, -1, -1,
    false, false, false,
    &ItemObj::updateFib,
    ItemObj::packThrow, 0, false,
    20000.0f, 2.0f, 72.0f, 72.0f, 58.0f, 1.0f, 2.5f, 0.04f, 0.07f, 0.002f,
    true, true, true, false,
    1, 0, 0x10b, 0x10a,
    1.2f, true,
};

// Returns true if the box goes forward.
bool ItemObjFib::initThrow(ItemPlayerObj* holder) {
  mFlags78 |= FLAG78_40000;
  if (holder->mPlayer->mFlags & ItemPlayer::FLAG_STICK_UP) {
    startThrow(holder, 3, true, 70.0f, 45.0f, 10.0f);
    startSound(0x100, 0.0f);
    return true;
  }
  startThrow(holder, 1, false, 70.0f, 45.0f, 10.0f);
  return false;
}

void ItemObjFib::update() {
  if (mFlags78 & FLAG78_THROWN) {
    updateThrow(2.1f, 0.996f, 0.45f);
  } else {
    updateThrow(1.8f, 0.97f, 0.0f);
  }
  if ((mFlags74 & FLAG74_HIT_WALL) && !(mFlags74 & 3)) {
    startSpread();
  }
}

void ItemObjFib::vf_30() {
  ItemObj::vf_30();
  ItemObjThrow::initThrow((s32)0);
  if ((mFlags7c & FLAG7C_HELD) && (mFlags78 & FLAG78_THROWN)) {
    startSound(0x100, 0.0f);
  }
}

ItemModelAnim ItemObjFib::sAnims[] = {
    {"itemBoxNise", ANM_TYPE_TEX_PAT},
    {"itemBoxNise", ANM_TYPE_TEX_SRT},
    {"itemBoxNise", ANM_TYPE_CLR},
    {nullptr, 0},
};

ItemModelAnim ItemObjFib::sMipmapAnims[] = {
    {"itemBoxNise", ANM_TYPE_TEX_PAT},
    {"itemBoxNiseMip", ANM_TYPE_TEX_SRT},
    {"itemBoxNise", ANM_TYPE_CLR},
    {nullptr, 0},
};

// The question mark on the box that split screen modes use
static GXTexObj* sTexObj;

inline u32 getMaterialId(nw4r::g3d::ResMat mat) {
  return mat.GetID();
}

void ItemObjFib::loadModel() {
  mUsesMipmaps = lbl_1_data_2020 >= 2;
  if (mUsesMipmaps) {
    ItemObj::loadModel("itemBoxNiseRtpa.brres", "itemBoxNiseMip", "koura_s", 0, sMipmapAnims, 0x10b,
                       nullptr, 0);
  } else {
    ItemObj::loadModel("itemBoxNiseRtpa.brres", "itemBoxNise", "koura_s", 0, sAnims, 0x10b, nullptr,
                       0);
  }
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(2, 0.0f, 1.0f);

  u32 matId = getMaterialId(nw4r::g3d::ResMdl(mModel->mResMdl).GetResMat("mat_boxin"));
  if (mUsesMipmaps) {
    sTexObj = nw4r::g3d::ResMdl(mModel->mResMdl)
                  .GetResMat("mat_boxin")
                  .GetResTexObj()
                  .GetTexObj(GX_TEXMAP0);
    GXInitTexObjLODBias(sTexObj, RaceGlobals::isBattle ? -2.3f : -2.5f);
  } else {
    sTexObj = nullptr;
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
      nw4r::g3d::ScnMdl::CopiedMatAccess* access =
          new nw4r::g3d::ScnMdl::CopiedMatAccess(mModel->mScnMdls[i]->getScnMdl(), matId);
      mTevColors[i] = access->GetResMatTevColor(false);
    }
  }
}

void ItemObjFib::setLodBias() {
  GXInitTexObjLODBias(sTexObj, RaceGlobals::isBattle ? -2.3f : -2.5f);
}

inline void setAlpha(nw4r::g3d::ResMatTevColor& tevColor, s32 alpha) {
  GXColor color;
  *(u32*)&color = 0;
  color.a = alpha;
  tevColor.GXSetTevColor(GX_TEV_REG_ID_1, color);
}

void ItemObjFib::calcColor(s32 screenIdx) {
  if (!mUsesMipmaps && !isDying() && !mClipInfo->isHidden() && !mClipInfo->isClipped(screenIdx)) {
    f32 dist = checkedSqrt(mClipInfo->mCameraDistanceSquared[screenIdx]);
    s32 alpha = (s32)clamp(remap(dist, 3000.0f, 6000.0f, 0.0f, 255.0f), 0.0f, 255.0f);
    for (int i = 0; i < ModelDirector::SCN_MDL_COUNT; i++) {
      setAlpha(mTevColors[i], alpha);
    }
  }
}

void ItemObjFib::onSpawn() {
  ItemObj::onSpawn();
  mTurnTimer = 0;
  // The animations show the color of the team.
  s32 isBlue = System::RaceConfig::spInstance->mRaceScenario.mPlayers[mPlayerIdx].mTeam ==
               System::BATTLE_TEAM_BLUE;
  f32 frame = isBlue;
  mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_PAT)->setFrameAndUpdateRate(frame);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setFrameAndUpdateRate(frame);
}

void ItemObjFib::calcModel() {
  mTurnTimer++;
  if (mTurnTimer >= 180) {
    mTurnTimer = 0;
  }
  f32 degrees = 2.0f * (f32)mTurnTimer;
  f32 angle = DEG2RAD(degrees);
  EGG::Matrix34f mtx;
  EGG::Vector3f rot(angle, 0.0f, angle);
  mtx.makeRT(rot, getModelPos());
  mModel->setScale(Vec3_scale(mScale, 0.4f));
  mModel->setMtx(mtx);
  mtx.makeT(getModelPos());
  setModelMtx(mtx);
}

s32 ItemObjFib::onBreak() { return ItemObj::onBreak(); }

} // namespace Item
