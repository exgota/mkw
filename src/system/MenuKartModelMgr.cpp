// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/MenuKartModel.hpp
#include "system/MenuModelMgr.hpp"

#include "model/ScnMgr.hpp"
#include "model/TextureHolder.hpp"
#include "system/MenuModelBRRESHandle.hpp"
#include "system/ResourceManager.hpp"
#include "system/WeightClass.hpp"
#include "ui/page/Menu/KartSelect.hpp"
#include "ui/section/SectionMgr.hpp"

#include <stdio.h>

using System::ResourceManager;
using UI::SectionMgr;
using UI::Pages::KartSelect;

extern "C" {
extern const EGG::Vector3f RKSystem_ey;
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_div(const EGG::Vector3f& v, f32 s);
u8 GetLocalPlayerCount(); // number of local players
}

enum { ARCHIVE_MENU = 2 };
enum { TEXTURE_FORMAT_RGB5A3 = 5 };
enum { VEHICLE_COUNT = 12 };
#define DEGREES_TO_RADIANS 0.017453292f

static inline UI::Section* getSection() {
  return SectionMgr::sInstance->mCurSection;
}

inline EGG::Vector3f MenuKartModel::getRotation() const {
  return Vec3_div(Vec3_scale(Vec3_scale(Vec3_scale(RKSystem_ey, 90.0f + mAngle), 2.0f), 3.1415927f), 720.0f);
}

inline EGG::Vector3f MenuKartModel::getSeatPosition(f32 scale) const {
  return Vec3_scale(mDriver->getSeatPosition(), scale);
}

inline void MenuKartModel::setKartScale(f32 scale) {
  mModel->setScale(EGG::Vector3f(scale, scale, scale));
}

inline void MenuKartModel::setDriverScale(f32 scale) {
  mDriver->setScale(EGG::Vector3f(scale, scale, scale));
}

MenuKartModel::MenuKartModel() : mFlags(0) {}

MenuKartModel::~MenuKartModel() {}

bool MenuKartModel::load(u8 playerId, s32 characterId, s32 vehicleId, EGG::Heap* heap, u16 pictureWidth,
                         u16 pictureHeight) {
  mCharacterId = characterId;
  mVehicleId = vehicleId;
  mModel = new (heap, 4) ModelDirector(2, 0);
  mPictureModel.mModel = new (heap, 4) ModelDirector(4, 0);
  mDriver = MenuModelMgr::sInstance->mDriverModels->mPlayers[playerId].mModel;
  mAllocator = new (heap, 4) EGG::Allocator(heap, 0x20);
  ScnMgr::setHeap(heap);
  ScnMgr::setAllocator(mAllocator);

  MenuModelBRRESHandle handle;
  if (handle.bindKart(playerId, vehicleId, MenuModelMgr::sInstance->mKartModels->mPlayers[playerId].mTeam)) {
    handle.loadKart(mModel, MenuModelMgr::sInstance->mKartModels->mPlayers[playerId].mTeam);
  }
  if (!isVehicleAvailable(vehicleId, VEHICLE_RESTRICTION_NONE)) {
    mFlags |= FLAG_LOCKED;
  } else if (GetLocalPlayerCount() == 1 && playerId == 0) {
    EGG::Heap* pictureHeap = MenuModelMgr::sInstance->getPictureHeap();
    ScnMgr::setHeap(pictureHeap, new (pictureHeap, 4) EGG::Allocator(pictureHeap, 0x20));
    MenuModelBRRESHandle pictureHandle;
    if (pictureHandle.bindKart(playerId, vehicleId, System::BATTLE_TEAM_NONE)) {
      pictureHandle.loadKart(mPictureModel.mModel, System::BATTLE_TEAM_NONE);
    }
    mPicture = new (pictureHeap, 4) TextureHolder(pictureWidth, pictureHeight, TEXTURE_FORMAT_RGB5A3, pictureHeap);
    ScnMgr::setHeap(heap);
    ScnMgr::setAllocator(mAllocator);
  }
  return true;
}

