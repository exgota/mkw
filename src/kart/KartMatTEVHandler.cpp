#pragma explicit_zero_data on
extern "C" {
unsigned int gap_04_00002468_data[4] __attribute__((aligned(8))) = {0x00000000, 0x00000000, 0x00000000, 0x00000000};
}
#pragma explicit_zero_data reset

// Inline and with a name of its own, because every file has its own copy of this text.
inline const char* kartMatTevFunctionName() { return "ref"; }

// Adapted with reference to Pulsar (https://github.com/MelgMKW/Pulsar, MIT License)
// GameSource/MarioKartWii/Kart/KartMatTEVHandler.hpp

#include <kart/KartModel.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartPart.hpp>
#include <model/ModelDirector.hpp>
#include <nw4r/g3d/g3d_resmat.hpp>
#include <nw4r/g3d/g3d_scnmdl.hpp>

namespace nw4r {
namespace g3d {

struct ResTevData {
  u32 size;         // 0x00
  s32 toResMdlData; // 0x04
  u32 id;           // 0x08
  u8 nStages;       // 0x0c
};

} // namespace g3d
} // namespace nw4r

namespace Kart {

class MatTEVHandler : public KartObjectProxy {
public:
  virtual void setModelTEVSwapMode(ModelDirector* model) = 0; // +0x08
  virtual ~MatTEVHandler() = 0;                               // +0x0C

  u16 mFlags; // +0x10
  u8 _12[2];
};
static_assert(sizeof(MatTEVHandler) == 0x14);

static inline void setVtable(MatTEVHandler* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

static inline void applyModelTEVSwapMode(KartModel* kartModel, MatTEVHandler* handler) {
  for (s32 i = 0; i < kartModel->mModelCount; ++i) {
    handler->setModelTEVSwapMode(kartModel->mModels[i]);
  }
}

} // namespace Kart

extern "C" {

extern nw4r::g3d::ResTevData* GetResTevEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(
    nw4r::g3d::ScnMdl::CopiedMatAccess* self);
extern Kart::KartObjectProxy* __ct__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy* self);
extern void KartObjectProxy_callOnAllPartsFunc(Kart::KartObjectProxy* self,
                                               void (*func)(Kart::KartPart*));
extern void ResTev_GXSetTevSwapMode(nw4r::g3d::ResTevData** resTev, u32 stage, u32 rasSel,
                                    u32 texSel);
extern u32 ResTev_GXGetTevColorOp(nw4r::g3d::ResTevData** resTev, u32 stage, u32* op, u32* bias,
                                  u32* scale, u8* clamp, u32* outReg);
extern void ResTev_GXSetTevColorOp(nw4r::g3d::ResTevData** resTev, u32 stage, u32 op, u32 bias,
                                   u32 scale, u8 clamp, u32 outReg);

extern void* lbl_1_data_2478[4];

void KartMatTEVHandler_setPartTEVSwapMode(Kart::KartPart* part);
Kart::MatTEVHandler* KartMatTEVHandler_construct(Kart::MatTEVHandler* self);
void KartMatTEVHandler_setTexSwapModeAndSetTEVSwapModes(Kart::MatTEVHandler* self, s32 flag);
void KartMatTEVHandler_setTEVSwapModes(Kart::MatTEVHandler* self, s32 flag);
void KartMatTEVHandler_setModelTEVSwapMode_8056A780(Kart::MatTEVHandler* self, ModelDirector* model,
                                                    s32 onStage1);
void KartMatTEVHandler_setModelTevColorOp(Kart::MatTEVHandler* self, ModelDirector* model);
void KartMatTEVHandler_setTEVSwapModesNoTexModeUpdate(Kart::MatTEVHandler* self);
void KartMatTEVHandler_setModelTEVSwapMode_8056AA28(Kart::MatTEVHandler* self,
                                                    ModelDirector* model);
void* KartMatTEVHandler_destroy(Kart::MatTEVHandler* self, s32 flag);

} // extern "C"

namespace {

static inline void setModelTEVSwapModeInline(Kart::MatTEVHandler* self, ModelDirector* model,
                                             s32 onStage1) {
  if (model->mCurScnMdl->getScnRfl() != nullptr) {
    return;
  }

  u32 stage = onStage1 ? 1 : 0;
  u32 swapSel = self->mFlags & 1;

  for (u32 i = 0; i < model->getResMdl().GetResMatNumEntries(); ++i) {
    nw4r::g3d::ScnMdl::CopiedMatAccess access(model->mCurScnMdl->getScnMdl(), i);
    nw4r::g3d::ResTevData* resTev = GetResTevEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
    if (onStage1) {
      if (resTev == nullptr) {
        nw4r::g3d::ResTev::fail(kartMatTevFunctionName());
      }
      if (resTev->nStages <= 1) {
        continue;
      }
    }
    ResTev_GXSetTevSwapMode(&resTev, stage, 0, swapSel);
  }
}

} // namespace

