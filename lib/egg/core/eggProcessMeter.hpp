#pragma once

#include <egg/core/eggThread.hpp>

#include <nw4r/ut/utColor.hpp>

namespace EGG {

class PerformanceView {
public:
  virtual void measureBeginFrame() = 0;

  virtual void measureEndFrame() = 0;

  virtual void measureBeginRender() = 0;

  virtual void measureEndRender() = 0;

  virtual void callbackDrawSync(u16 token) = 0;

  virtual void unused() {}

  virtual void draw() = 0;

  virtual void setVisible(bool visible) = 0;

  virtual bool isVisible() = 0;
};

template <class T, u16 TOffset> class TNw4rList : public nw4r::ut::List {
public:
  TNw4rList() { List_Init(this, TOffset); }
};

class ProcessMeter : public Thread, public PerformanceView {
public:
  class ProcessBar {
  public:
    enum Flags {
      HIDDEN = 1,
    };

    ProcessBar(const nw4r::ut::Color& color, f32 posY, f32 dimY);

    bool update(f32 posX);

    bool update(s32 startTickInFrame);

    void draw();

    void draw(f32 posY, f32 dimY);

    f32 mPosX;
    f32 mDimX;
    u32 mStartTick;
    u32 mEndTick;
    nw4r::ut::Color mColor;
    f32 mPosY;
    f32 mDimY;
    u8 mFlags;
    nw4r::ut::Node mNode;
  };

  class CpuMonitor {
  public:
    CpuMonitor(const nw4r::ut::Color& color, f32 posY);

    virtual void show();

    virtual void hide();

    virtual void measureBegin();

    virtual void measureEnd();

    ProcessBar mCpuBar;
  };

  class CpuGpMonitor;

  struct GpFuture {
    void* mWritePtr;
    u16 mToken;
    GpFuture* mNext;
    CpuGpMonitor* mCpuGpMonitor;
  };

  class CpuGpMonitor : public CpuMonitor {
  public:
    enum NextFuture {
      NEXT_FUTURE_NONE = 0,
      NEXT_FUTURE_BEGIN = 1,
      NEXT_FUTURE_END = 2,
    };

    CpuGpMonitor(u32 cpuColor, u32 gpColor, f32 cpuPosY,
                 f32 gpPosY);

    void show() override;

    void hide() override;

    void measureBegin() override;

    void measureEnd() override;

    ProcessBar mGpBar;
    u16 mNextFuture;
    ProcessMeter* mProcessMeter;
    GpFuture mBeginFuture;
    GpFuture mEndFuture;
  };

public:
  enum Flags {
    VISIBLE = 1,
    FLAG_2 = 2,
  };

  explicit ProcessMeter(bool showGp);

  ~ProcessMeter() override {}

  void* run() override;

  void setVisible(bool visible) override;

  bool isVisible() override;

  void callbackDrawSync(u16 token) override;

  void measureBeginFrame() override;

  void measureEndFrame() override;

  void measureBeginRender() override;

  void measureEndRender() override;

  void draw() override;

  void setDrawSync(GpFuture* nextGpFuture);

  void append(CpuMonitor* cpuMonitor);

  void append(CpuGpMonitor* cpuGpMonitor);

  void draw(f32 width, f32 height, u32 tickPerFrame);

  void drawSetting(f32 width, f32 height, f32 unk);

  inline void setRegion(f32 posX, f32 posY, f32 width, f32 height) {
    _50 = posX;
    _54 = posY;
    _58 = width;
    _5c = height;
  }

public:
  nw4r::ut::Color _4c;
  f32 _50;
  f32 _54;
  f32 _58;
  f32 _5c;
  TNw4rList<ProcessBar, 0x20> mBarList;
  GpFuture* mHeadGpFuture;
  GpFuture* mTailGpFuture;
  ProcessBar mBgBar;
  CpuMonitor mCpuMonitor;
  CpuGpMonitor mCpuGpMonitor;
  u32 _144;
  f32 mBgBarDimY;
  u32 _14c; // TODO check type
  u16 mToken;
  u8 mFlags;
  u8 _153;
};

} // namespace EGG
