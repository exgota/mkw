// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/Model/Menu/MenuDriverModel.hpp
#include "system/MenuModelMgr.hpp"

#include "model/AnmDirector.hpp"
#include "model/MiiHeadsModel.hpp"
#include "model/ScnMgr.hpp"
#include "model/ToadetteHair.hpp"
#include "system/GameScene.hpp"
#include "system/MenuModelBRRESHandle.hpp"
#include "system/Mii.hpp"
#include "system/MiiManager.hpp"
#include "system/WeightClass.hpp"
#include "ui/section/SectionMgr.hpp"
#include "util/Random.hpp"

using UI::SectionMgr;

struct KartDriverDispEntry {
  f32 y;
  f32 z;
};

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // the zero vector of the module
KartDriverDispEntry* get_kart_driver_disp_params(s32 vehicleId, s32 characterId);
BOOL isMii(s32 characterId);
/// Whether each local player has a heap for the bodies of the Mii
bool fn_1_8E2F8();
EGG::ExpHeap* fn_1_8E2E8(MenuModelMgr* mgr, u8 playerId);
// MiiHeadsModel: put the head on another body, and show another Mii
void fn_1_2CBF24(MiiHeadsModel* head, s32 type, ModelDirector* body, s32 id, System::Mii* mii);
void MiiHeadsModel_updateParams(MiiHeadsModel* head, s32 type, ModelDirector* body, s32 id, System::Mii* mii);
void MiiHeadsModel_setExpression(MiiHeadsModel* head, s32 expression);
}

/// How much higher than on the course a driver sits on each vehicle
static f32 SEAT_HEIGHTS[] = {
    20.0f, 20.0f, 20.0f, 47.0f, 65.0f, 50.0f, 45.0f, 33.0f, 60.0f, 31.0f, 24.0f, 66.0f,
    68.0f, 48.0f, 21.0f, 40.0f, 30.0f, 37.0f, 45.0f, 51.0f, 60.0f, 60.0f, 62.0f, 59.0f,
    35.0f, 38.0f, 54.0f, 51.0f, 45.0f, 60.0f, 60.0f, 48.0f, 60.0f, 48.0f, 60.0f, 51.0f,
};

static inline UI::Section* getSection() {
  return SectionMgr::sInstance->mCurSection;
}

static inline void setAnmFrame(ModelDirector* model, AnmType type, s32 frame) {
  AnmHolder* holder = model->getAnmDirector()->getActive(type);
  holder->setFrameAndUpdateRate(frame);
}

static inline s32 getFavoriteColor(s32 playerId) {
  return MenuModelMgr::sInstance->mDriverModels->mMiis[playerId]->mFavoriteColorId;
}

MenuDriverModel::MenuDriverModel() {
  mModel = new ModelDirector(2, 0);
}

void MenuDriverModel::init() {
  if (mModel->isLoaded()) {
    mModel->setScale(1.6f);
    mPosition = EGG::Vector3f(0.0f, -150.0f, -1000.0f);
    mModel->setPosition(mPosition);
    if (mStandingAnimations != nullptr) {
      mModel->setAnmDirector(mStandingAnimations, false);
    }
    mModel->getAnmCount();
    for (s32 i = 0; i < 3; i++) {
      if (mModel->getAnmDirector()->getAnm(i)->mType != ANM_TYPE_NONE) {
        mModel->getAnmDirector()->play(i, 0.0f, 1.0f);
      }
    }
  }
}

EGG::Vector3f MenuDriverModel::getSeatPosition() {
  if (mState < STATE_ON_KART) {
    return lbl_802A4100;
  }
  EGG::Vector3f position = lbl_802A4100;
  KartDriverDispEntry* params = get_kart_driver_disp_params(mVehicle, mId);
  if (params != nullptr) {
    position.y += params->y;
    position.z += params->z;
  }
  position.y += SEAT_HEIGHTS[mVehicle];
  return position;
}

