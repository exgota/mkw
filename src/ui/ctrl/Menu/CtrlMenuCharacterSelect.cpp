#define NW4R_UT_COLOR_NO_DESTRUCTOR

#include <ui/ctrl/Menu/CtrlMenuCharacterSelect.hpp>

#include <stdio.h>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/MiiSelect.hpp>

//! The model of a player's driver.
struct MenuDriverModel {
  u8 _0[0x8];
  s32 mState; // 0x8
};

//! The players' drivers. The layout is adapted from Pulsar.
//! MIT License, Copyright (c) 2023 MelgMKW
struct MenuDriverModelMgr {
  struct Player {
    s32 mCharacterId;
    bool mIsVisible;
    MenuDriverModel* mModel;
  };

  s32 getModelState(u8 player) const {
    return mPlayers[player].mModel != nullptr ? mPlayers[player].mModel->mState
                                              : 0;
  }

  u8 _0[0x10];
  Player mPlayers[4]; // 0x10
};

struct MenuModelMgr {
  u8 _0[0x14];
  MenuDriverModelMgr* mDriverModels; // 0x14
};

//! The menu's models.
extern "C" MenuModelMgr* sInstance__12MenuModelMgr;
//! Plays the drivers' voices.
extern "C" void* sInstance__Q25Sound18DriverSoundManager;
extern "C" void playSelectSound__Q25Sound18DriverSoundManagerFUll(void* self, s32 hudSlotId, s32 characterId);

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns whether a section is played online.
extern "C" BOOL IsOnlineSection(UI::SectionId sectionId);
//! Returns whether the current license has unlocked a character.
extern "C" bool isCharacterAvailable(s32 characterId);
extern "C" bool isMiiOutfitA(s32 characterId);
extern "C" bool isMiiOutfitB(s32 characterId);
extern "C" const char* getCharacterPane(s32 characterId);

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCharacterSelect, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(ButtonDriver, PushButton);

//! The characters of each weight class, in the order of the buttons.
static const s32 CHARACTERS[3][8] = {
    {0x06, 0x0c, 0x08, 0x0d, 0x01, 0x0e, 0x04, 0x05},
    {0x00, 0x07, 0x0a, 0x11, 0x10, 0x12, 0x0f, 0x14},
    {0x0b, 0x02, 0x13, 0x17, 0x09, 0x16, 0x03, 0x15},
};

static const s32 WEIGHT_CLASS_COUNT = 3;
static const s32 CLASS_CHARACTER_COUNT = 8;
//! Stands for the Miis where a weight class is asked for.
static const s32 CATEGORY_MII = 3;

static inline s32 max(s32 a, s32 b, s32 c) {
  return a > b ? (a > c ? a : c) : (b > c ? b : c);
}

static inline void setTevColor(nw4r::lyt::Pane* pane, u32 idx, s16 r, s16 g,
                               s16 b, s16 a) {
  GXColorS10& color = pane->GetMaterial()->mTevCols[idx];
  color.r = r;
  color.g = g;
  color.b = b;
  color.a = a;
}

const char* CtrlMenuCharacterSelect::getTypeName() const {
  return "CtrlMenuCharacterSelect";
}

void CtrlMenuCharacterSelect::load(s32 playerCount) {
  mTimer = nullptr;
  getUnlockedStatus();
  mCategoryCount = (max(getUnlockedCharacterCountByWeight(1),
                        getUnlockedCharacterCountByWeight(0),
                        getUnlockedCharacterCountByWeight(2)) +
                    1) /
      2;
  if (getUnlockedCharacterCountByWeight(CATEGORY_MII) != 0) {
    s32 count = mCategoryCount;
    if (count < 3) {
      count = 3;
    } else if (count > 4) {
      count = 4;
    }
    mCategoryCount = count;
  }
  ControlLoader loader(this);
  loader.load("control", "CharacterSelectNULL",
              playerCount <= 2 ? "CharacterSelectNULL"
                               : "CharacterSelectNULLCenter",
              nullptr);
  mUnlockedCharactersCount =
      mCategoryCount * 6 + getUnlockedCharacterCountByWeight(CATEGORY_MII);
  mDriverButtonsArray = new ButtonDriver[mUnlockedCharactersCount];
  initControlGroup(mUnlockedCharactersCount);
  mPlayerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < mUnlockedCharactersCount; i++) {
    addControl(i, &mDriverButtonsArray[i]);
    loadButton(i, i >= mCategoryCount * 6);
    for (s32 j = 0; j < mPlayerCount; j++) {
      mDriverButtonsArray[j].resetButtonColours(j);
    }
  }
}

