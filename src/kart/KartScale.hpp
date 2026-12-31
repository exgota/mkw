#pragma once

#include <egg/math/eggVector.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartSettings.hpp>

namespace Kart {

class KartScale : public KartObjectProxy {
public:
  struct ShrinkScale {
    ~ShrinkScale();

    s32 mType;
    EGG::Vector3f mOffset;
    EGG::Vector3f mRate;
    EGG::Vector3f mScale;
    bool mActive;
    f32 mFrame;
    f32 mStartScale[4];
    f32 mTargetScale[4];

    void apply(s32 type);
    void calc();
  };
  static_assert(sizeof(ShrinkScale) == 0x50);

  struct CrushScale {
    ~CrushScale();

    s32 mState;
    bool mActive;
    f32 mFrame;
    EGG::Vector3f mScale;
  };
  static_assert(sizeof(CrushScale) == 0x18);

  explicit KartScale(const KartSettings* settings);
  virtual ~KartScale();

  void getThunderAnmScale(EGG::Vector3f* out, u8 type, f32 frame);
  void getPressAnmScale(EGG::Vector3f* out, f32 frame);

  void reset();
  void startShrink(bool inMega);
  void startCrush();
  void endCrush();
  void applyShrink(s32 type);
  void endShrink(bool inMega);
  void calc();
  void calcCrush();

  const EGG::Vector3f& shrinkScale() const { return mShrink.mScale; }
  const EGG::Vector3f& pressScale() const { return mCrush.mScale; }

  ShrinkScale mShrink;
  CrushScale mCrush;
};
static_assert(sizeof(KartScale) == 0x78);

} // namespace Kart