void MenuDriverModel::switchState(s32 playerId, State state) {
  if (state != mState) {
    switch (state) {
    case STATE_IDLE:
    case STATE_SELECTED:
      if (mStandingAnimations != nullptr && mModel->getAnmDirector() != mStandingAnimations) {
        mModel->setAnmDirector(mStandingAnimations, true);
      } else if (mStandingAnimations == nullptr) {
        return;
      }
      if (playerId >= 0) {
        MenuModelMgr::sInstance->mKartModels->setPlayerVisible(playerId, false);
      }
      break;
    default:
      if (mVehicleAnimations != nullptr && mModel->getAnmDirector() != mVehicleAnimations) {
        mModel->setAnmDirector(mVehicleAnimations, true);
      } else if (mVehicleAnimations == nullptr) {
        return;
      }
      if (playerId >= 0) {
        MenuModelMgr::sInstance->mKartModels->setPlayerVisible(playerId, true);
      }
      break;
    }
  }

  switch (state) {
  case STATE_IDLE:
    if (state == mState || mStandingAnimations == nullptr) {
      return;
    }
    for (s32 i = 0; i < 3; i++) {
      if (mModel->getAnmDirector()->getAnm(i)->mType != ANM_TYPE_NONE) {
        if (mModel->getAnmDirector() != nullptr && mModel->getAnmDirector()->hasActive(ANM_TYPE_CHR) && i == 0 &&
            mState == STATE_SELECTED) {
          mModel->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.1f);
          mModel->getAnmDirector()->playBlend(i, true, 0.0f, 1.0f);
        } else {
          mModel->getAnmDirector()->play(i, 0.0f, 1.0f);
        }
      }
    }
    break;
  case STATE_SELECTED:
    if (mStandingAnimations == nullptr) {
      return;
    }
    for (s32 i = 3; i < 6; i++) {
      if (mModel->getAnmDirector()->getAnm(i)->mType != ANM_TYPE_NONE) {
        if (mModel->getAnmDirector() != nullptr && mModel->getAnmDirector()->hasActive(ANM_TYPE_CHR) && i == 3 &&
            mState == STATE_IDLE) {
          mModel->getAnmDirector()->playBlend(i, true, 0.0f, 1.0f);
        } else {
          mModel->getAnmDirector()->play(i, 0.0f, 1.0f);
        }
      }
    }
    break;
  case STATE_ON_KART:
  case STATE_ON_KART_CHOSEN: {
    if (mVehicleAnimations == nullptr) {
      return;
    }
    s32 animation = getVehicleAnimation(mVehicle);
    if (mModel->getAnmDirector()->getAnm(animation)->mType != ANM_TYPE_NONE &&
        (!mModel->getAnmDirector()->hasActive(ANM_TYPE_CHR) ||
         animation != mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx)) {
      mModel->getAnmDirector()->play(animation, 0.0f, 1.0f);
    }
    if (mModel->getAnmDirector()->getAnm(0)->mType != ANM_TYPE_NONE) {
      mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
    }
    break;
  }
  }
  mState = state;
}

void MenuDriverModel::update() {
  if (mModel->isLoaded()) {
    if (mState < STATE_ON_KART) {
      mModel->setScale(1.6f);
      EGG::Matrix34f mtx;
      mtx.makeRT(lbl_802A4100, mPosition);
      mModel->setMtx(mtx);
    } else if (mModel->getAnmDirector()->getAnm(0)->mType != ANM_TYPE_NONE) {
      Util::Random random;
      if (random.nextU32(100) == 0) {
        mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
      }
    }
    if (getSection()->getSectionId() == UI::SECTION_CONGRATULATIONS || getSection()->getSectionId() == UI::SECTION_CONGRATULATIONS_COMPLETE) {
      setAnmFrame(mModel, ANM_TYPE_TEX_PAT, getFavoriteColor(0));
    }
  }
}