void CtrlMenuCharacterSelect::getUnlockedStatus() {
  for (s32 i = 0; i < WEIGHT_CLASS_COUNT; i++) {
    for (s32 j = 0; j < CLASS_CHARACTER_COUNT; j++) {
      mIsUnlocked[i][j] = isCharacterAvailable(CHARACTERS[i][j]);
    }
  }
  mIsMiiUnlocked[0] = isCharacterAvailable(0x18);
  mIsMiiUnlocked[1] = isCharacterAvailable(0x1a);
}

void CtrlMenuCharacterSelect::loadButton(s32 idx, bool isMii) {
  s32 playerCount = GetLocalPlayerCount();
  char variant[0x20];
  char name[0x10];
  snprintf(name, sizeof(name), "Button%d", idx % (mCategoryCount * 2));
  if (playerCount == 1 || !isMii) {
    snprintf(variant, sizeof(variant), "CharacterSelect%d_%d", mCategoryCount,
             idx / (mCategoryCount * 2));
  } else {
    snprintf(variant, sizeof(variant), "CharacterSelect%d_%d_Mii",
             mCategoryCount, idx / (mCategoryCount * 2));
  }
  mDriverButtonsArray[idx].load("button", variant, name, 0x1f, !isMii, false);
  s32 characterId =
      getCorrectButtonDriverId(idx / (mCategoryCount * 2), idx);
  mDriverButtonsArray[idx].mButtonId = characterId;
  mDriverButtonsArray[idx].mIsMii = isMii;
  const char* pane = getCharacterPane(characterId);
  if (playerCount == 1 || !mDriverButtonsArray[idx].mIsMii) {
    mDriverButtonsArray[idx].setPaneVisibility("ok_null", false);
  } else {
    mDriverButtonsArray[idx].setPaneVisibility("ok_null_1p", false);
    mDriverButtonsArray[idx].setPaneVisibility("ok_null_2p", false);
    mDriverButtonsArray[idx].setPaneVisibility("ok_null_3p", false);
    mDriverButtonsArray[idx].setPaneVisibility("ok_null_4p", false);
  }
  if (pane != nullptr) {
    mDriverButtonsArray[idx].setPicturePane("chara", pane);
    mDriverButtonsArray[idx].setPicturePane("chara_shadow", pane);
    mDriverButtonsArray[idx].setPicturePane("chara_light_01", pane);
    mDriverButtonsArray[idx].setPicturePane("chara_light_02", pane);
    mDriverButtonsArray[idx].setPicturePane("chara_c_down", pane);
    if (isMii) {
      mDriverButtonsArray[idx].setOnClickHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnMiiButtonPress),
          false);
      mDriverButtonsArray[idx].setOnSelectHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnMiiButtonSelect));
      mDriverButtonsArray[idx].setOnDeselectHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnMiiButtonDeselect));
    } else {
      mDriverButtonsArray[idx].setOnClickHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnButtonClick),
          false);
      mDriverButtonsArray[idx].setOnSelectHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnButtonSelect));
      mDriverButtonsArray[idx].setOnDeselectHandler(
          reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(
              mOnButtonDeselect));
    }
  } else {
    mDriverButtonsArray[idx].setPicturePane("chara", "cha_26_hatena");
    mDriverButtonsArray[idx].setPicturePane("chara_shadow", "cha_26_hatena");
    mDriverButtonsArray[idx].setPicturePane("chara_light_01", "cha_26_hatena");
    mDriverButtonsArray[idx].setPicturePane("chara_light_02", "cha_26_hatena");
    mDriverButtonsArray[idx].setPicturePane("chara_c_down", "cha_26_hatena");
    mDriverButtonsArray[idx].setPlayerBitfield(0);
  }
  if (idx == 0) {
    s32 count = GetLocalPlayerCount();
    for (s32 i = 0; i < count; i++) {
      mDriverButtonsArray[idx].selectInitial(i);
      onButtonSelect(mDriverButtonsArray[idx], i);
    }
  }
}

