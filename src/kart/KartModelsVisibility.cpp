// Adapted with reference to Pulsar (https://github.com/MelgMKW/Pulsar, MIT License)
// GameSource/MarioKartWii/Kart/KartModelsVisibility.hpp

#include <kart/KartBody.hpp>
#include <kart/KartModel.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartPart.hpp>
#include <kart/KartSus.hpp>
#include <kart/KartWheel.hpp>
#include <model/ModelDirector.hpp>

namespace Kart {

class ModelsVisibility : public KartObjectProxy {
public:
  virtual void setModelDraw(ModelDirector* model) = 0; // +0x08
  virtual ~ModelsVisibility() = 0;                     // +0x0C

  s16 mTimer;            // +0x10
  bool mAreModelsVisible; // +0x12
  u8 _13;
};
static_assert(sizeof(ModelsVisibility) == 0x14);

static inline void setVtable(ModelsVisibility* obj, void** vt) {
  *reinterpret_cast<void***>(reinterpret_cast<u8*>(obj) + 0x0c) = vt;
}

static inline void applyModelVisibility(KartModel* kartModel, ModelsVisibility* vis) {
  for (s32 i = 0; i < kartModel->mModelCount; ++i) {
    vis->setModelDraw(kartModel->mModels[i]);
  }
}

} // namespace Kart

extern "C" {

extern void* lbl_1_data_2458[4];
extern Kart::KartObjectProxy* __ct__Q24Kart15KartObjectProxyFv(Kart::KartObjectProxy* self);

Kart::ModelsVisibility* KartModelsVisibility_construct(Kart::ModelsVisibility* self);
void* fn_1_59EFC(Kart::ModelsVisibility* self, s32 flag);
void KartModelsVisibility_setInvisible(Kart::ModelsVisibility* self);
void KartModelsVisibility_setModelsVisibility(Kart::ModelsVisibility* self, bool isVisible);
void KartModelsVisibility_updateModelsVisibility(Kart::ModelsVisibility* self);
void KartModelsVisibility_setModelDraw(Kart::ModelsVisibility* self, ModelDirector* model);
void* KartModelsVisibility_destroy(Kart::ModelsVisibility* self, s32 flag);

// 0x8056a264 (0x4CB) | Kart::ModelsVisibility::__ct
Kart::ModelsVisibility* KartModelsVisibility_construct(Kart::ModelsVisibility* self) {
  __ct__Q24Kart15KartObjectProxyFv(self);
  Kart::setVtable(self, lbl_1_data_2458);
  self->mTimer = 0;
  self->mAreModelsVisible = true;
  return self;
}

// 0x8056a2b0 (0x40B)
void* fn_1_59EFC(Kart::ModelsVisibility* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    ::operator delete(self);
  }
  return self;
}

// 0x8056a2f0 (0x10B) | Kart::ModelsVisibility::SetInvisible
void KartModelsVisibility_setInvisible(Kart::ModelsVisibility* self) {
  self->mTimer = 0;
  self->mAreModelsVisible = false;
}

// 0x8056a300 (0x170B) | Kart::ModelsVisibility::SetModelsVisibility
void KartModelsVisibility_setModelsVisibility(Kart::ModelsVisibility* self, bool isVisible) {
  if (isVisible) {
    self->mAreModelsVisible = true;
    self->mTimer = 0;
  } else {
    if (++self->mTimer >= 20) {
      if (self->mAreModelsVisible) {
        self->mAreModelsVisible = false;
      } else {
        self->mAreModelsVisible = true;
      }
      self->mTimer = 0;
    }
  }

  KartModelsVisibility_updateModelsVisibility(self);
}

// 0x8056a470 (0x110B) | Kart::ModelsVisibility::UpdateModelsVisibility
void KartModelsVisibility_updateModelsVisibility(Kart::ModelsVisibility* self) {
  Kart::applyModelVisibility(self->kartModel(), self);
  self->kartBody()->updateVisibility();
  for (s32 i = 0; i < self->getSuspCount(); ++i) {
    self->kartSus(i)->updateVisibility();
  }
  for (s32 i = 0; i < self->getWheelCount(); ++i) {
    self->kartWheel(i)->updateVisibility();
  }
}

// 0x8056a580 (0x1CB) | Kart::ModelsVisibility::SetModelDraw
void KartModelsVisibility_setModelDraw(Kart::ModelsVisibility* self, ModelDirector* model) {
  model->setDraw(self->mAreModelsVisible);
}

// 0x8056a59c (0x40B) | Kart::ModelsVisibility::__dt
void* KartModelsVisibility_destroy(Kart::ModelsVisibility* self, s32 flag) {
  if (self != nullptr && flag > 0) {
    ::operator delete(self);
  }
  return self;
}

void* lbl_1_data_2458[4] = {
    nullptr,
    nullptr,
    (void*)&KartModelsVisibility_setModelDraw,
    (void*)&KartModelsVisibility_destroy,
};

} // extern "C"
