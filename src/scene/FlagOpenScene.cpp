#include <rk_types.h>
#include <system/GameScene.hpp>
#include <ui/section/SectionMgr.hpp>

using System::GameScene;
using UI::SectionMgr;

extern "C" {

void __ct__Q26System9GameSceneFv(void* self, const char* name);
void __dt__Q26System9GameSceneFv(void* self, s32 dtor);
void calc__Q26System9GameSceneFv(void* self);
void draw__Q26System9GameSceneFv(void* self);
void enter__Q26System9GameSceneFv(void* self);
void exit__Q26System9GameSceneFv(void* self);
void reinit__Q26System9GameSceneFv(void* self);
void incoming_childDestroy__Q23EGG5SceneFv(void* self);
void outgoing_childCreate__Q23EGG5SceneFv(void* self);
void isSpectating__Q26System9GameSceneFv(void* self);
void getSpectatingCalcCount__Q26System9GameSceneFv(void* self);
void onReinit__Q26System9GameSceneFv(void* self);
void onSpectatingEnd__Q26System9GameSceneFv(void* self);
void getScreenCount__Q26System9GameSceneFv(void* self);
void stopsWhilePaused__Q26System9GameSceneFv(void* self);
void isPaused__Q26System9GameSceneFv(void* self);
void vf58__Q26System9GameSceneFv(void* self);
void vf5c__Q26System9GameSceneFv(void* self);

extern void* lbl_1_data_1590[24];

void* fn_1_433D4(GameScene* self) {
  __ct__Q26System9GameSceneFv(
      self,
      "\x83\x74\x83\x89\x83\x4f\x83\x49\x81\x5b\x83\x76\x83\x93\x83\x56\x81\x5b\x83\x93");
  *(void**)self = lbl_1_data_1590;
  return self;
}

void* fn_1_43418(GameScene* self, s32 dtor) {
  if (self != nullptr) {
    __dt__Q26System9GameSceneFv(self, 0);
    if (dtor > 0) {
      operator delete(self);
    }
  }
  return self;
}

void fn_1_43470(void) {}

void fn_1_43474(void) {}

void fn_1_43478(void) {
  SectionMgr::sInstance->enterSection();
}

void fn_1_43484(void) {
  SectionMgr::sInstance->exitSection();
}

void fn_1_43490(void) {
  SectionMgr::sInstance->menuUpdate();
}

void* lbl_1_data_1590[24] = {
    nullptr,
    nullptr,
    (void*)&fn_1_43418,
    (void*)&calc__Q26System9GameSceneFv,
    (void*)&draw__Q26System9GameSceneFv,
    (void*)&enter__Q26System9GameSceneFv,
    (void*)&exit__Q26System9GameSceneFv,
    (void*)&reinit__Q26System9GameSceneFv,
    (void*)&incoming_childDestroy__Q23EGG5SceneFv,
    (void*)&outgoing_childCreate__Q23EGG5SceneFv,
    (void*)&isSpectating__Q26System9GameSceneFv,
    (void*)&getSpectatingCalcCount__Q26System9GameSceneFv,
    (void*)&fn_1_43490,
    (void*)&fn_1_43484,
    (void*)&fn_1_43470,
    (void*)&fn_1_43478,
    (void*)&onReinit__Q26System9GameSceneFv,
    (void*)&fn_1_43474,
    (void*)&onSpectatingEnd__Q26System9GameSceneFv,
    (void*)&getScreenCount__Q26System9GameSceneFv,
    (void*)&stopsWhilePaused__Q26System9GameSceneFv,
    (void*)&isPaused__Q26System9GameSceneFv,
    (void*)&vf58__Q26System9GameSceneFv,
    (void*)&vf5c__Q26System9GameSceneFv,
};

} // extern "C"