void MenuDriverModel::linkVehicleAnimations(s32 playerId) {
  mStandingAnimations = mModel->getAnmDirector();
  mVehicleAnimations = mModel->replaceAnmDirector();
  mModel->setAnmDirector(mVehicleAnimations, false);
  MenuModelBRRESHandle handle;
  handle.linkDriverAnimations(playerId, mModel, mId);
  mModel->setAnmDirector(mStandingAnimations, false);
}

u16 MenuDriverModel::getVehicleAnimation(s32 vehicle) {
  if (vehicle < System::STANDARD_BIKE_S) {
    return 1;
  }
  if ((vehicle >= System::DOLPHIN_DASHER && vehicle <= System::PHANTOM) || vehicle == System::MACH_BIKE ||
      vehicle == System::NITROCYCLE || vehicle == System::WARIO_BIKE || vehicle == System::SHOOTING_STAR) {
    return 3;
  }
  return 2;
}

MenuDriverModelMgr::MenuDriverModelMgr(u8 playerCount)
    : mPlayerCount(playerCount), mModelCount(UI::MII_S_A_MALE + playerCount * MII_MODEL_COUNT) {
  mModels = new MenuDriverModel[mModelCount];
  mMiiHeads = new MiiHeadsModel*[mPlayerCount];
  mMiis = new System::Mii*[mPlayerCount];
  for (s32 i = 0; i < mPlayerCount; i++) {
    s32 miiIdx = i;
    if ((getSection()->getSectionId() >= UI::SECTION_SINGLE_P_CHAN_RACE_GHOST && getSection()->getSectionId() <= UI::SECTION_SINGLE_P_LIST_RACE_GHOST) ||
        (getSection()->getSectionId() >= UI::SECTION_GHOST_RACE_WITH_DATA && getSection()->getSectionId() <= UI::SECTION_GHOST_RACE_NEXT_RACE)) {
      miiIdx = 0;
    }
    if ((getSection()->getSectionId() >= UI::SECTION_SINGLE_P_VS_NEXT_RACE && getSection()->getSectionId() <= UI::SECTION_SINGLE_P_BT_NEXT_BATTLE) ||
        getSection()->getSectionId() == UI::SECTION_LOCAL_MULTIPLAYER) {
      mMiis[i] = SectionMgr::sInstance->mSectionParams->mPlayerMiis.getMii(miiIdx);
      if (mMiis[i] == nullptr) {
        mMiis[i] = SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(0);
      }
    } else {
      mMiis[i] = SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(miiIdx);
    }
  }

  EGG::Allocator* allocator =
      new (getGameScene()->getStructHeap(0), 4) EGG::Allocator(getGameScene()->getStructHeap(0), 0x20);
  for (u8 i = 0; i < UI::MII_S_A_MALE; i++) {
    s32 characterId = i;
    if (getSection()->getSectionId() == UI::SECTION_CONGRATULATIONS || getSection()->getSectionId() == UI::SECTION_CONGRATULATIONS_COMPLETE) {
      characterId = 0;
    }
    ScnMgr::setHeap(getGameScene()->getStructHeap(0), allocator);
    MenuModelBRRESHandle handle;
    if (handle.bindDriver(characterId) && handle.loadDriver(mModels[i].mModel, characterId) &&
        characterId == UI::TOADETTE) {
      mBangs = new ToadetteHair(handle.getResFile(), mModels[i].mModel, true);
    }
  }
  for (s32 i = 0; i < mPlayerCount; i++) {
    EGG::Heap* heap;
    if (fn_1_8E2F8()) {
      heap = fn_1_8E2E8(MenuModelMgr::sInstance, i);
    } else {
      heap = getGameScene()->getStructHeap(1);
    }
    loadMiiBodies(i, heap);
  }

  ScnMgr::setHeap(getGameScene()->getStructHeap(0), allocator);
  for (s32 i = 0; i < mPlayerCount; i++) {
    mMiiHeads[i] = new MiiHeadsModel(5, mModels[getMiiModelIdx(i, 0)].mModel,
                                     getMiiCharacter(mMiis[i]) - UI::MII_S_A_MALE, mMiis[i], 0);
  }
  ScnMgr::restoreHeap();

  mLongestAnimation = 0;
  for (u8 i = 0; i < mModelCount; i++) {
    if (mModels[i].mModel->getAnmCount() > 0) {
      mModels[i].mStandingAnimations = mModels[i].mModel->getAnmDirector();
      mModels[i].switchState(-1, MenuDriverModel::STATE_SELECTED);
      if (mModels[i].mModel->getAnmDirector()->hasActive(ANM_TYPE_CHR)) {
        s32 length = mModels[i].mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount();
        if (mLongestAnimation < length) {
          mLongestAnimation = length;
        }
      }
    }
    mModels[i].switchState(-1, MenuDriverModel::STATE_IDLE);
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    mPlayers[i].mCharacterId = UI::CHARACTER_NONE;
    mPlayers[i].mIsVisible = true;
    mPlayers[i].mModel = nullptr;
    setPlayerCharacter(i, 0);
  }
}

