// The page on which a player chooses a Mii.
//
// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MiiSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/Menu/MiiSelect.hpp>

#include <stdio.h>
#include <system/GameScene.hpp>
#include <system/MenuModelMgr.hpp>
#include <system/MiiManager.hpp>
#include <ui/page/Other/LicenseSettings.hpp>
#include <ui/section/SectionMgr.hpp>

using System::MiiManager;

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

enum {
  MIIS_PER_PAGE = 10,
  DEFAULT_MII_COUNT = 6,
  HUD_SLOT_COUNT = 5,

  BUTTON_BACK = -100,

  MESSAGE_ID_MII_NAME = 0x251d,
};

enum MiiTab {
  TAB_WII,
  TAB_GUEST,
  TAB_CONTROLLER,
};

enum {
  CONTROL_MII_NAME,
  CONTROL_ARROWS,
  CONTROL_TABS,
  CONTROL_BLACK_BACK,
  CONTROL_OBI_TOP,
  CONTROL_OBI_BOTTOM,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(MiiSelect, Menu);

} // namespace Pages

NW4R_UT_RTTI_DEF_DERIVED(MiiName, LayoutUIControl);

namespace Pages {

static inline s32 getMiiCount(s32 tab) {
  switch (tab) {
  case TAB_WII:
    return MiiManager::spInstance->mOfficialCount;
  case TAB_GUEST:
    return DEFAULT_MII_COUNT;
  case TAB_CONTROLLER:
    return MiiManager::spInstance->_2e8[0];
  default:
    return 0;
  }
}

static inline SectionId getSectionId() { return SectionMgr::sInstance->mCurSection->getSectionId(); }

MiiSelect* MiiSelect::getPageById(PageId id) {
  Menu* page = castPage<Menu>(SectionMgr::sInstance->mCurSection->mPages[id]);
  return castPage<MiiSelect>(page);
}

} // namespace Pages

const char* MiiName::getTypeName() const { return "MiiName"; }

namespace Pages {

void MiiSelect::onInit() {
  mActiveHudSlotId = 0;
  mActivePlayerBitfield = 1;
  mPlayerBitfield = 1;
  if (getSectionId() == SECTION_LOCAL_MULTIPLAYER) {
    mHasBackButton = false;
    mExternControlCount++;
    mInternControlCount += 3;
  }
  mPlayerMiis = new MiiGroup();
  if (getSectionId() == SECTION_LOCAL_MULTIPLAYER) {
    mPlayerMiis->init(MIIS_PER_PAGE, 1, getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]);
  } else {
    mPlayerMiis->init(MIIS_PER_PAGE, 1, getGameScene()->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM2]);
  }
  mOnRightArrowPressHandler = new PtmfHolder_2A<MiiSelect, void, SheetSelectControl&, u32>(this, &MiiSelect::onRightArrowPress);
  mOnLeftArrowPressHandler = new PtmfHolder_2A<MiiSelect, void, SheetSelectControl&, u32>(this, &MiiSelect::onLeftArrowPress);
  mOnTabButtonClick = new PtmfHolder_3A<MiiSelect, void, TabControl&, u32, u32>(this, &MiiSelect::onTabButtonClick);
  Menu::onInit();
  static_cast<ControlsManipulatorManager&>(getManipulatorManager()).setDistanceFunc(2);
  setTransitionSound(0, 6);
}

ManipulatorManager& MiiSelect::getManipulatorManager() { return mControlsManipulatorManager; }

UIControl* MiiSelect::createExternalControl(u32 externControlId) {
  if ((s32)externControlId < MIIS_PER_PAGE) {
    PushButton* button = new PushButton();
    addControl(mControlCount++, button, 0);
    char variant[0x20];
    snprintf(variant, sizeof(variant), "ButtonMii%d", externControlId);
    button->load("button", "MiiSelectMii", variant, mActivePlayerBitfield, false, false);
    return button;
  } else {
    CtrlMenuBackButton* button = new CtrlMenuBackButton();
    addControl(mControlCount++, button, 0);
    button->load("button", "Back", "ButtonBackMultiMiiSelect", getActivePlayerBitfield(), false, true);
    setButtonHandlers(*button);
    return button;
  }
}

int MiiSelect::getActivePlayerBitfield() const { return mActivePlayerBitfield; }

void MiiSelect::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

