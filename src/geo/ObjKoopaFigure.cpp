// The Bowser statue alternates between waiting and breathing fire.
#include "geo/obj/ObjectEffect.hpp"
#include "model/AnmDirector.hpp"

struct ObjKoopaFigure : ObjectCollidable {
  enum State { Breathing, Waiting };
  State mState;
  s32 mTimer;
  EGG::Effect* mFire;
};

extern "C" {
extern void* lbl_1_data_1C968[];
extern s32 koopaBallWaitTime, koopaBallWaitTimeTimeTrial, koopaBallStartWaitTime;
void __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(void*, const System::MapdataGeoObj&, const char*);
void __dl__FPv(void*);

ObjKoopaFigure* __ct__14ObjKoopaFigureFRCQ26System13MapdataGeoObj(ObjKoopaFigure* self, const System::MapdataGeoObj& gobj) {
  0.0f;
  __ct__16ObjectCollidableFRCQ26System13MapdataGeoObjPCc(self, gobj, nullptr);
  *(void***)self = lbl_1_data_1C968;
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
    self->mFire = new EGG::Effect("rk_koopaBall", 0);
  } else {
    self->mFire = new EGG::Effect("rk_koopaBallS", 0);
  }
  return self;
}

static inline void loadAnimations(ObjKoopaFigure* self) {
  static const char wait[8] = "wait";
  static const char vomit[12] = "vomit";
  const char* names[] = {wait, vomit};
  AnmType types[] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR};
  u8 blends[] = {1, 1};
  self->linkAnimations(names, types, 2, blends);
}

void fn_1_261D38(ObjKoopaFigure*);
void fn_1_261CA0(ObjKoopaFigure* self) {
  1.0f;
  self->mState = ObjKoopaFigure::Waiting;
  fn_1_261D38(self);
  self->mModel->mAnmDirector->play(0, 0.0f, 1.0f);
  self->linkSound(0);
}

void fn_1_261D38(ObjKoopaFigure* self) {
  self->mTimer = koopaBallStartWaitTime - 42.0f;
}

void fn_1_261F68(ObjKoopaFigure*);
void fn_1_262094(ObjKoopaFigure*);
void fn_1_262150(ObjKoopaFigure*);
void fn_1_26217C(ObjKoopaFigure*);

void fn_1_261D88(ObjKoopaFigure* self) {
  switch (self->mState) {
  case ObjKoopaFigure::Waiting: fn_1_261F68(self); break;
  case ObjKoopaFigure::Breathing: fn_1_262094(self); break;
  }
  self->mTimer--;
}

void fn_1_261F68(ObjKoopaFigure* self) {
  if (self->mTimer < 0) fn_1_26217C(self);
}

void fn_1_262094(ObjKoopaFigure* self) {
  AnmHolder* animation = self->mModel->mAnmDirector->getActive(ANM_TYPE_CHR);
  bool finished = animation->getFrame() >= animation->getFrameCount();
  if (finished) fn_1_262150(self);
}

void fn_1_262150(ObjKoopaFigure* self) {
  self->mState = ObjKoopaFigure::Waiting;
  self->mModel->mAnmDirector->playBlend(0, true, 0.0f, 1.0f);
}

void fn_1_26217C(ObjKoopaFigure* self) {
  self->mState = ObjKoopaFigure::Breathing;
  if (MapObjManager::spInstance->mIsTimeTrial) self->mTimer = koopaBallWaitTimeTimeTrial;
  else self->mTimer = koopaBallWaitTime;
  self->mModel->mAnmDirector->playBlend(1, true, 0.0f, 1.0f);
  if (!isHiddenOnAllScreens(self)) {
    self->mFire->create();
    self->updateMatrix();
    self->mFire->setMtx(&self->mTransform);
    self->mFire->calc();
  }
}

static inline void linkFireAnimations(ObjKoopaFigure* self) { loadAnimations(self); }
void fn_1_26229C(ObjKoopaFigure* self) { linkFireAnimations(self); }
int fn_1_262300() { return 2; }
int fn_1_262308() { return 1; }
void* fn_1_262310(void* self, int release) {
  if (self && release > 0) __dl__FPv(self);
  return self;
}
}