void MenuDriverModelMgr::init() {
  for (u8 i = 0; i < mModelCount; i++) {
    mModels[i].init();
  }
}

void MenuDriverModelMgr::update() {
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mMiiHeads[i] != nullptr) {
      mMiiHeads[i]->setVisible(false);
    }
  }
  if (mBangs != nullptr) {
    mBangs->setVisible(false);
  }
  if (mGhostBangs != nullptr) {
    mGhostBangs->setVisible(false);
  }
  for (u8 i = 0; i < mModelCount; i++) {
    if (mModels[i].mModel != nullptr) {
      mModels[i].update();
      mModels[i].setVisible(false);
    }
  }
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (getPlayerModel(i)->mModel != nullptr) {
      getPlayerModel(i)->setVisible(true);
    }
    if (isMii(mPlayers[i].mCharacterId) && mMiiHeads[i] != nullptr) {
      mMiiHeads[i]->setVisible(true);
    }
    if (mPlayers[i].mCharacterId == UI::TOADETTE &&
        getPlayerModel(i)->mModel == mModels[UI::TOADETTE].mModel) {
      if (mBangs != nullptr) {
        mBangs->setVisible(true);
      }
      if (getPlayerModel(i)->mState == MenuDriverModel::STATE_SELECTED &&
          getPlayerModel(i)->mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->isDone()) {
        mBangs->setLocked(true);
      } else {
        mBangs->setLocked(false);
      }
    } else if (mPlayers[i].mCharacterId == UI::TOADETTE && mGhostBangs != nullptr) {
      mGhostBangs->setVisible(true);
    }
  }
}

void MenuDriverModelMgr::showPlayer(s32 playerId) {
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (mMiiHeads[i] != nullptr) {
      mMiiHeads[i]->setTransparent(false);
    }
  }
  if (mBangs != nullptr) {
    mBangs->setTransparent(false);
  }
  if (mGhostBangs != nullptr) {
    mGhostBangs->setTransparent(false);
  }
  for (u8 i = 0; i < mModelCount; i++) {
    if (mModels[i].mModel != nullptr) {
      mModels[i].setTransparent(false);
    }
  }
  if (isMii(mPlayers[playerId].mCharacterId)) {
    if (getPlayerModel(playerId)->mModel != nullptr) {
      getPlayerModel(playerId)->setTransparent(isPlayerVisible(playerId));
      if (mMiiHeads[playerId] != nullptr) {
        mMiiHeads[playerId]->setTransparent(isPlayerVisible(playerId));
      }
    }
  } else {
    getPlayerModel(playerId)->setTransparent(isPlayerVisible(playerId));
    if (mPlayers[playerId].mCharacterId == UI::TOADETTE) {
      if (getPlayerModel(playerId)->mModel == mModels[UI::TOADETTE].mModel) {
        if (mBangs != nullptr) {
          mBangs->setTransparent(isPlayerVisible(playerId));
        }
      } else if (mGhostBangs != nullptr) {
        mGhostBangs->setTransparent(isPlayerVisible(playerId));
      }
    }
  }
}