UIControl* MiiSelect::createControl(u32 id) {
  s32 controlId = id;
  if (controlId == CONTROL_MII_NAME) {
    addControl(mControlCount++, &mMiiName, 0);
    ControlLoader loader(&mMiiName);
    loader.load("control", "MiiSelectName", "MiiSelectName", nullptr);
    return &mMiiName;
  }
  if (controlId == CONTROL_ARROWS) {
    addControl(mControlCount++, &mSheetSelectControl, 0);
    mSheetSelectControl.load("button", "MiiSelectArrowRight", "ButtonArrowRight", "MiiSelectArrowLeft",
                             "ButtonArrowLeft", mActivePlayerBitfield, false, false);
    mSheetSelectControl.setRightArrowHandler(*mOnRightArrowPressHandler);
    mSheetSelectControl.setLeftArrowHandler(*mOnLeftArrowPressHandler);
    return nullptr;
  }
  if (controlId == CONTROL_TABS) {
    const char* variants[] = {"TabWii", "TabGuest"};
    addControl(mControlCount++, &mTabControl, 0);
    s32 initialTab = MiiManager::spInstance->mOfficialCount == 0;
    mTabControl.load(2, initialTab, "control", "TabControlMiiSelect", variants, 1, false, false);
    mTabControl.setOnClickHandler(*mOnTabButtonClick);
  } else if (controlId == CONTROL_BLACK_BACK) {
    LayoutUIControl* control = new LayoutUIControl();
    addControl(mControlCount++, control, 0);
    ControlLoader loader(control);
    loader.load("control", "MiiBlackBack", "BlackBack", nullptr);
    control->mDrawPriority = -100.0f;
    return control;
  } else if (controlId == CONTROL_OBI_TOP) {
    LayoutUIControl* control = new LayoutUIControl();
    addControl(mControlCount++, control, 0);
    ControlLoader loader(control);
    loader.load("bg", "MenuObiTop", "MenuObiTopMultiMiiSelect", nullptr);
    control->mDrawPriority = -20.0f;
    return control;
  } else if (controlId == CONTROL_OBI_BOTTOM) {
    LayoutUIControl* control = new LayoutUIControl();
    addControl(mControlCount++, control, 0);
    ControlLoader loader(control);
    loader.load("bg", "MenuObiBottom", "MenuObiBottomMultiMiiSelect", nullptr);
    control->mDrawPriority = -20.0f;
    return control;
  }
  return nullptr;
}

void MiiSelect::onActivate() {
  mClickedButtonId = -1;
  const Section* section = SectionMgr::sInstance->mCurSection;
  if (section->getSectionId() == SECTION_MII_SELECT_1 || section->getSectionId() == SECTION_MII_SELECT_2) {
    mActiveHudSlotId = 0;
    mActivePlayerBitfield = 1;
    mPlayerBitfield = 1;
  } else if (section->getSectionId() == SECTION_P2_WIFI_SELECT_MII) {
    mActiveHudSlotId = 1;
    mActivePlayerBitfield = 2;
    mPlayerBitfield = 2;
  } else {
    mLocalPlayerCount = GetLocalPlayerCount();
    u32 players = 1 << mActiveHudSlotId;
    mActivePlayerBitfield = players;
    mPlayerBitfield = players;
  }
  Menu::onActivate();

  const SectionParams* params = SectionMgr::sInstance->mSectionParams;
  s32 mii = params->mMiiIndices[mActiveHudSlotId];
  s32 button;
  if (mii < getMiiCount(TAB_WII)) {
    mFirstMiiIdx = mii / MIIS_PER_PAGE * MIIS_PER_PAGE;
    mTabId = TAB_WII;
    button = mii - mFirstMiiIdx;
  } else {
    mFirstMiiIdx = (mii - getMiiCount(TAB_WII)) / MIIS_PER_PAGE * MIIS_PER_PAGE;
    mTabId = TAB_GUEST;
    button = mii - getMiiCount(TAB_WII) - mFirstMiiIdx;
  }
  setMiiIcons(mFirstMiiIdx);
  s32 count = getMiiCount(mTabId);
  mSheetSelectControl.setArrowsEnabled(mFirstMiiIdx > 0, mFirstMiiIdx + MIIS_PER_PAGE < count);
  mSheetSelectControl.setEnabledHudSlots(getActivePlayerBitfield());
  mTabControl.setEnabledHudSlots(getActivePlayerBitfield());
  mTabControl.selectInitial(mTabId);
  selectButton(*mExternControls[button]);
  onExternalButtonSelect(*mExternControls[button], mActiveHudSlotId);
  MiiManager::spInstance->mForceShown = true;
  mMiiName.mHudSlotId = mActiveHudSlotId;
}