static inline bool isSame(s32 a, s32 b) { return a == b; }

void CtrlMenuCharacterSelect::initSelf() {
  s32 playerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < 12; i++) {
    if (getRaceConfig()->mMenuScenario.getPlayerType(i) !=
        System::RaceConfig::Player::TYPE_REAL_LOCAL) {
      getRaceConfig()->mMenuScenario.playerAt(i).mCharacterId =
          static_cast<System::CharacterId>(-1);
    }
  }
  for (s32 i = 0; i < mUnlockedCharactersCount; i++) {
    for (s32 j = 0; j < playerCount; j++) {
      mDriverButtonsArray[i].resetButtonColours(j);
    }
    mDriverButtonsArray[i].mOffset = 80.0f;
    if (playerCount == 1 || !mDriverButtonsArray[i].mIsMii) {
      mDriverButtonsArray[i].setPaneVisibility("ok_null", false);
    } else {
      mDriverButtonsArray[i].setPaneVisibility("ok_null_1p", false);
      mDriverButtonsArray[i].setPaneVisibility("ok_null_2p", false);
      mDriverButtonsArray[i].setPaneVisibility("ok_null_3p", false);
      mDriverButtonsArray[i].setPaneVisibility("ok_null_4p", false);
    }
  }
  for (s32 i = 0; i < mUnlockedCharactersCount; i++) {
    for (s32 j = 0; j < playerCount; j++) {
      if (isSame(getSectionParams()->mCharacters[j],
                 mDriverButtonsArray[i].mButtonId) ||
          (isMiiOutfitA(getSectionParams()->mCharacters[j]) &&
           isMiiOutfitA(mDriverButtonsArray[i].mButtonId)) ||
          (isMiiOutfitB(getSectionParams()->mCharacters[j]) &&
           isMiiOutfitB(mDriverButtonsArray[i].mButtonId))) {
        mDriverButtonsArray[i].selectInitial(j);
        onButtonSelect(mDriverButtonsArray[i], j);
        mDriverButtonsArray[i].setButtonColours(j, 0xb4);
      }
    }
  }
}

static inline bool isOver(const CountDown* timer) {
  return timer->mCountdown <= 0.0f;
}

void CtrlMenuCharacterSelect::onUpdate() {
  s32 playerCount = GetLocalPlayerCount();
  for (u8 i = 0; i < mPlayerCount; i++) {
    if (sInstance__12MenuModelMgr == nullptr ||
        sInstance__12MenuModelMgr->mDriverModels == nullptr) {
      break;
    }
    if (sInstance__12MenuModelMgr->mDriverModels->getModelState(i) != 1) {
      ButtonDriver* button = getButtonDriver(mSelectedCharacters[i]);
      if (playerCount == 1 || !button->mIsMii) {
        button->setPaneVisibility("ok_null", false);
      } else {
        char pane[0x10];
        snprintf(pane, sizeof(pane), "ok_null_%dp", i + 1);
        button->setPaneVisibility(pane, false);
      }
    } else if (getButtonDriver(mSelectedCharacters[i])
                   ->mAnimator.getAnimationGroupById(3)
                   .mCurAnimation == 1) {
      ButtonDriver* button = getButtonDriver(mSelectedCharacters[i]);
      if (playerCount != 1 && !button->mIsMii) {
        button->setPaneVisibility("ok_null", true);
      } else if (playerCount != 1) {
        char pane[0x10];
        snprintf(pane, sizeof(pane), "ok_null_%dp", i + 1);
        button->setPaneVisibility(pane, true);
      }
    }
  }
  if (getSection()->getTopLayerPage()->getState() == STATE_ACTIVE &&
      mTimer != nullptr) {
    if (mTimer->mIsActive && !isOver(mTimer)) {
      for (s32 i = 0; i < mPlayerCount; i++) {
        getButtonDriver(mSelectedCharacters[i])->select(i);
      }
    }
    if (isOver(mTimer)) {
      for (s32 i = 0; i < mPlayerCount; i++) {
        PushButton* button = getButtonDriver(mSelectedCharacters[i]);
        onButtonSelect(*button, i);
        button->selectFocus();
        onButtonClick(*button, i);
      }
    }
  }
}