void MenuDriverModelMgr::setPlayerVisible(s32 playerId, bool isVisible) {
  mPlayers[playerId].mIsVisible = isVisible;
  mModels[playerId].setVisible(isVisible);
}

void MenuDriverModelMgr::linkVehicleAnimations(s32 playerId) {
  mPlayers[playerId].mModel->linkVehicleAnimations(playerId);
}

void MenuDriverModelMgr::setPlayerCharacter(s32 playerId, s32 characterId) {
  if (((getSection()->getSectionId() >= UI::SECTION_GHOST_RACE_WITH_DATA &&
        getSection()->getSectionId() <= UI::SECTION_GHOST_RACE_NEXT_RACE) ||
       getSection()->getSectionId() == UI::SECTION_SINGLE_P_LIST_RACE_GHOST ||
       getSection()->getSectionId() == UI::SECTION_SINGLE_P_CHAN_RACE_GHOST) &&
      playerId == 1) {
    s32 modelIdx = getMiiModelIdx(playerId, 0);
    mPlayers[playerId].mCharacterId = characterId;
    if (characterId < UI::MII_S_A_MALE) {
      mPlayers[playerId].mModel = &mModels[modelIdx];
    } else if ((characterId >= UI::MII_S_B_MALE && characterId <= UI::MII_S_B_FEMALE) ||
        (characterId >= UI::MII_M_B_MALE && characterId <= UI::MII_M_B_FEMALE) ||
        (characterId >= UI::MII_L_B_MALE && characterId <= UI::MII_L_B_FEMALE)) {
      modelIdx++;
    }
    mPlayers[playerId].mModel = &mModels[modelIdx];
    return;
  }
  if (characterId < UI::MII_S_A_MALE) {
    mPlayers[playerId].mCharacterId = characterId;
    mPlayers[playerId].mModel = &mModels[characterId];
  } else {
    System::MiiManager::spInstance->mForceShown = isMiiForceShown();
    mPlayers[playerId].mCharacterId = getMiiCharacter(mMiis[playerId]);
    s32 modelIdx = getMiiModelIdx(playerId, 0);
    if ((characterId >= UI::MII_S_B_MALE && characterId <= UI::MII_S_B_FEMALE) ||
        (characterId >= UI::MII_M_B_MALE && characterId <= UI::MII_M_B_FEMALE) ||
        (characterId >= UI::MII_L_B_MALE && characterId <= UI::MII_L_B_FEMALE)) {
      modelIdx++;
      s32 miiCharacterId = mPlayers[playerId].mCharacterId;
      miiCharacterId += 2;
      mPlayers[playerId].mCharacterId = miiCharacterId;
    }
    mPlayers[playerId].mModel = &mModels[modelIdx];
    if (mMiiHeads[playerId] != nullptr) {
      mModels[modelIdx].mModel->setVisible(false);
      mMiiHeads[playerId]->setVisible(false);
      fn_1_2CBF24(mMiiHeads[playerId], 5, mModels[modelIdx].mModel,
                  mPlayers[playerId].mCharacterId - UI::MII_S_A_MALE, mMiiHeads[playerId]->mMii);
      MiiHeadsModel_updateParams(mMiiHeads[playerId], 5, mModels[modelIdx].mModel,
                  mPlayers[playerId].mCharacterId - UI::MII_S_A_MALE, mMiis[playerId]);
      MiiHeadsModel_setExpression(mMiiHeads[playerId], 0);
      mModels[modelIdx].mModel->setVisible(true);
      mMiiHeads[playerId]->setVisible(true);
    }
    System::MiiManager::spInstance->mForceShown = false;
  }
  mPlayers[playerId].mModel->mId = mPlayers[playerId].mCharacterId;
}

