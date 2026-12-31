// Manager of the HOME button menu. Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include "system/HomeMenuMgr.hpp"
#include "system/KPadDirector.hpp"

#include <egg/core/eggDecomp.hpp>
#include <host_system/RKSystem.hpp>
#include <host_system/SystemManager.hpp>
#include <net/NetManager.hpp>
#include <rvl/gx/gx.h>
#include <rvl/gx/gxAttr.h>
#include <rvl/gx/gxGeometry.h>
#include <rvl/gx/gxLight.h>
#include <rvl/gx/gxPixel.h>
#include <rvl/gx/gxTev.h>
#include <rvl/gx/gxTexture.h>
#include <rvl/gx/gxTransform.h>
#include <rvl/mtx/mtx.h>
#include <rvl/os/os.h>
#include <rvl/os/osThread.h>
#include <rvl/pad/pad.h>
#include <rvl/sc/scapi.h>
#include <rvl/vi.h>
#include <sound/AudioManager.hpp>
#include <string.h>
#include <system/GameScene.hpp>
#include <system/ResourceManager.hpp>
#include <ui/section/SectionMgr.hpp>

/// A color as the graphics library takes it: one word
struct ColorWord {
  u8 r, g, b, a;
} ALIGN(4);

namespace Graphics {
#ifdef __MWERKS__
extern "C" void GXSetTevColor(int id, ColorWord color);
#else
static inline void GXSetTevColor(int id, ColorWord color) {
  GXColor c = {color.r, color.g, color.b, color.a};
  ::GXSetTevColor(static_cast<GXTevRegID>(id), c);
}
#endif
}

extern "C" {
void AudioManager_enterHBM(Audio::Manager* manager);               // the menu opens
void AudioManager_exitHBM(Audio::Manager* manager, s32 selected); // the menu closes
void fn_1_55138(s32 a);
}