ButtonDriver* CtrlMenuCharacterSelect::getButtonDriver(s32 characterId) {
  for (s32 i = 0; i < mUnlockedCharactersCount; i++) {
    if (characterId == mDriverButtonsArray[i].mButtonId) {
      return &mDriverButtonsArray[i];
    }
  }
  return nullptr;
}

void CtrlMenuCharacterSelect::onButtonClick(PushButton& button,
                                            s32 hudSlotId) {
  s32 characterId = button.mButtonId;
  dynamicCast<ButtonDriver>(&button)->setButtonColours(hudSlotId, 0xff);
  button.setMessage(hudSlotId + 0x9fb);
  Pages::CharacterSelect::getPageById()
      ->onButtonDriverClick(&button, characterId, hudSlotId);
  playSelectSound__Q25Sound18DriverSoundManagerFUll(sInstance__Q25Sound18DriverSoundManager, hudSlotId, characterId);
}

void CtrlMenuCharacterSelect::onButtonSelect(PushButton& button,
                                             s32 hudSlotId) {
  s32 characterId = button.mButtonId;
  mSelectedCharacters[hudSlotId] = characterId;
  dynamicCast<ButtonDriver>(&button)->setButtonColours(hudSlotId, 0xb4);
  Pages::CharacterSelect::getPageById()
      ->onButtonDriverSelect(&button, characterId, hudSlotId);
}

void CtrlMenuCharacterSelect::onButtonDeselect(PushButton& button,
                                               s32 hudSlotId) {
  dynamicCast<ButtonDriver>(&button)->resetButtonColours(hudSlotId);
}

void CtrlMenuCharacterSelect::onMiiButtonClick(PushButton& button,
                                               s32 hudSlotId) {
  if (mParentGroup->getPage()->getState() != STATE_ACTIVE) {
    return;
  }
  s32 characterId = button.mButtonId;
  ButtonDriver* buttonDriver = dynamicCast<ButtonDriver>(&button);
  mLastSelectedMii = buttonDriver;
  if (mPlayerCount >= 2 && !IsOnlineSection(getSectionId())) {
    Pages::MiiSelect* miiSelect = Pages::MiiSelect::getPageById();
    miiSelect->mActiveHudSlotId = hudSlotId;
    Pages::CharacterSelect* page = Pages::CharacterSelect::getPageById();
    page->mMiiSelect = miiSelect;
    page->addPageLayer(PAGE_MII_SELECT, 0);
  } else {
    buttonDriver->setButtonColours(hudSlotId, 0xff);
    button.setMessage(hudSlotId + 0x9fb);
    Pages::CharacterSelect::getPageById()
        ->onButtonDriverClick(&button, characterId, hudSlotId);
  }
}

void CtrlMenuCharacterSelect::onMiiButtonSelect(PushButton& button,
                                                s32 hudSlotId) {
  s32 characterId = button.mButtonId;
  mSelectedCharacters[hudSlotId] = characterId;
  dynamicCast<ButtonDriver>(&button)->setButtonColours(hudSlotId, 0xb4);
  Pages::CharacterSelect::getPageById()
      ->onButtonDriverSelect(&button, characterId, hudSlotId);
}

void CtrlMenuCharacterSelect::onMiiButtonDeselect(PushButton& button,
                                                  s32 hudSlotId) {
  dynamicCast<ButtonDriver>(&button)->resetButtonColours(hudSlotId);
}

void CtrlMenuCharacterSelect::onMultiplayerMiiSelected(s32 hudSlotId,
                                                       Mii* mii) {
  mLastSelectedMii->setButtonColours(hudSlotId, 0xff);
  char pane[0x20];
  snprintf(pane, sizeof(pane), "ok_text_%dp", hudSlotId + 1);
  mLastSelectedMii->setTextBoxMessage(pane, hudSlotId + 0x9fb);
  Pages::CharacterSelect::getPageById()
      ->onButtonDriverClick(mLastSelectedMii, mSelectedCharacters[hudSlotId],
                            hudSlotId);
}

s32 CtrlMenuCharacterSelect::getUnlockedCharacterCountByWeight(s32 weight) {
  s32 count = 0;
  if (weight != CATEGORY_MII) {
    for (s32 i = 0; i < CLASS_CHARACTER_COUNT; i++) {
      if (mIsUnlocked[weight][i]) {
        count++;
      }
    }
  } else {
    for (s32 i = 0; i < 2; i++) {
      if (mIsMiiUnlocked[i]) {
        count++;
      }
    }
  }
  return count;
}