void MenuDriverModelMgr::unloadMiiBodies(u8 playerId) {
  if (getSection()->getSectionId() == UI::SECTION_LOCAL_MULTIPLAYER) {
    if (getModel(getMiiModelIdx(playerId, 0))->mModel != nullptr) {
      getModel(getMiiModelIdx(playerId, 0))->mModel->removeFromScene();
      getModel(getMiiModelIdx(playerId, 0))->mModel = nullptr;
    }
    if (getModel(getMiiModelIdx(playerId, 1))->mModel != nullptr) {
      getModel(getMiiModelIdx(playerId, 1))->mModel->removeFromScene();
      getModel(getMiiModelIdx(playerId, 1))->mModel = nullptr;
    }
  }
}

void MenuDriverModelMgr::loadMiiBodies(u8 playerId, EGG::Heap* heap) {
  EGG::Allocator* allocator = new (heap, 4) EGG::Allocator(heap, 0x20);
  ScnMgr::setHeap(heap, allocator);
  s32 modelIdx = getMiiModelIdx(playerId, 0);
  for (s32 i = 0; i <= 1; i++) {
    s32 outfitModelIdx = getMiiModelIdx(playerId, i);
    s32 characterId = i * 2 + getMiiCharacter(mMiis[playerId]);
    MenuModelBRRESHandle handle;
    if (handle.bindDriver(characterId)) {
      mModels[outfitModelIdx].mModel = new (heap, 4) ModelDirector(2, 0);
      if (handle.loadDriver(mModels[outfitModelIdx].mModel, characterId)) {
        mModels[outfitModelIdx].mStandingAnimations = mModels[outfitModelIdx].mModel->getAnmDirector();
        mModels[outfitModelIdx].mModel->setScale(1.6f);
      }
    }
  }
  if (mMiiHeads[playerId] != nullptr) {
    if (isMii(mPlayers[playerId].mCharacterId)) {
      fn_1_2CBF24(mMiiHeads[playerId], 5, mModels[modelIdx].mModel,
                  mPlayers[playerId].mCharacterId - UI::MII_S_A_MALE, mMiiHeads[playerId]->mMii);
    } else {
      fn_1_2CBF24(mMiiHeads[playerId], 5, mModels[modelIdx].mModel,
                  getMiiCharacter(mMiis[playerId]) + 2 - UI::MII_S_A_MALE, mMiiHeads[playerId]->mMii);
    }
  }
  ScnMgr::restoreHeap();
}

void MenuDriverModelMgr::changeMiiHead(u8 playerId, System::Mii* mii) {
  ModelDirector* body = mPlayers[playerId].mModel->mModel;
  fn_1_2CBF24(mMiiHeads[playerId], 5, body, mPlayers[playerId].mCharacterId - UI::MII_S_A_MALE,
              mMiiHeads[playerId]->mMii);
  MiiHeadsModel_updateParams(mMiiHeads[playerId], 5, body, mPlayers[playerId].mCharacterId - UI::MII_S_A_MALE, mii);
  body->setVisible(false);
  mMiiHeads[playerId]->setVisible(false);
  body->setVisible(true);
  mMiiHeads[playerId]->setVisible(true);
}

void MenuDriverModelMgr::setMii(u8 playerId, System::Mii* mii) {
  System::MiiManager::spInstance->mForceShown = isMiiForceShown();
  mMiis[playerId] = mii;
  unloadMiiBodies(playerId);
  EGG::ExpHeap* heap = fn_1_8E2E8(MenuModelMgr::sInstance, playerId);
  heap->freeAll();
  loadMiiBodies(playerId, heap);
  changeMiiHead(playerId, mii);
  System::MiiManager::spInstance->mForceShown = false;
}