void MenuKartModel::init() {
  if (mModel->isLoaded()) {
    mAngle = 0.0f;
  }
  if (mPictureModel.mModel->isLoaded()) {
    s32 rowCount = 6;
    f32 x = 0.0f;
    f32 y = -35.0f;
    f32 z = -1000.0f;
    f32 rotationX = 0.0f;
    f32 rotationY = -90.0f;
    f32 rotationZ = 0.0f;
    f32 scale = 0.6f;
    if (getSection()->mPages[UI::PAGE_KART_SELECT] != nullptr) {
      rowCount = KartSelect::getPageById()->mRowCount;
    }
    switch (rowCount) {
    case 6:
      switch (getVehicleWeightClass(mVehicleId)) {
      case WEIGHT_CLASS_LIGHT:
        scale = 0.65f;
        break;
      case WEIGHT_CLASS_MEDIUM:
        scale = 0.6f;
        break;
      case WEIGHT_CLASS_HEAVY:
        scale = 0.55f;
        break;
      }
      switch (mVehicleId) {
      case System::BABY_BOOSTER:
        scale = 0.3f;
        break;
      case System::WARIO_BIKE:
        scale = 0.4f;
        break;
      case System::QUACKER:
        scale = 0.75f;
        break;
      case System::RALLY_ROMPER:
        scale = 0.5f;
        break;
      }
      break;
    case 5:
      switch (getVehicleWeightClass(mVehicleId)) {
      case WEIGHT_CLASS_LIGHT:
        scale = 0.85f;
        x = 0.0f;
        y = -40.0f;
        break;
      case WEIGHT_CLASS_MEDIUM:
        scale = 0.75f;
        x = 0.0f;
        y = -45.0f;
        break;
      case WEIGHT_CLASS_HEAVY:
        scale = 0.58f;
        x = 0.0f;
        y = -45.0f;
        break;
      }
      switch (mVehicleId) {
      case System::BABY_BOOSTER:
        scale = 0.4f;
        x = 0.0f;
        y = -48.0f;
        break;
      case System::WARIO_BIKE:
        scale = 0.5f;
        x = 0.0f;
        y = -48.0f;
        break;
      case System::QUACKER:
        scale = 1.0f;
        x = 0.0f;
        y = -55.0f;
        break;
      case System::RALLY_ROMPER:
        scale = 0.6f;
        x = 0.0f;
        y = -45.0f;
        break;
      }
      break;
    case 4:
      switch (getVehicleWeightClass(mVehicleId)) {
      case WEIGHT_CLASS_LIGHT:
        scale = 1.0f;
        x = -10.0f;
        y = -50.0f;
        break;
      case WEIGHT_CLASS_MEDIUM:
        scale = 0.78f;
        x = -10.0f;
        y = -40.0f;
        break;
      case WEIGHT_CLASS_HEAVY:
        scale = 0.63f;
        x = 0.0f;
        y = -40.0f;
        break;
      }
      switch (mVehicleId) {
      case System::BABY_BOOSTER:
        scale = 0.45f;
        x = 0.0f;
        y = -45.0f;
        break;
      case System::WARIO_BIKE:
        scale = 0.55f;
        x = 0.0f;
        y = -45.0f;
        break;
      }
      break;
    case 3:
      switch (getVehicleWeightClass(mVehicleId)) {
      case WEIGHT_CLASS_LIGHT:
        scale = 1.0f;
        x = -10.0f;
        y = -50.0f;
        break;
      case WEIGHT_CLASS_MEDIUM:
        scale = 0.78f;
        x = -10.0f;
        y = -50.0f;
        break;
      case WEIGHT_CLASS_HEAVY:
        scale = 0.63f;
        x = 0.0f;
        y = -60.0f;
        break;
      }
      switch (mVehicleId) {
      case System::BABY_BOOSTER:
        scale = 0.65f;
        x = 0.0f;
        y = -75.0f;
        break;
      case System::WARIO_BIKE:
        scale = 0.8f;
        x = 0.0f;
        y = -78.0f;
        break;
      }
      break;
    }

    s32 weightClass = getVehicleWeightClass(mVehicleId);
    const char* weightClassName = weightClass == WEIGHT_CLASS_LIGHT ? "S"
        : weightClass == WEIGHT_CLASS_MEDIUM                        ? "M"
        : weightClass == WEIGHT_CLASS_HEAVY                         ? "L"
                                                                    : "ERROR";
    char path[0x100];
    snprintf(path, sizeof(path), "parameter/IconParam_%d_%d_%s.bin",
             MenuModelMgr::sInstance->mKartModels->mPictureWidth, MenuModelMgr::sInstance->mKartModels->mPictureHeight,
             weightClassName);
    void* file = ResourceManager::getInstance()->getFile(ARCHIVE_MENU, path, nullptr);
    if (file != nullptr) {
      MenuModelMgr::sInstance->mKartModels->mPictureParams = static_cast<KartPictureParam*>(file);
    }
    KartPictureParam* param = &MenuModelMgr::sInstance->mKartModels->mPictureParams[mVehicleId / 3];
    if (file == nullptr) {
      param->mScale = scale;
      param->mRotation.x = rotationX;
      param->mRotation.y = rotationY;
      param->mRotation.z = rotationZ;
      param->mPosition.x = x;
      param->mPosition.y = y;
      param->mPosition.z = z;
    }
    EGG::Matrix34f mtx;
    mtx.makeRT(EGG::Vector3f(DEGREES_TO_RADIANS * param->mRotation.x, DEGREES_TO_RADIANS * param->mRotation.y,
                             DEGREES_TO_RADIANS * param->mRotation.z),
               param->mPosition);
    mPictureModel.setScale(param->mScale);
    mPictureModel.setMtx(mtx);
  }
}

