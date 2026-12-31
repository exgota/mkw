// Adapted from the CC0 ss egg/gfx/eggScreen.cpp.
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include "eggScreen.hpp"

#include "eggStateGXInternal.hpp"

using namespace nw4r;

extern "C" {
extern u16 lbl_80386F48; // EFB width
extern u16 lbl_80386F4A; // EFB height

void DrawGX_clearEfb(const math::MTX34* mtx, bool color, bool alpha, bool z, nw4r::ut::Color value,
                     bool update);
void StateGX_setViewport(f32 x, f32 y, f32 width, f32 height, f32 near, f32 far);
void StateGX_setScissor(u32 x, u32 y, u32 width, u32 height);
void StateGX_setScissorBoxOffset(s32 x, s32 y);
u8 SCGetAspectRatio();
}

namespace EGG {

Screen::TVMode Screen::sTVMode;

Screen::TVModeInfo Screen::sTVModeInfo[TV_MODE_MAX] = {
    {608, 480, {1.0526316f, 1.0f}},
    {832, 480, {0.7692308f, 1.0f}},
    {640, 480, {1.0f, 1.0f}},
};

Screen* Screen::spRoot;
Screen::ChangeTVModeFunc Screen::sChangeTVModeFunc;
void* Screen::spChangeTVModeFuncInfo;
math::VEC2 Screen::sCanvasScale(1.0f, 1.0f);
math::VEC2 Screen::sCanvasOffset(0.0f, 0.0f);

void Screen::Initialize(const u16* maxX, const u16* maxY, Screen* userRoot) {
  sTVModeInfo[TV_MODE_4_3].width = maxX[0];
  sTVModeInfo[TV_MODE_4_3].height = maxY[0];
  sTVModeInfo[TV_MODE_16_9].width = maxX[1];
  sTVModeInfo[TV_MODE_16_9].height = maxY[1];
  sTVModeInfo[TV_MODE_UNK_3].width = lbl_80386F48;
  sTVModeInfo[TV_MODE_UNK_3].height = lbl_80386F4A;

  sTVModeInfo[TV_MODE_4_3].ratios.x = (f32)lbl_80386F48 / (f32)sTVModeInfo[TV_MODE_4_3].width;
  sTVModeInfo[TV_MODE_4_3].ratios.y = (f32)lbl_80386F4A / (f32)sTVModeInfo[TV_MODE_4_3].height;
  sTVModeInfo[TV_MODE_16_9].ratios.x = (f32)lbl_80386F48 / (f32)sTVModeInfo[TV_MODE_16_9].width;
  sTVModeInfo[TV_MODE_16_9].ratios.y = (f32)lbl_80386F4A / (f32)sTVModeInfo[TV_MODE_16_9].height;
  sTVModeInfo[TV_MODE_UNK_3].ratios.x = (f32)lbl_80386F48 / (f32)sTVModeInfo[TV_MODE_UNK_3].width;
  sTVModeInfo[TV_MODE_UNK_3].ratios.y = (f32)lbl_80386F4A / (f32)sTVModeInfo[TV_MODE_UNK_3].height;

  static Screen defaultRoot;
  defaultRoot.SetProjectionType(PROJ_ORTHO);
  defaultRoot.SetCanvasMode(CANVASMODE_1);
  defaultRoot.SetNearZ(0.0f);
  defaultRoot.SetFarZ(1.0f);

  userRoot = userRoot == NULL ? &defaultRoot : userRoot;
  spRoot = userRoot;
  userRoot->mParent = NULL;
  SetTVMode(sTVMode);
}

Screen::Screen()
    : Frustum(PROJ_PERSP, math::VEC2(sTVModeInfo[sTVMode].width, sTVModeInfo[sTVMode].height), 10.0f,
              100000.0f, CANVASMODE_1) {
  mParent = NULL;
  mPosition.x = 0.0f;
  mPosition.y = 0.0f;
  SetParent(NULL);
}

Screen::Screen(f32 x, f32 y, f32 width, f32 height, const Screen* parent, CanvasMode mode)
    : Frustum(PROJ_PERSP, math::VEC2(width, height), 10.0f, 100000.0f, mode) {
  mParent = NULL;
  mPosition.x = x;
  mPosition.y = y;
  SetParent(parent);
}

Screen::Screen(const Screen& other)
    : Frustum(other), mParent(other.mParent), mPosition(other.mPosition), mDataEfb(other.mDataEfb) {}

void Screen::SetProjectionGX() const {
  if (!(mFlags & FLAG_0x40)) {
    f32 sx, sy, ox, oy;
    GetGlobalScaleOffset(&sx, &sy, &ox, &oy);
    SetGlobalScaleOffset(sCanvasScale.x, sCanvasScale.y, sCanvasOffset.x, sCanvasOffset.y);
    Frustum::SetProjectionGX();
    SetGlobalScaleOffset(sx, sy, ox, oy);
  } else {
    Frustum::SetProjectionGX();
  }

  const DataEfb& efb = GetDataEfb();
  StateGX_setViewport(efb.vp.x1, efb.vp.y1, efb.vp.x2, efb.vp.y2, efb.vp.z1, efb.vp.z2);
  StateGX_setScissor(efb.vp.x1, efb.vp.y1, efb.vp.x2, efb.vp.y2);
  StateGX_setScissorBoxOffset(efb.sc_ox, efb.sc_oy);
  lbl_80385FB8 |= cFlag_40;
}

void Screen::CopyToG3D(g3d::Camera camera) const {
  f32 x1, x2, y1, y2;
  f32 z1, z2;
  if (!(mFlags & FLAG_0x40)) {
    f32 sx, sy, ox, oy;
    GetGlobalScaleOffset(&sx, &sy, &ox, &oy);
    SetGlobalScaleOffset(sCanvasScale.x, sCanvasScale.y, sCanvasOffset.x, sCanvasOffset.y);
    Frustum::CopyToG3D(camera);
    SetGlobalScaleOffset(sx, sy, ox, oy);
  } else {
    Frustum::CopyToG3D(camera);
  }

  const DataEfb& efb = GetDataEfb();
  y2 = efb.vp.y2;
  x2 = efb.vp.x2;
  y1 = efb.vp.y1;
  x1 = efb.vp.x1;
  z2 = efb.vp.z2;
  z1 = efb.vp.z1;
  camera.SetViewport(x1, y1, x2, y2);
  camera.SetViewportZRange(z1, z2);
  camera.SetScissor(efb.vp.x1, efb.vp.y1, efb.vp.x2, efb.vp.y2);
  camera.SetScissorBoxOffset(efb.sc_ox, efb.sc_oy);
}

void Screen::CopyFromAnother(const Screen& other) {
  Frustum::CopyFromAnother(other);
  mPosition = other.mPosition;
  mDataEfb = other.mDataEfb;
  SetParent(other.mParent);
}

void Screen::GetPosSizeInEfb() const {
  f32& x1 = mDataEfb.vp.x1;
  f32& y1 = mDataEfb.vp.y1;
  const TVModeInfo& info = sTVModeInfo[GetComputedTVMode()];

  if (mParent == NULL) {
    x1 = mPosition.x * sCanvasScale.x;
    y1 = mPosition.y * sCanvasScale.y;
  } else {
    mParent->ConvertToEfb(mPosition.x, mPosition.y, &x1, &y1);
  }

  mDataEfb.sc_oy = 0;
  mDataEfb.sc_ox = 0;
  if (x1 < 0.0f) {
    int x = x1;
    int negative = -x;
    mDataEfb.sc_ox = negative - (negative & 1);
    x1 = x1 - x;
  }
  if (y1 < 0.0f) {
    int y = y1;
    int negative = -y;
    mDataEfb.sc_oy = negative - (negative & 1);
    y1 = y1 - y;
  }

  if (mFlags & FLAG_0x02) {
    x1 -= (int)x1 & 1;
    y1 -= (int)y1 & 1;
  }

  mDataEfb.vp.x2 = info.ratios.x * mSize.x;
  mDataEfb.vp.y2 = info.ratios.y * mSize.y;
  if (mFlags & FLAG_0x04) {
    mDataEfb.vp.x2 -= (int)mDataEfb.vp.x2 & 3;
    mDataEfb.vp.y2 -= (int)mDataEfb.vp.y2 & 3;
  }
  mDataEfb.vp.x2 = (int)mDataEfb.vp.x2;
  mDataEfb.vp.y2 = (int)mDataEfb.vp.y2;
}

const Screen::DataEfb& Screen::GetDataEfb() const {
  if (IsChangeEfb()) {
    GetPosSizeInEfb();
    mDataEfb.vp.z1 = 0.0f;
    mDataEfb.vp.z2 = 1.0f;
    SetDirty(false);
  }
  return mDataEfb;
}

bool Screen::IsChangeEfb() const {
  if (IsDirty()) {
    return true;
  }
  if (mParent != NULL) {
    return mParent->IsChangeEfb();
  }
  return false;
}

void Screen::CalcMatrixForDrawQuad(math::MTX34* mtx, f32 x, f32 y, f32 sx, f32 sy) const {
  PSMTXScale(*mtx, sx, sy, 1.0f);
  mtx->mtx[0][3] = x;
  mtx->mtx[1][3] = mCanvasMode == CANVASMODE_0 ? y - sy : y;
  mtx->mtx[2][3] = 0.0f;
}

void Screen::FillBufferGX(u32 flags, ut::Color color, u32) const {
  if (flags != 0) {
    math::MTX34 drawMtx;
    Screen clone(mPosition.x, mPosition.y, mSize.x, mSize.y, mParent, CANVASMODE_1);

    if (mFlags & FLAG_0x08) {
      clone.SetUnkFlag8();
    }
    clone.SetNearZ(0.0f);
    clone.SetFarZ(1.0f);
    clone.SetFlag(FLAG_0x40);
    clone.SetProjectionType(PROJ_ORTHO);

    clone.SetProjectionGX();
    clone.CalcMatrixForDrawQuad(&drawMtx, 0.0f, 0.0f, mSize.x, mSize.y);
    DrawGX_clearEfb(&drawMtx, (flags & 1) ? true : false, (flags & 2) ? true : false,
                    (flags & 4) ? true : false, color, true);
  }
}

void Screen::GetGlobalPos(f32* outX, f32* outY) const {
  f32 parentX, parentY;
  const Screen* parent = GetParent();
  if (parent != NULL) {
    parent->GetGlobalPos(&parentX, &parentY);
    parent->ConvertToCanvasLU(mPosition.x, mPosition.y, outX, outY);
    f32 globalX = *outX + parentX;
    *outX = globalX;
    f32 globalY = *outY + parentY;
    *outY = globalY;
  } else {
    *outX = mPosition.x;
    *outY = mPosition.y;
  }
}

void Screen::SetTVMode(TVMode tvMode) {
  sTVMode = tvMode;
  if (spRoot != NULL) {
    spRoot->SetSizeX(GetSizeXMax());
    spRoot->SetSizeY(GetSizeYMax());
  }
  if (sChangeTVModeFunc != NULL) {
    sChangeTVModeFunc(spChangeTVModeFuncInfo);
  }
}

void Screen::SetTVModeDefault() {
  SetTVMode(SCGetAspectRatio() == 0 ? TV_MODE_4_3 : TV_MODE_16_9);
}

void Screen::ConvertToEfb(f32 x, f32 y, f32* outX, f32* outY) const {
  GetGlobalPos(outX, outY);
  ConvertToCanvasLU(x, y, &x, &y);
  const TVModeInfo& info = sTVModeInfo[GetComputedTVMode()];
  *outX = info.ratios.x * (*outX + x);
  *outY = info.ratios.y * (*outY + y);
}

} // namespace EGG