s32 CtrlMenuCharacterSelect::getCorrectButtonDriverId(s32 category, s32 idx) {
  if (category != CATEGORY_MII) {
    s32 column = idx % (mCategoryCount * 2);
    if (mCategoryCount * 2 > column && mIsUnlocked[category][column]) {
      return CHARACTERS[category][column];
    }
    s32 lockedCount = 0;
    for (s32 i = 0; i <= idx % (mCategoryCount * 2); i++) {
      if (!mIsUnlocked[category][i]) {
        lockedCount++;
      }
    }
    for (s32 i = mCategoryCount * 2; i < CLASS_CHARACTER_COUNT; i++) {
      if (mIsUnlocked[category][i]) {
        lockedCount--;
      }
      if (lockedCount == 0) {
        return CHARACTERS[category][i];
      }
    }
    return -1;
  }
  if (!isCharacterAvailable(0x1e)) {
    idx++;
  }
  return idx % mCategoryCount * 2 + 0x1e;
}

const char* ButtonDriver::getTypeName() const {
  return "CtrlMenuCharacterSelect::ButtonDriver";
}

void ButtonDriver::initSelf() {
  if (GetLocalPlayerCount() <= 2) {
    mOffset = 0.0f;
  }
  mBlackBase = mLayout.getPaneByName("black_base");
  for (s32 i = 0; i < GetLocalPlayerCount(); i++) {
    if (!isSelected()) {
      resetButtonColours(i);
    }
  }
}

void ButtonDriver::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  UIControl::setPositionAnim(positionAndScale, curFrame);
  positionAndScale.trans.x -= mOffset;
  solve_screenSpace();
}

void ButtonDriver::resetButtonColours(s32 hudSlotId) {
  if (mBlackBase == nullptr) {
    return;
  }
  setTevColor(mBlackBase, 0, 255, 255, 255, 255);
  setTevColor(mBlackBase, 1, 255, 255, 255, 255);
  GXColor color;
  color.r = 20;
  color.g = 20;
  color.b = 20;
  color.a = 255;
  s32 playerCount = GetLocalPlayerCount();
  if (mIsMii && playerCount != 1) {
    if (playerCount == 2) {
      mBlackBase->SetVtxColor(hudSlotId * 2, color);
      mBlackBase->SetVtxColor(hudSlotId * 2 + 1, color);
    } else if (playerCount == 3) {
      mBlackBase->SetVtxColor(hudSlotId, color);
      mBlackBase->SetVtxColor(3, color);
    } else {
      mBlackBase->SetVtxColor(hudSlotId, color);
    }
  } else {
    mBlackBase->SetVtxColor(0, color);
    mBlackBase->SetVtxColor(1, color);
    mBlackBase->SetVtxColor(2, color);
    mBlackBase->SetVtxColor(3, color);
  }
  mBlackBase->SetAlpha(0x80);
}

void ButtonDriver::setButtonColours(s32 hudSlotId, u8 alpha) {
  if (mBlackBase == nullptr) {
    return;
  }
  setTevColor(mBlackBase, 0, 200, 200, 200, 240);
  setTevColor(mBlackBase, 1, 200, 200, 200, 240);
  GXColorS10 first;
  GXColorS10 second;
  getHudSlotColor(hudSlotId, first, second);
  GXColor color;
  color.r = 0.5f * (first.r + second.r);
  color.g = 0.5f * (first.g + second.g);
  color.b = 0.5f * (first.b + second.b);
  color.a = 180;
  s32 playerCount = GetLocalPlayerCount();
  if (mIsMii && playerCount != 1) {
    if (playerCount == 2) {
      color.a = 0x80;
      mBlackBase->SetVtxColor(hudSlotId * 2, color);
      mBlackBase->SetVtxColor(hudSlotId * 2 + 1, color);
    } else {
      mBlackBase->SetVtxColor(hudSlotId, color);
    }
  } else {
    color.a = 0x60;
    mBlackBase->SetVtxColor(0, color);
    mBlackBase->SetVtxColor(1, color);
    mBlackBase->SetVtxColor(2, color);
    mBlackBase->SetVtxColor(3, color);
  }
}

} // namespace UI