void MenuKartModel::update() {
  bool isShown = false;
  for (u8 i = 0; i < MenuModelMgr::getInstance()->getKartModels()->mPlayerCount; i++) {
    if (MenuModelMgr::getInstance()->getKartModels()->getPlayerModel(i) == this) {
      isShown = true;
      break;
    }
  }
  if (mModel->isLoaded() && isShown) {
    s32 frame = 0;
    if (mDriver->mState == MenuDriverModel::STATE_ON_KART) {
      frame = MenuModelMgr::sInstance->mKartModels->mFrame;
    }
    s32 difference = 720.99988f + frame - mAngle;
    mAngle += (difference % 720) / 12.0f;
    if (719.5f < mAngle) {
      mAngle = 0.0f;
    }
    if (mDriver->mState >= MenuDriverModel::STATE_ON_KART) {
      EGG::Vector3f rotation = getRotation();
      EGG::Vector3f position(0.0f, -185.0f, -1000.0f);
      f32 scale = 5.0f;
      switch (getVehicleWeightClass(mVehicleId)) {
      case WEIGHT_CLASS_LIGHT:
        scale = 1.3f;
        break;
      case WEIGHT_CLASS_MEDIUM:
        scale = 1.2f;
        break;
      case WEIGHT_CLASS_HEAVY:
        scale = 1.1f;
        break;
      }
      if (mVehicleId == System::OFFROADER) {
        scale = 1.03f;
      }
      EGG::Matrix34f mtx;
      mtx.makeRT(rotation, position);
      setKartScale(scale);
      mModel->setMtx(mtx);

      EGG::Vector3f seatPosition = getSeatPosition(scale);
      PSMTXMultVec(mtx.mtx, seatPosition, seatPosition);
      mtx.makeRT(rotation, seatPosition);
      setDriverScale(scale);
      mDriver->setMtx(mtx);
    }
  } else if (mModel->isLoaded()) {
    mAngle = MenuModelMgr::sInstance->mKartModels->mFrame;
  }
}

MenuKartModelMgr::MenuKartModelMgr(u8 playerCount)
    : mPlayerCount(playerCount), mLoadCallback(nullptr) {
  mPictureWidth = 16;
  mPictureHeight = 16;
  if (getSection()->mPages[UI::PAGE_KART_SELECT] != nullptr) {
    mPictureWidth = KartSelect::getPageById()->mButtonSize.x;
    mPictureHeight = KartSelect::getPageById()->mButtonSize.y;
  }
  f32 scale = getSection()->mPointerScale.y;
  mPictureWidth = mPictureWidth * scale;
  mPictureWidth -= mPictureWidth % 4;
  mPictureHeight -= mPictureWidth % 4; // not mPictureHeight % 4
  mModelCount = VEHICLE_COUNT;
  for (s32 i = 0; i < 4; i++) {
    mPlayers[i].mModels = nullptr;
    mPlayers[i].mIndex = -1;
    mPlayers[i].mHasLoadRequest = false;
    mPlayers[i].mIsLoaded = false;
    mPlayers[i].mIsVisible = true;
    mPlayers[i]._0b = false;
    mPlayers[i].mTeam = System::BATTLE_TEAM_NONE;
  }
  mPictureParams = new KartPictureParam[VEHICLE_COUNT];
}