extern "C" {

// 0x8056a5dc (0x10B) | Kart::MatTEVHandler::SetPartTEVSwapMode
void KartMatTEVHandler_setPartTEVSwapMode(Kart::KartPart* part) {
  part->setTEVSwapMode();
}

// 0x8056a5ec (0x44B) | Kart::MatTEVHandler::__ct
Kart::MatTEVHandler* KartMatTEVHandler_construct(Kart::MatTEVHandler* self) {
  __ct__Q24Kart15KartObjectProxyFv(self);
  Kart::setVtable(self, lbl_1_data_2478);
  self->mFlags = 0;
  return self;
}

// 0x8056a630 (0xA8B) | Kart::MatTEVHandler::SetTexSwapModeAndSetTEVSwapModes
void KartMatTEVHandler_setTexSwapModeAndSetTEVSwapModes(Kart::MatTEVHandler* self, s32 flag) {
  self->mFlags |= (u16)flag;
  if (flag == 1) {
    KartMatTEVHandler_setTEVSwapModesNoTexModeUpdate(self);
  }
}

// 0x8056a6d8 (0xA8B) | Kart::MatTEVHandler::SetTEVSwapModes
void KartMatTEVHandler_setTEVSwapModes(Kart::MatTEVHandler* self, s32 flag) {
  self->mFlags &= ~(u16)flag;
  if (flag == 1) {
    KartMatTEVHandler_setTEVSwapModesNoTexModeUpdate(self);
  }
}

// 0x8056a780 (0x11CB) | Kart::MatTEVHandler::SetModelTEVSwapMode(bool)
void KartMatTEVHandler_setModelTEVSwapMode_8056A780(Kart::MatTEVHandler* self, ModelDirector* model,
                                                    s32 onStage1) {
  if (model->mCurScnMdl->getScnRfl() != nullptr) {
    return;
  }

  u32 stage = onStage1 ? 1 : 0;
  u32 swapSel = self->mFlags & 1;

  for (u32 i = 0; i < model->getResMdl().GetResMatNumEntries(); ++i) {
    nw4r::g3d::ScnMdl::CopiedMatAccess access(model->mCurScnMdl->getScnMdl(), i);
    nw4r::g3d::ResTevData* resTev = GetResTevEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
    if (onStage1) {
      if (resTev == nullptr) {
        nw4r::g3d::ResTev::fail(kartMatTevFunctionName());
      }
      if (resTev->nStages <= 1) {
        continue;
      }
    }
    ResTev_GXSetTevSwapMode(&resTev, stage, 0, swapSel);
  }
}

// 0x8056a89c (0xFCB) | Kart::MatTEVHandler::SetModelTevColorOp
void KartMatTEVHandler_setModelTevColorOp(Kart::MatTEVHandler* self, ModelDirector* model) {
  if (model->mCurScnMdl->getScnRfl() != nullptr) {
    return;
  }

  u32 op = (self->mFlags >> 1) & 1;

  for (u32 i = 0; i < model->getResMdl().GetResMatNumEntries(); ++i) {
    nw4r::g3d::ScnMdl::CopiedMatAccess access(model->mCurScnMdl->getScnMdl(), i);
    u32 curOp;
    u32 bias;
    u32 scale;
    u32 outReg;
    nw4r::g3d::ResTevData* resTev;
    u8 clamp;
    resTev = GetResTevEx__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFv(&access);
    ResTev_GXGetTevColorOp(&resTev, 1, &curOp, &bias, &scale, &clamp, &outReg);
    ResTev_GXSetTevColorOp(&resTev, 1, op, bias, scale, clamp, outReg);
  }
}

// 0x8056a998 (0x90B) | Kart::MatTEVHandler::SetTEVSwapModesNoTexModeUpdate
void KartMatTEVHandler_setTEVSwapModesNoTexModeUpdate(Kart::MatTEVHandler* self) {
  Kart::applyModelTEVSwapMode(self->kartModel(), self);
  KartObjectProxy_callOnAllPartsFunc(self, KartMatTEVHandler_setPartTEVSwapMode);
}

// 0x8056aa28 (0x104B) | Kart::MatTEVHandler::SetModelTEVSwapMode
void KartMatTEVHandler_setModelTEVSwapMode_8056AA28(Kart::MatTEVHandler* self,
                                                    ModelDirector* model) {
  setModelTEVSwapModeInline(self, model, 1);
}

// 0x8056ab2c (0x40B) | Kart::MatTEVHandler::__dt
void* KartMatTEVHandler_destroy(Kart::MatTEVHandler* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    ::operator delete(self);
  }
  return self;
}

void* lbl_1_data_2478[4] = {
    nullptr,
    nullptr,
    (void*)&KartMatTEVHandler_setModelTEVSwapMode_8056AA28,
    (void*)&KartMatTEVHandler_destroy,
};

} // extern "C"