void MiiSelect::afterControlUpdate() {}

void MiiSelect::onButtonClick(PushButton& button, u32 hudSlotId) {
  mClickedButtonId = -1;
  s32 id = button.mButtonId;
  if (id == BUTTON_BACK || id == MIIS_PER_PAGE) {
    switch (getSectionId()) {
    case SECTION_MII_SELECT_1:
    case SECTION_MII_SELECT_2:
      forceChangeSectionById(SECTION_MAIN_MENU_FROM_NEW_LICENSE, button);
      break;
    case SECTION_LICENSE_SETTINGS_MENU:
      loadPrevPageById(PAGE_LICENSE_SETTINGS, button);
      break;
    case SECTION_P2_WIFI_SELECT_MII:
      loadPrevPageById(PAGE_REGISTERED_PADS, button);
      break;
    case SECTION_LOCAL_MULTIPLAYER:
      endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
      break;
    }
    return;
  }

  ::System::Mii* mii = mPlayerMiis->getMii(id);
  mClickedButtonId = button.mButtonId;
  SectionMgr::sInstance->mSectionParams->mMiiIndices[mActiveHudSlotId] = mFirstMiiIdx + mClickedButtonId;
  if (mTabId == TAB_GUEST) {
    SectionMgr::sInstance->mSectionParams->mMiiIndices[mActiveHudSlotId] += MiiManager::spInstance->mOfficialCount;
  }
  Section* section = SectionMgr::sInstance->mCurSection;
  switch (section->getSectionId()) {
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
  case SECTION_LICENSE_SETTINGS_MENU: {
    LicenseChangeMii* page = dynamicCast<LicenseChangeMii>(section->mPages[PAGE_LICENSE_CHANGE_MII]);
    page->updateMiiGroup(&mii->mInfo.createID);
    page->prepareMessageBox();
    loadNextPageById(PAGE_APPROVE, button);
    break;
  }
  case SECTION_P2_WIFI_SELECT_MII:
    mPlayerMiis->setMiiShown(button.mButtonId, true);
    SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.copyMiiFrom(*mPlayerMiis, button.mButtonId, 1);
    SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.setMiiShown(1, true);
    loadNextPageById(PAGE_APPROVE2P_WFC, button);
    break;
  case SECTION_LOCAL_MULTIPLAYER: {
    mPlayerMiis->setMiiShown(mClickedButtonId, true);
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.copyMiiFrom(*mPlayerMiis, mClickedButtonId, hudSlotId);
    SectionMgr::sInstance->mSectionParams->mPlayerMiis.setMiiShown(hudSlotId, true);
    MenuDriverModelMgr* driverModels = MenuModelMgr::sInstance->mDriverModels;
    ::System::Mii* playerMii = SectionMgr::sInstance->mSectionParams->mPlayerMiis.getMii(hudSlotId);
    driverModels->setMii(mActiveHudSlotId, playerMii);
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
    break;
  }
  }
}

void MiiSelect::onExternalButtonSelect(PushButton& button, u32 hudSlotId) {
  if (getState() < STATE_ACTIVATING) {
    return;
  }
  s32 id = button.mButtonId;
  if (!(id < 0 || MIIS_PER_PAGE <= id)) {
    mText.mMiis[0] = mPlayerMiis->getMii(id);
    mMiiName.setMessage(MESSAGE_ID_MII_NAME, &mText);
  } else {
    mMiiName.resetMsg();
  }
}

void MiiSelect::onButtonDeselect(PushButton& button, u32 hudSlotId) { mMiiName.resetMsg(); }

void MiiSelect::onBackPress(u32 hudSlotId) {
  switch (getSectionId()) {
  case SECTION_MII_SELECT_1:
  case SECTION_MII_SELECT_2:
    forceChangeSectionWithDelayById(SECTION_MAIN_MENU_FROM_NEW_LICENSE, 0.0f);
    break;
  case SECTION_LICENSE_SETTINGS_MENU:
    loadPrevPageWithDelayById(PAGE_LICENSE_SETTINGS, 0.0f);
    break;
  case SECTION_P2_WIFI_SELECT_MII:
    loadPrevPageWithDelayById(PAGE_REGISTERED_PADS, 0.0f);
    break;
  default:
    endStateAnimated(ANIM_BACK, 0.0f);
    break;
  }
}

void MiiSelect::onDeactivate() { MiiManager::spInstance->mForceShown = false; }