void MenuKartModelMgr::load() {
  if (getSection()->getSectionId() >= UI::SECTION_MSG_UNLOCK_ORANGE1 &&
      getSection()->getSectionId() <= UI::SECTION_MSG_UNLOCK_YELLOW) {
    mPictureWidth = 16;
    mPictureHeight = 16;
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    int playerId = i;
    Player& player = mPlayers[playerId];
    if (player.mHasLoadRequest && !player.mIsLoaded &&
        ResourceManager::getInstance()->isMenuManagerLoaded(i)) {
      if (GetLocalPlayerCount() == 1 && i == 0) {
        MenuModelMgr::sInstance->mPictureHeap->freeAll();
      }
      EGG::Heap* heap = ResourceManager::getInstance()->getMenuManagerHeap(i);
      player.mIndex = -1;
      player.mModels = new (heap, 4) MenuKartModel[mModelCount];
      for (u8 j = 0; j < mModelCount; j++) {
        s32 characterId = MenuModelMgr::sInstance->mDriverModels->mPlayers[i].mCharacterId;
        player.mModels[j].load(i, characterId, getVehicleForCharacter(characterId, j), heap, mPictureWidth,
                                    mPictureHeight);
      }
      MenuModelMgr::sInstance->mDriverModels->linkVehicleAnimations(i);
      for (u8 j = 0; j < mModelCount; j++) {
        player.mModels[j].init();
      }
      ScnMgr::restoreHeap();
      player.mHasLoadRequest = false;
      player.mIsLoaded = true;
      mPlayers[i].mIsVisible = false;
      const u8 loadedPlayerId = i;
      setModelsVisible(loadedPlayerId, false);
      if (mLoadCallback != nullptr) {
        mLoadCallback(i);
      }
    }
  }
}

void MenuKartModelMgr::reset() {
  mFrame = 0;
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPlayers[i].mIsLoaded) {
      for (u8 j = 0; j < mModelCount; j++) {
        mPlayers[i].mModels[j].mAngle = 0.0f;
      }
    }
  }
}

void MenuKartModelMgr::update() {
  load();
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPlayers[i].mIsLoaded) {
      for (u8 j = 0; j < mModelCount; j++) {
        mPlayers[i].mModels[j].update();
        mPlayers[i].mModels[j].setVisible(false);
        mPlayers[i].mModels[j].mPictureModel.setVisible(!(mPlayers[i].mModels[j].mFlags & MenuKartModel::FLAG_LOCKED));
        mPlayers[i].mModels[j].mPictureModel.setTransparent(false);
      }
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mPlayers[i].mIsLoaded && mPlayers[i].mIndex >= 0) {
      mPlayers[i].mModels[mPlayers[i].mIndex].setVisible(true);
      MenuModelMgr::sInstance->mDriverModels->mPlayers[i].mModel->mVehicle =
          mPlayers[i].mModels[mPlayers[i].mIndex].mVehicleId;
    }
  }
  mFrame = (mFrame + 1) % 720;
}

void MenuKartModelMgr::showPlayer(s32 playerId) {
  for (u8 i = 0; i < mPlayerCount; i++) {
    Player& player = mPlayers[i];
    if (player.mIsLoaded && player.mIndex >= 0) {
      if (i == playerId && player.mIsVisible) {
        player.mModels[player.mIndex].setTransparent(true);
      } else {
        player.mModels[player.mIndex].setTransparent(false);
      }
    }
  }
}

void MenuKartModelMgr::setPlayerVehicle(u8 playerId, s32 vehicleId) {
  Player& player = mPlayers[playerId];
  if (player.mIsLoaded) {
    for (u8 i = 0; i < mModelCount; i++) {
      if (vehicleId == player.mModels[i].mVehicleId) {
        player.mIndex = i;
        break;
      }
    }
  }
}

void MenuKartModelMgr::requestLoad(u8 playerId) {
  mPlayers[playerId].mHasLoadRequest = true;
  mPlayers[playerId].mIsLoaded = false;
  if (mPlayers[playerId].mModels != nullptr) {
    for (u8 i = 0; i < mModelCount; i++) {
      mPlayers[playerId].mModels[i].setVisible(false);
      mPlayers[playerId].mModels[i].mModel->removeFromScene();
      mPlayers[playerId].mModels[i].mPictureModel.mModel->removeFromScene();
    }
  }
}

void MenuKartModelMgr::setPlayerVisible(u8 playerId, bool isVisible) {
  mPlayers[playerId].mIsVisible = isVisible;
  setModelsVisible(playerId, isVisible);
}

MenuKartModel* MenuKartModelMgr::getPlayerModel(u8 playerId) {
  return mPlayers[playerId].mIsLoaded ? &mPlayers[playerId].mModels[mPlayers[playerId].mIndex] : nullptr;
}

MenuKartModel* MenuKartModelMgr::getModel(u8 playerId, u32 modelIdx) {
  return mPlayers[playerId].mIsLoaded ? &mPlayers[playerId].mModels[modelIdx] : nullptr;
}
