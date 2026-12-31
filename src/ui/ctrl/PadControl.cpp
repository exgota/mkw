// The controls that show which controller a player uses: the pad icon (plain and scaling)
// and the window of the pages that wait for a pad.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/PadControl.hpp>

#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

enum {
  ANIMATION_GROUP_LOOP = 0,
  ANIMATION_GROUP_PLAYER = 1,
  ANIMATION_GROUP_PAD_TYPE = 2,
  ANIMATION_GROUP_VALIDITY = 3,
  ANIMATION_GROUP_OK = 4,
};

enum {
  PLAYER_ANIMATION_1P = 0,
  PLAYER_ANIMATION_2P = 1,
  PLAYER_ANIMATION_3P = 2,
  PLAYER_ANIMATION_4P = 3,
  PLAYER_ANIMATION_MENU = 4,
};

enum {
  PAD_TYPE_ANIMATION_INVALID = 0,
  PAD_TYPE_ANIMATION_CORE = 1,
  PAD_TYPE_ANIMATION_FREESTYLE = 2,
  PAD_TYPE_ANIMATION_CLASSIC = 3,
  PAD_TYPE_ANIMATION_DOLPHIN = 4,
};

enum { MESSAGE_ID_PLAYER = 0x251e };

NW4R_UT_RTTI_DEF_DERIVED(PadControl, LayoutUIControl);

const char* PadControl::getTypeName() const { return "PadControl"; }

PadControl::PadControl() {}

PadControl::~PadControl() {}

void PadControl::load(const char* folderName, const char* ctrName, const char* variant,
                      s32 hudSlotId, bool isMultiplayer, s32 padSource, u32 padId) {
  mHudSlotId = hudSlotId;
  mIsMultiplayer = isMultiplayer;
  mPadSource = padSource;
  mPadId = padId;
  {
    ControlLoader loader(this);
    const char* animations[] = {
        "Loop",     "Loop",       nullptr,
        "Player",   "1P",         "2P",      "3P",        "4P",      "Menu",    nullptr,
        "PadType",  "InvalidPad", "Core",    "FreeStyle", "Classic", "Dolphin", nullptr,
        "Validity", "Valid",      "Invalid", nullptr,
        "OK",       "OK",         "OKStop",  nullptr,
        nullptr,
    };
    loader.load(folderName, ctrName, variant, animations);
  }
  updateFromParams();
}

void PadControl::initSelf() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_LOOP).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
  updateFromParams();
}

//! Follow the pad of the player, and dim the icon while no controller is connected.
void PadControl::onUpdate() {
  if (mPadSource != PAD_FIXED && mHudSlotId != -1) {
    s32 lastPadId = mPadId;
    switch (mPadSource) {
    case PAD_CURRENT:
      mPadId = SectionMgr::sInstance->pad.getCurrentID(mHudSlotId);
      break;
    case PAD_NEW:
      mPadId = SectionMgr::sInstance->pad.getNewID(mHudSlotId);
      break;
    }
    if (static_cast<s32>(mPadId) != lastPadId) {
      updateFromParams();
    }
  }

  bool isMissing = !SectionMgr::sInstance->pad.hasAController(mHudSlotId);
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_VALIDITY).playAnimationAtFrame(isMissing, 0.0f);
}

void PadControl::setParams(s32 hudSlotId, bool isMultiplayer, s32 padSource) {
  mHudSlotId = hudSlotId;
  mIsMultiplayer = isMultiplayer;
  mPadSource = padSource;
  updateFromParams();
}

void PadControl::setPadID(u32 padId) {
  mPadId = padId;
  updateFromParams();
}

void PadControl::registerPad() {
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_OK).playAnimationAtFrame(0, 0.0f);
}

//! Pick the colour, the picture of the controller and the number for the current values.
void PadControl::updateFromParams() {
  u32 player;
  if (mIsMultiplayer) {
    switch (mHudSlotId) {
    case 0:
      player = PLAYER_ANIMATION_1P;
      break;
    case 1:
      player = PLAYER_ANIMATION_2P;
      break;
    case 2:
      player = PLAYER_ANIMATION_3P;
      break;
    case 3:
      player = PLAYER_ANIMATION_4P;
      break;
    default:
      player = PLAYER_ANIMATION_MENU;
      break;
    }
  } else {
    player = PLAYER_ANIMATION_MENU;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_PLAYER).playAnimationAtFrame(player, 0.0f);

  u32 padType;
  switch (static_cast<s32>(mPadId & 0xf)) {
  case 1:
    padType = PAD_TYPE_ANIMATION_CORE;
    break;
  case 2:
    padType = PAD_TYPE_ANIMATION_FREESTYLE;
    break;
  case 3:
    padType = PAD_TYPE_ANIMATION_CLASSIC;
    break;
  case 4:
    padType = PAD_TYPE_ANIMATION_DOLPHIN;
    break;
  default:
    padType = PAD_TYPE_ANIMATION_INVALID;
    break;
  }
  mAnimator.getAnimationGroupById(ANIMATION_GROUP_PAD_TYPE).playAnimationAtFrame(padType, 0.0f);

  if (mPadId & 0xff0) {
    Text::Info info;
    info.mPlayerId[0] = mHudSlotId;
    info.mUseColoredBorder = mIsMultiplayer;
    setMessage(MESSAGE_ID_PLAYER, &info);
  } else {
    resetMsg();
  }
}

NW4R_UT_RTTI_DEF_DERIVED(PadControlScaleFade, PadControl);

const char* PadControlScaleFade::getTypeName() const { return "PadControlScaleFade"; }

PadControlScaleFade::PadControlScaleFade() {}

PadControlScaleFade::~PadControlScaleFade() {}

static inline f32 absolute(f32 value) {
  if (value > 0.0f) {
    return value;
  }
  return -value;
}

void PadControlScaleFade::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  f32 scale = 1.0f - absolute(curFrame);
  positionAndScale.scale.x = scale;
  positionAndScale.scale.y = scale;
  solve_screenSpace();
}

NW4R_UT_RTTI_DEF_DERIVED(RecognizePadWindow, LayoutUIControl);

const char* RecognizePadWindow::getTypeName() const { return "RecognizePadWindow"; }

RecognizePadWindow::RecognizePadWindow() {}

RecognizePadWindow::~RecognizePadWindow() {}

void RecognizePadWindow::load(const char* folderName, const char* ctrName, const char* variant) {
  ControlLoader loader(this);
  const char* animations[] = {nullptr, nullptr};
  loader.load(folderName, ctrName, variant, animations);
}

void RecognizePadWindow::initSelf() {}

void RecognizePadWindow::onUpdate() {}

void RecognizePadWindow::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  f32 scale = curFrame > 0.0f ? 1.0f - curFrame : 1.0f + curFrame;
  positionAndScale.scale.x = scale;
  positionAndScale.scale.y = scale;
  solve_screenSpace();
}

} // namespace UI