namespace System {

// Padded to the borders the original strings start on
static const char cMessagesPath[16] = "/hbm/home.csv";
static const char cLayoutPathJapanese[20] = "/hbm/homeBtn.szs";
static const char cLayoutPathEnglish[24] = "/hbm/homeBtn_ENG.szs";
static const char cLayoutPathGerman[24] = "/hbm/homeBtn_GER.szs";
static const char cLayoutPathFrench[24] = "/hbm/homeBtn_FRA.szs";
static const char cLayoutPathSpanish[24] = "/hbm/homeBtn_SPA.szs";
static const char cLayoutPathItalian[24] = "/hbm/homeBtn_ITA.szs";
static const char cLayoutPathDutch[28] = "/hbm/homeBtn_NED.szs";
static const char cConfigPath[16] = "/hbm/config.txt";
static const char cSpeakerSoundsPath[20] = "/hbm/SpeakerSe.arc";
static const char cIconPath[24] = "/hbm/homeBtnIcon.tpl";
static const char cSoundsPath[24] = "/hbm/HomeButtonSe.arc";

// Constant, but the original keeps these pointers in .data
__declspec(section ".data") static const char* const sMessagesPath = cMessagesPath;
static const char* sLayoutPaths[] = {
    cLayoutPathJapanese, cLayoutPathEnglish, cLayoutPathGerman, cLayoutPathFrench,
    cLayoutPathSpanish,  cLayoutPathItalian, cLayoutPathDutch,
};
__declspec(section ".data") static const char* const sConfigPath = cConfigPath;
__declspec(section ".data") static const char* const sSpeakerSoundsPath = cSpeakerSoundsPath;
__declspec(section ".data") static const char* const sIconPath = cIconPath;
__declspec(section ".data") static const char* const sSoundsPath = cSoundsPath;

HomeMenuMgr* HomeMenuMgr::sInstance;

HomeMenuMgr* HomeMenuMgr::createInstance(EGG::Heap* heap) {
  if (sInstance == nullptr) {
    sInstance = new HomeMenuMgr(heap);
  }
  return sInstance;
}

void HomeMenuMgr::destroyInstance() {
  if (sInstance != nullptr) {
    delete sInstance;
    sInstance = nullptr;
  }
}

HomeMenuMgr::~HomeMenuMgr() { delete[] mMemory; }

__declspec(noinline) void* HomeMenuMgr::loadFile(const char* path, EGG::Heap* heap,
                                                 bool isCompressed, u32* size) {
  u32 fileSize;
  u8* file = SystemManager::ripFromDisc(path, heap, false, &fileSize);
  if (isCompressed) {
    u32 expandedSize = EGG::Decomp::getExpandSize(file);
    u8* expanded = new (heap, 0x20) u8[expandedSize];
    EGG::Decomp::decodeSZS(file, expanded);
    heap->free(file);
    if (size != nullptr) {
      *size = expandedSize;
    }
    file = expanded;
  } else if (size != nullptr) {
    *size = fileSize;
  }
  return file;
}

void* HomeMenuMgr::load(const char* path, EGG::Heap* heap, bool isCompressed, u32* size) {
  return loadFile(path, heap, isCompressed, size);
}

HomeMenuMgr::HomeMenuMgr(EGG::Heap* heap)
    : mMemory(nullptr), mIcon(nullptr), mIsActive(false), mIsAllowed(true), mIconStartTick(0),
      mIconState(ICON_HIDDEN), mSelected(HBM_SELECT_NULL) {
  int language = SCGetLanguage();
  ResourceManager::spInstance.nonvol->loadSystemResource(1, heap);
  ResourceManager::spInstance.nonvol->loadSystemResource(2, heap);

  mInfo.layoutBuf = load(sLayoutPaths[language], heap, true, nullptr);
  mInfo.spkSeBuf = load(sSpeakerSoundsPath, heap, false, nullptr);
  mInfo.msgBuf = load(sMessagesPath, heap, false, nullptr);
  u32 configSize;
  mInfo.configBuf = load(sConfigPath, heap, false, &configSize);
  mInfo.configBufSize = configSize;
  mIcon = (TPLPalette*)load(sIconPath, heap, false, nullptr);
  TPLBind(mIcon);

  mInfo.backFlag = false;
  mInfo.region = language;
  mInfo.cursor = false;
  mInfo.adjust.x = 1.3684211f;
  mInfo.adjust.y = 1.0f;
  mInfo.frameDelta = 1.0f;
  mInfo.soundCallback = nullptr;
  mMemory = new (heap, 0x20) u8[0x80000];
  mInfo.mem = mMemory;
  mInfo.memSize = 0x80000;

  void* sounds = load(sSoundsPath, heap, false, nullptr);
  HBMCreate(&mInfo);
  u8* soundMemory = new (heap, 0x20) u8[0x18700];
  HBMCreateSound(sounds, soundMemory, 0x18700);
  HBMSetAdjustFlag(SystemManager::sInstance->mAspectRatio != 0);
}

void HomeMenuMgr::clearControllerData() {
  memset(&mControllers, 0, sizeof(mControllers));
  for (int i = 0; i < 4; i++) {
    memset(&mStatuses[i], 0, sizeof(KPADStatus));
    mStatuses[i].wpad_err = -4;
  }
}

void HomeMenuMgr::open() {
  mIsActive = true;
  mWas30Fps = RKSystem::getStaticInstance()->_69;
  if (getGameScene() != nullptr) {
    getGameScene()->setFramerate(false);
  }
  AudioManager_enterHBM(Audio::Manager::sInstance);
  UI::SectionMgr::sInstance->pause();
  KPadDirector::spInstance->enableDpds(mDpdStates);
  HBMInit();
  clearControllerData();
  updateControllerData(&mControllers);
  HBMCalc(&mControllers);
}

void HomeMenuMgr::close() {
  mSelected = HBMGetSelectBtnNum();
  mIsActive = false;
  if (getGameScene() != nullptr) {
    getGameScene()->setFramerate(mWas30Fps);
  }
  AudioManager_exitHBM(Audio::Manager::sInstance, mSelected);
  UI::SectionMgr::sInstance->resume();
  KPadDirector::spInstance->restoreDpds(mDpdStates);
  switch (mSelected) {
  case HBM_SELECT_BTN1:
    UI::SectionMgr::sInstance->requestGoToWiiMenu();
    break;
  case HBM_SELECT_BTN2:
    if (SystemManager::sInstance->doShutDown) {
      UI::SectionMgr::sInstance->requestPowerOff();
    } else {
      UI::SectionMgr::sInstance->handleHomeAction();
    }
    break;
  }
}

static inline f32 clampPointer(f32 value) {
  return value > 1.0f ? 1.0f : value < -1.0f ? -1.0f : value;
}

//! @brief Move the pointer with the Classic Controller.
bool HomeMenuMgr::movePointer(KPADStatus* status, Vec2* position) {
  static const u32 cDpadButtons = CLASSIC_BUTTON_UP | CLASSIC_BUTTON_LEFT | CLASSIC_BUTTON_DOWN |
                                  CLASSIC_BUTTON_RIGHT;
  static const f32 cPointerSpeed = 0.03515625f;
  static const f32 cPointerDiagonalSpeed = 0.024858983f;

  bool isMoved = true;
  switch (status->ex_status.cl.hold & cDpadButtons) {
  case CLASSIC_BUTTON_UP:
    position->y -= cPointerSpeed;
    break;
  case CLASSIC_BUTTON_LEFT:
    position->x -= cPointerSpeed;
    break;
  case CLASSIC_BUTTON_DOWN:
    position->y += cPointerSpeed;
    break;
  case CLASSIC_BUTTON_RIGHT:
    position->x += cPointerSpeed;
    break;
  case CLASSIC_BUTTON_UP | CLASSIC_BUTTON_LEFT:
    position->y -= cPointerDiagonalSpeed;
    position->x -= cPointerDiagonalSpeed;
    break;
  case CLASSIC_BUTTON_UP | CLASSIC_BUTTON_RIGHT:
    position->y -= cPointerDiagonalSpeed;
    position->x += cPointerDiagonalSpeed;
    break;
  case CLASSIC_BUTTON_DOWN | CLASSIC_BUTTON_LEFT:
    position->y += cPointerDiagonalSpeed;
    position->x -= cPointerDiagonalSpeed;
    break;
  case CLASSIC_BUTTON_DOWN | CLASSIC_BUTTON_RIGHT:
    position->y += cPointerDiagonalSpeed;
    position->x += cPointerDiagonalSpeed;
    break;
  default:
    isMoved = false;
    break;
  }
  if (isMoved) {
    position->x = clampPointer(position->x);
    position->y = clampPointer(position->y);
    return true;
  }

  bool isStickUsed = true;
  f32 x = clampPointer(cPointerSpeed * status->ex_status.cl.lstick.x);
  f32 y = clampPointer(cPointerSpeed * status->ex_status.cl.lstick.y);
  if (0.0f == x && 0.0f == y) {
    isStickUsed = false;
  }
  if (isStickUsed) {
    position->x = clampPointer(position->x + x);
    position->y = clampPointer(position->y - y);
    return true;
  }
  return false;
}

void HomeMenuMgr::updateControllerData(HBMControllerData* controllers) {
  Vec2* position;
  HBMKPadData* data;
  u32 i;
  for (i = 0; i < 4; i++) {
    data = &controllers->wiiCon[(u8)i];
    KPadWiiController* controller = KPadDirector::spInstance->getWiiController(i);
    data->kpad = nullptr;
    if (controller->mIsConnected) {
      u32 type;
      WPADProbe((u8)i, &type);
      if (controller->mKpadStatuses[0].wpad_err == -7) {
        controller->mKpadStatuses[0].wpad_err = 0;
        controller->mKpadStatuses[0].dev_type = 0;
        type = 0;
      }
      position = &data->pos;
      mStatuses[(u8)i] = controller->mKpadStatuses[0];
      data->kpad = &mStatuses[(u8)i];
      data->use_devtype = type;
      if (!movePointer(&mStatuses[(u8)i], position) && mStatuses[(u8)i].dpd_valid_fg > 0) {
        position->x = controller->mKpadStatuses[0].pos.x;
        data->pos.y = controller->mKpadStatuses[0].pos.y;
      }
    }
  }
}

void HomeMenuMgr::showIcon() {
  if ((u32)mIconState > ICON_VISIBLE) {
    mIconStartTick = OSGetTick();
    mIconState = ICON_FADE_IN;
    mIconAlpha = 0;
  }
}

void HomeMenuMgr::calcIcon() {
  f32 time = OSTicksToMilliseconds(OSGetTick() - mIconStartTick);
  switch (mIconState) {
  case ICON_FADE_IN:
    mIconAlpha = 255.9f * (time / 250.0f);
    if (time >= 250.0f) {
      mIconStartTick = OSGetTick();
      mIconState = ICON_VISIBLE;
      mIconAlpha = 255;
    }
    break;
  case ICON_VISIBLE:
    if (mIsActive || time >= 1000.0f) {
      mIconStartTick = OSGetTick();
      mIconState = ICON_FADE_OUT;
    }
    break;
  case ICON_FADE_OUT:
    mIconAlpha = 255.9f * ((250.0f - time) / 250.0f);
    if (time >= 250.0f) {
      mIconAlpha = 0;
      mIconState = ICON_HIDDEN;
    }
    break;
  }
}

void HomeMenuMgr::calc() {
  HBMUpdateSound();
  calcIcon();
  if (RKSystem::spInstance->mSceneMgr->getCurrentFader()->getStatus() != EGG::Fader::ESTATUS_HIDDEN) {
    return;
  }
  Net::NetManager::spInstance->isConnectionStateIdleOrInMM();
  if (mIsActive) {
    if (!SystemManager::sInstance->_B6 &&
        (SystemManager::sInstance->doRestart || SystemManager::sInstance->doShutDown)) {
      HBMStartBlackOut();
      SystemManager::sInstance->_B6 = true;
    } else {
      updateControllerData(&mControllers);
      if (HBMCalc(&mControllers) != HBM_SELECT_NULL) {
        close();
      }
    }
  } else {
    bool isAllowed = mIsAllowed;
    if (SystemManager::sInstance->doShutDown) {
      UI::SectionMgr::sInstance->requestPowerOff();
    } else if (SystemManager::sInstance->doRestart) {
      UI::SectionMgr::sInstance->handleHomeAction();
    } else {
      bool isHandled = false;
      for (u32 i = 0; i < 4; i++) {
        if (isHandled) {
          break;
        }
        if (KPadDirector::spInstance->getWiiController(i)->isPressed(0x80)) {
          if (isAllowed) {
            open();
            mIsActive = true;
          } else {
            showIcon();
          }
          isHandled = true;
        }
      }
    }
  }
}

void HomeMenuMgr::resetControllerData() {
  mIconAlpha = 0;
  mIconState = ICON_HIDDEN;
  if (SystemManager::sInstance->doShutDown) {
    SystemManager::sInstance->shutdownSystem();
  } else if (SystemManager::sInstance->doRestart) {
    GameScene::clearRaceConfig();
    PADRecalibrate(0xf0000000);
    mIsActive = false;
  } else if (mSelected == HBM_SELECT_BTN1) {
    SystemManager::sInstance->returnToMenu();
  } else if (mSelected == HBM_SELECT_BTN2) {
    GameScene::clearRaceConfig();
    PADRecalibrate(0xf0000000);
    VISetBlack(false);
    VIFlush();
  }
  mSelected = HBM_SELECT_NULL;
}

void HomeMenuMgr::setupDraw() {
  Mtx44 projection;
  Mtx position;
  if (SystemManager::sInstance->mAspectRatio == 0) {
    C_MTXOrtho(projection, 228.0f, -228.0f, -304.0f, 304.0f, 0.0f, 500.0f);
  } else {
    C_MTXOrtho(projection, 228.0f, -228.0f, -416.0f, 416.0f, 0.0f, 500.0f);
  }
  GXSetProjection(projection[0], 1);
  PSMTXIdentity(position);
  GXLoadPosMtxImm(position, 3);
  GXClearVtxDesc();
  GXSetVtxAttrFmt(4, GX_ATTR_VTX_POS, 0, 4, 0);
  GXSetVtxAttrFmt(4, GX_ATTR_VTX_CLR, 0, 1, 0);
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxDesc(GX_ATTR_VTX_CLR, 1);
  GXSetNumChans(1);
  GXSetNumTexGens(0);
  GXSetNumTevStages(1);
  GXSetTevOrder(0, 0xff, 0xff, 4);
  GXSetTevOp(GX_TEV_STAGE_ID_0, 4);
  GXSetBlendMode(0, 0, 0, 0);
  GXSetZMode(true, 3, true);
  GXSetCurrentMtx(3);
  fn_1_55138(0);
}

static inline void writeVertex(s16 x, s16 y, s16 s, s16 t) {
  WGPIPE.s = x;
  WGPIPE.s = y;
  WGPIPE.s = s;
  WGPIPE.s = t;
}

static inline ColorWord toWord(const GXColor& color) {
  u32 word = *reinterpret_cast<const u32*>(&color);
  return *reinterpret_cast<ColorWord*>(&word);
}

static inline ColorWord getIconColor(u8 alpha) {
  GXColor color = {255, 255, 255, alpha};
  return toWord(color);
}

void HomeMenuMgr::drawIcon() {
  GXClearVtxDesc();
  GXSetVtxAttrFmt(5, GX_ATTR_VTX_POS, 0, 3, 0);
  GXSetVtxAttrFmt(5, GX_ATTR_VTX_TEX_COORD, 1, 3, 0);
  GXSetVtxDesc(GX_ATTR_VTX_POS, 1);
  GXSetVtxDesc(GX_ATTR_VTX_TEX_COORD, 1);
  GXSetNumChans(1);
  GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXSetNumTexGens(1);
  GXSetTexCoordGen2(0, 1, 4, 0x3c, 0, 0x7d);
  GXSetNumTevStages(1);
  Graphics::GXSetTevColor(1, getIconColor(mIconAlpha));
  GXSetTevOrder(0, 0, 0, 0xff);
  GXSetTevColorIn(GX_TEV_STAGE_ID_0, 15, 15, 15, 8);
  GXSetTevColorOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  GXSetTevAlphaIn(GX_TEV_STAGE_ID_0, 7, 1, 4, 7);
  GXSetTevAlphaOp(GX_TEV_STAGE_ID_0, 0, 0, 0, 1, 0);
  GXSetBlendMode(1, 4, 5, 0);
  GXSetZMode(false, 3, false);
  GXSetCurrentMtx(3);

  GXTexObj texture;
  TPLGetGXTexObjFromPalette(mIcon, &texture, 0);
  GXLoadTexObj(&texture, 0);

  int x = 312;
  int y = 192;
  int height = 56;
  int width = 56;
  if (SystemManager::sInstance->mAspectRatio == 0) {
    x = 214;
    y = 192;
    height = 56;
    width = 56;
  }
  GXBegin(0x80, 5, 4);
  writeVertex(x, y - height, 0, 1);
  writeVertex(x, y, 0, 0);
  writeVertex(x + width, y, 1, 0);
  writeVertex(x + width, y - height, 1, 1);
}

void HomeMenuMgr::draw() {
  bool isSetUp = false;
  if (mIsActive) {
    setupDraw();
    HBMDraw();
    isSetUp = true;
  }
  if (mIconState != ICON_HIDDEN && mIcon != nullptr) {
    if (!isSetUp) {
      setupDraw();
    }
    drawIcon();
  }
}

} // namespace System