void MiiSelect::onRightArrowPress(SheetSelectControl& control, u32 hudSlotId) {
  if (mFirstMiiIdx + MIIS_PER_PAGE < getMiiCount(mTabId)) {
    mFirstMiiIdx += MIIS_PER_PAGE;
    for (s32 i = 0; i < HUD_SLOT_COUNT; i++) {
      if (mActivePlayerBitfield & 1 << i) {
        mExternControls[0]->select(i);
      }
    }
    setMiiIcons(mFirstMiiIdx);
  }
  s32 count = getMiiCount(mTabId);
  mSheetSelectControl.setArrowsEnabled(mFirstMiiIdx > 0, mFirstMiiIdx + MIIS_PER_PAGE < count);
}

void MiiSelect::onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId) {
  if (mFirstMiiIdx > 0) {
    mFirstMiiIdx -= MIIS_PER_PAGE;
    setMiiIcons(mFirstMiiIdx);
    for (s32 i = 0; i < HUD_SLOT_COUNT; i++) {
      if (mActivePlayerBitfield & 1 << i) {
        mExternControls[MIIS_PER_PAGE - 1]->select(i);
      }
    }
  }
  s32 count = getMiiCount(mTabId);
  s32 firstMii = mFirstMiiIdx;
  mSheetSelectControl.setArrowsEnabled(firstMii > 0, firstMii + MIIS_PER_PAGE < count);
}

void MiiSelect::onTabButtonClick(TabControl& control, u32 hudSlotId, u32 optionId) {
  mFirstMiiIdx = 0;
  mTabId = optionId;
  setMiiIcons(0);
  if (getMiiCount(mTabId) != 0) {
    for (s32 i = 0; i < HUD_SLOT_COUNT; i++) {
      if (mActivePlayerBitfield & 1 << i) {
        mExternControls[0]->select(i);
      }
    }
  }
  s32 count = getMiiCount(mTabId);
  s32 firstMii = mFirstMiiIdx;
  mSheetSelectControl.setArrowsEnabled(firstMii > 0, firstMii + MIIS_PER_PAGE < count);
}

void MiiSelect::setMiiIcons(u8 firstMiiIdx) {
  for (u8 i = 0; i < MIIS_PER_PAGE; i++) {
    LayoutUIControl* control = dynamicCast<LayoutUIControl>(mControlGroup.at(i));
    if (firstMiiIdx + i < getMiiCount(mTabId)) {
      switch (mTabId) {
      case TAB_WII:
        mPlayerMiis->loadOfficialMii(i, (u8)(firstMiiIdx + i));
        break;
      case TAB_GUEST:
        mPlayerMiis->loadDefaultMii(i, (u8)(firstMiiIdx + i));
        break;
      }
      control->setMiiPane("chara", *mPlayerMiis, i, 0);
      control->setMiiPane("chara_shadow", *mPlayerMiis, i, 0);
      control->setMiiPane("chara_c_down", *mPlayerMiis, i, 0);
      control->setMiiPane("chara_light_01", *mPlayerMiis, i, 0);
      control->setMiiPane("chara_light_02", *mPlayerMiis, i, 0);
      control->mIsHidden = false;
      dynamicCast<PushButton>(control)->setPlayerBitfield(mActivePlayerBitfield);
    } else {
      control->mIsHidden = true;
      dynamicCast<PushButton>(control)->setPlayerBitfield(0);
    }
  }
}

int MiiSelect::getCurTabMiiCount() const { return getMiiCount(mTabId); }

} // namespace Pages

static inline void setTevColor(MainLayout& layout, const char* paneName, u32 idx, const GXColorS10& color) {
  layout.getPaneByName(paneName)->GetMaterial()->SetTevColor(idx, color);
}

void MiiName::initSelf() {
  GXColorS10 first;
  GXColorS10 second;
  getHudSlotColor(mHudSlotId, first, second);
  GXColorS10 color;
  color.r = (first.r + second.r) * 0.5f;
  color.g = (first.g + second.g) * 0.5f;
  color.b = (first.b + second.b) * 0.5f;
  color.a = (first.a + second.a) * 0.5f;
  setTevColor(mLayout, "black_parts_t_00", 0, color);
  setTevColor(mLayout, "black_parts_t_00", 1, color);
  setTevColor(mLayout, "black_parts_t_01", 0, color);
  setTevColor(mLayout, "black_parts_t_01", 1, color);
}

namespace Pages {

int MiiSelect::getPlayerBitfield() const { return mPlayerBitfield; }

MiiSelect::~MiiSelect() {}

} // namespace Pages
} // namespace UI