void MenuDriverModelMgr::setGhostDriver(s32 characterId, System::Mii* mii) {
  s32 modelIdx = UI::MII_S_A_MALE + MII_MODEL_COUNT;
  mPlayers[1].mCharacterId = characterId;
  mMiis[1] = mii;
  mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT].mModel->removeFromScene();
  mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT].mModel = nullptr;
  mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT + 1].mModel->removeFromScene();
  mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT + 1].mModel = nullptr;
  if (mGhostBangs != nullptr) {
    mGhostBangs->removeFromScene();
    mGhostBangs = nullptr;
  }
  EGG::ExpHeap* heap = fn_1_8E2E8(MenuModelMgr::sInstance, 1);
  heap->freeAll();
  if (characterId < UI::MII_S_A_MALE) {
    ScnMgr::setHeap(heap, new (heap, 4) EGG::Allocator(heap, 0x20));
    mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT].mModel = new (heap, 4) ModelDirector(2, 0);
    MenuModelBRRESHandle handle;
    if (handle.bindDriver(characterId) &&
        handle.loadDriver(mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT].mModel, characterId) &&
        characterId == UI::TOADETTE) {
      mGhostBangs = new (heap, 4)
          ToadetteHair(handle.getResFile(), mModels[UI::MII_S_A_MALE + MII_MODEL_COUNT].mModel, false);
    }
    ScnMgr::restoreHeap();
  } else {
    if ((characterId >= UI::MII_S_B_MALE && characterId <= UI::MII_S_B_FEMALE) ||
        (characterId >= UI::MII_M_B_MALE && characterId <= UI::MII_M_B_FEMALE) ||
        (characterId >= UI::MII_L_B_MALE && characterId <= UI::MII_L_B_FEMALE)) {
      modelIdx = UI::MII_S_A_MALE + MII_MODEL_COUNT + 1;
    }
    loadMiiBodies(1, heap);
    changeMiiHead(1, mii);
    fn_1_2CBF24(mMiiHeads[1], 5, mModels[modelIdx].mModel, mPlayers[1].mCharacterId - UI::MII_S_A_MALE,
                mMiiHeads[1]->mMii);
  }
  mPlayers[1].mCharacterId = characterId;
  mPlayers[1].mModel = &mModels[modelIdx];
  mPlayers[1].mModel->mId = characterId;
  if (mModels[modelIdx].mModel->getAnmCount() > 0) {
    mModels[modelIdx].mStandingAnimations = mModels[modelIdx].mModel->getAnmDirector();
    mModels[modelIdx].switchState(1, MenuDriverModel::STATE_SELECTED);
    if (mModels[modelIdx].mModel->getAnmDirector()->hasActive(ANM_TYPE_CHR)) {
      s32 length = mModels[modelIdx].mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrameCount();
      if (mLongestAnimation < length) {
        mLongestAnimation = length;
      }
    }
  }
}

s32 MenuDriverModelMgr::getMiiCharacter(const System::Mii* mii) {
  switch (mii->mWeight) {
  case System::Mii::WEIGHT_LIGHT:
    switch (static_cast<s32>(mii->mInfo.sex)) {
    case RFLSex_Male:
      return UI::MII_S_A_MALE;
    case RFLSex_Female:
      return UI::MII_S_A_FEMALE;
    }
    break;
  case System::Mii::WEIGHT_MIDDLE:
    switch (static_cast<s32>(mii->mInfo.sex)) {
    case RFLSex_Male:
      return UI::MII_M_A_MALE;
    case RFLSex_Female:
      return UI::MII_M_A_FEMALE;
    }
    break;
  case System::Mii::WEIGHT_HEAVY:
    switch (static_cast<s32>(mii->mInfo.sex)) {
    case RFLSex_Male:
      return UI::MII_L_A_MALE;
    case RFLSex_Female:
      return UI::MII_L_A_FEMALE;
    }
    break;
  }
  return UI::CHARACTER_NONE;
}

bool MenuDriverModelMgr::isMiiForceShown() {
  if ((getSection()->getSectionId() >= UI::SECTION_GHOST_RACE_WITH_DATA && getSection()->getSectionId() <= UI::SECTION_GHOST_RACE_NEXT_RACE) ||
      getSection()->getSectionId() == UI::SECTION_SINGLE_P_LIST_RACE_GHOST || getSection()->getSectionId() == UI::SECTION_SINGLE_P_CHAN_RACE_GHOST) {
    return false;
  }
  return true;
}
