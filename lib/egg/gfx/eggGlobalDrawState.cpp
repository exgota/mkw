#include <egg/math/eggMatrix.hpp>
#include <rvl/gx/gxPixel.h>
#include <rvl/mtx/mtx.h>

extern "C" {
void GXSetDither(u8 dither);
struct StateGXCached {
  u8 _00[0x0c];
  u8 colorUpdate;
  u8 alphaUpdate;
  u8 dither;
  u8 dstAlphaEnable;
  u8 dstAlpha;
  u8 _11[0x0f];
};
extern StateGXCached lbl_80384520;
}

namespace EGG {

class ScreenBase {
public:
  u8 _00[0x38];
  virtual ~ScreenBase() {}
  virtual void SetProjectionGX() const = 0;
};

class GlobalDrawState {
public:
  static void beginDrawView(u16 cameraId, const Matrix34f& mtx,
                            const ScreenBase& screen);

  static const ScreenBase* spScreen;
  static u16 sCameraId;
  static u32 sDrawFlag;
  static Matrix34f sMtx;
};

const ScreenBase* GlobalDrawState::spScreen;
u16 GlobalDrawState::sCameraId;
u32 GlobalDrawState::sDrawFlag;
Matrix34f GlobalDrawState::sMtx;

void GlobalDrawState::beginDrawView(u16 cameraId, const Matrix34f& mtx,
                                    const ScreenBase& screen) {
  sCameraId = cameraId;
  spScreen = &screen;
  PSMTXCopy(mtx.mtx, sMtx.mtx);
}

static inline void GXSetColorUpdate_(bool enable) {
  GXSetColorUpdate(enable);
  lbl_80384520.colorUpdate = enable;
}

static inline void GXSetAlphaUpdate_(bool enable) {
  GXSetAlphaUpdate(enable);
  lbl_80384520.alphaUpdate = enable;
}

static inline void GXSetDither_(bool enable) {
  GXSetDither(enable);
  lbl_80384520.dither = enable;
}

static inline void GXSetDstAlpha_(bool enable, u8 alpha) {
  GXSetDstAlpha(enable, alpha);
  lbl_80384520.dstAlphaEnable = enable;
  lbl_80384520.dstAlpha = alpha;
}

extern "C" void SetsUpdatesandDitherGX(bool opa, bool b2) {
  (void)opa;
  GXSetColorUpdate_((GlobalDrawState::sDrawFlag & 1) != 0);
  GXSetAlphaUpdate_((GlobalDrawState::sDrawFlag & 2) != 0);
  GXSetDither_((GlobalDrawState::sDrawFlag & 4) != 0);
  GXSetDstAlpha_(false, 0);
  if (b2 && GlobalDrawState::spScreen != nullptr) {
    GlobalDrawState::spScreen->SetProjectionGX();
  }
}

} // namespace EGG
