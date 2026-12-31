#include "model/MaterialModelDirector.hpp"

#include <egg/core/eggHeap.hpp>
#include <model/ScnMgr.hpp>
#include <string.h>

extern "C" void appendCallback__6ScnMgrFP11ScnCallback(ScnMgr*, MaterialModelDirector*);

MaterialModelDirector::MaterialModelDirector(u32 drawPriority, u32 flags)
    : ModelDirector(drawPriority, flags), mCount(0), mIsCopied(true) {}

MaterialModelDirector::MaterialModelDirector(s32 sceneIdx, u32 drawPriority, u32 flags)
    : ModelDirector(sceneIdx, drawPriority, flags), mCount(0), mIsCopied(true) {}

MaterialModelDirector::MaterialModelDirector(u32 drawPriority, ClipInfo* clipInfo, u32 flags)
    : ModelDirector(drawPriority, clipInfo, flags), mCount(0), mIsCopied(true) {}

MaterialModelDirector::~MaterialModelDirector() {}

void MaterialModelDirector::appendToScene() {
  ModelDirector::appendToScene();
  appendCallback__6ScnMgrFP11ScnCallback(getScene(), this);
  createMaterials();
}

void MaterialModelDirector::setMaterials(const char** names, u16 count, bool isCopied) {
  mNames = names;
  mCount = count;
  mIsCopied = isCopied;
}

struct ResMatCopy {
  u8 data[0x80];
};

static inline nw4r::g3d::ScnMdl* extractScnMdl(EGG::ScnMdlEx* holder) {
  if (holder->mType == EGG::ScnMdlEx::TYPE_MDL) {
    return static_cast<nw4r::g3d::ScnMdl*>(holder->mScnObj);
  }
  return nullptr;
}

static inline u32 getMatCount(nw4r::g3d::ResMdl& res) {
  return res.GetResMatNumEntries();
}

void MaterialModelDirector::createMaterials() {
  nw4r::g3d::ScnMdl* obj;
  u32 n = lbl_1_data_2020;
  if (mCount == 0) {
    return;
  }
  nw4r::g3d::ResMdl res = mResMdl;
  u32 matCount = getMatCount(res);
  mMaterials = new (0x20) void*[n];
  for (u32 i = 0; i < n; i++) {
    mMaterials[i] = new (0x20) ResMatCopy[matCount];
    obj = extractScnMdl(mCurScnMdl);
    for (u32 j = 0; j < matCount; j++) {
      memcpy(&reinterpret_cast<ResMatCopy*>(mMaterials[i])[j],
             &(*reinterpret_cast<ResMatCopy**>(reinterpret_cast<u8*>(obj) + 0x168))[j],
             sizeof(ResMatCopy));
    }
  }
}

void MaterialModelDirector::selectMaterials(u32 screenIdx) {
  void* buf = mMaterials[screenIdx];
  nw4r::g3d::ScnMdl* obj = mCurScnMdl->getScnMdl();
  *(void**)(reinterpret_cast<u8*>(obj) + 0x168) = buf;
}
