// StateGX::frameInit. Adapted from the CC0 eggStateGX.cpp in ogws.
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <egg/core/eggDisplay.hpp>
#include <egg/core/eggSystem.hpp>
#include <egg/gfx/eggStateGXInternal.hpp>

extern "C" {
extern GXColor lbl_80386F5C;
}

static inline nw4r::ut::Color getDisplayClearColor(const EGG::Display* display) {
  return display->mClearColor;
}

static inline void setEfbClearColor(const GXColor& color) {
  lbl_80386F5C = color;
}

extern "C" {
void StateGX_initFrame() {
  StateGX_setPixelFmt(lbl_80386F4C, lbl_80386F50);
  GXInvalidateVtxCache();
  GXSetCurrentMtx(0);
  GXSetCoPlanar(0);
  GXSetClipMode(0);
  StateGX_resetGX();
  lbl_80385FB8 &= ~cFlag_40;
  nw4r::g3d::G3dReset();
  if ((lbl_80385FB8 & cFlag_EnableTMem) != 0) {
    nw4r::g3d::tmem::SetTMemLayout(lbl_80385FBC);
  }
  nw4r::ut::Color color = getDisplayClearColor(EGG::BaseSystem::sSystem->getDisplay());
  setEfbClearColor(*reinterpret_cast<const GXColor*>(&color));
}
} // extern "C"
