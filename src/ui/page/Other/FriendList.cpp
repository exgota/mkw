// Friend list, friend details, removal and joining pages.
// Animation names in the static tables occupy eight-byte aligned slots.

#include <stdio.h>
#include <string.h>

#include <net/FriendManager.hpp>
#include <net/NetManager.hpp>
#include <system/Friend.hpp>
#include <system/GameScene.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/FriendList.hpp>
#include <ui/page/Other/FriendRoom.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/GlobeSearch.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/YesNo.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>
#include <ui/RuntimeTypeInfo.hpp>

extern "C" {
extern void* lbl_1_data_5E7C[];
extern void* lbl_1_data_5EE0[];
extern void* lbl_1_data_5F44[];
extern void* lbl_1_data_5FA8[];
extern void* lbl_1_data_5FB4[];
extern void* lbl_1_data_5FC0[];
extern void* lbl_1_data_6024[];
extern void* lbl_1_data_6030[];
extern void* lbl_1_data_603C[];
extern void* lbl_1_data_6088[];
extern void* lbl_1_data_60EC[];
extern void* lbl_1_data_6104[];
extern void* lbl_1_data_611C[];
extern void* lbl_1_data_6134[];

extern u8 __vt__Q22UI21CtrlMenuPageTitleText[];
extern u8 __vt__Q22UI18CtrlMenuBackButton[];

extern RuntimeTypeInfo lbl_1_bss_4528;
extern RuntimeTypeInfo lbl_1_bss_4530;
extern RuntimeTypeInfo lbl_1_bss_4534;
extern RuntimeTypeInfo lbl_1_bss_4538;
extern RuntimeTypeInfo lbl_1_bss_453C;
extern RuntimeTypeInfo lbl_1_bss_4540;

void __ct__Q22UI4PageFv(UI::Page*);
void __dt__Q22UI4PageFv(UI::Page*, int);
void __ct__Q22UI15LayoutUIControlFv(UI::LayoutUIControl*);
void __dt__Q22UI15LayoutUIControlFv(UI::LayoutUIControl*, int);
void __ct__Q22UI10PushButtonFv(UI::PushButton*);
void __dt__Q22UI10PushButtonFv(UI::PushButton*, int);
void __ct__Q22UI18SheetSelectControlFv(UI::SheetSelectControl*);
void __dt__Q22UI18SheetSelectControlFv(UI::SheetSelectControl*, int);
void __ct__Q22UI18ManipulatorManagerFv(UI::ManipulatorManager*);
void __dt__Q22UI18ManipulatorManagerFv(UI::ManipulatorManager*, int);
void __ct__Q22UI26ControlsManipulatorManagerFv(UI::ControlsManipulatorManager*);
void __dt__Q22UI26ControlsManipulatorManagerFv(UI::ControlsManipulatorManager*, int);
void __ct__Q22UI8MiiGroupFv(UI::MiiGroup*);
void __dt__Q22UI8MiiGroupFv(UI::MiiGroup*, int);
void __ct__Q22UI10BusySymbolFv(UI::BusySymbol*);
void __dt__Q22UI10BusySymbolFv(UI::BusySymbol*, int);
void __ct__Q22UI20MessageWindowControlFv(UI::MessageWindowControl*);
void __dt__Q22UI20MessageWindowControlFv(UI::MessageWindowControl*, int);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
void __dl__FPv(void*);

void qsort(void*, u32, u32, int (*)(const void*, const void*));
System::GameScene* getGameScene();
void FriendList_updateStatuses(UI::FriendList*);
s32 FriendList_getFriendCount(UI::FriendList*);
s32 FriendList_getFriendStatus(UI::FriendList*, u32);
s32 FriendList_isFriendStatusLessThan25(UI::FriendList*, u32);
void FriendList_removeFriend(UI::FriendList*, u32);
void fn_1_C2628(UI::FriendList*);
void fn_1_C2650(UI::FriendList*);
s32 fn_1_15E6CC(System::Nwc24Manager*, bool*);

UI::FriendButton* FriendButton_construct(UI::FriendButton*);
UI::FriendButton* FriendButton_destroy(UI::FriendButton*, int);
void FriendButton_setMii(UI::FriendButton*, u32);
void FriendListPage_updateMiiGroup(UI::Pages::FriendList*) NEVER_INLINE;
int FriendListPage_compareFriendIndexes(const u32*, const u32*);
int FriendListPage_friendStatusToValue(int);
void JoinFriendButton_setStatus(UI::JoinFriendButton*, s32);
void FriendInfoPage_setInfoText(UI::Pages::FriendInfo*, UI::MiiGroup*, s32);
void fn_1_C5FDC(UI::Pages::FriendInfo*, s32);
}

struct Method {
  int offset;
  int index;
  void (*function)();
};

struct Handler {
  void* table;
  void* page;
  Method method;
  void set(void* t, void* p, Method m) {
    table = t;
    page = p;
    method = m;
  }
};

struct AnimInit7 {
  const char* p[7];
};

struct AnimTable13 {
  const char* names[13];
};

template <typename T, typename Base>
static inline T* castByInfo(Base* obj, const nw4r::ut::detail::RuntimeTypeInfo* target) {
  if (obj == nullptr) return nullptr;
  const nw4r::ut::detail::RuntimeTypeInfo* t = target;
  if (obj && obj->GetRuntimeTypeInfo()->IsDerivedFrom(t)) return static_cast<T*>(obj);
  return nullptr;
}

template <typename T, typename Base>
static inline T* castByRawInfo(Base* obj, const void* target) {
  return castByInfo<T>(obj, reinterpret_cast<const nw4r::ut::detail::RuntimeTypeInfo*>(target));
}

template <typename T>
static inline T* getPage(UI::PageId id) {
  UI::Page* raw = UI::SectionMgr::sInstance->mCurSection->mPages[id];
  return UI::dynamicCast<T>(raw);
}

static inline UI::FriendList* getFriendList() {
  return UI::SectionMgr::sInstance->mCurSection->mFriendList;
}

static inline void setVtable(void* obj, void* vt) {
  *reinterpret_cast<void**>(obj) = vt;
}

static inline void destroyCtrlMenuTitleText(UI::CtrlMenuPageTitleText* ctrl) {
  if (ctrl != nullptr) __dt__Q22UI15LayoutUIControlFv(ctrl, 0);
}

static inline void destroyCtrlMenuBackButton(UI::CtrlMenuBackButton* btn) {
  if (btn != nullptr) __dt__Q22UI10PushButtonFv(btn, 0);
}

static inline void setPaneVisible(UI::LayoutUIControl* ctrl, const char* name, bool visible) {
  ctrl->getPaneByName(name)->SetVisible(visible);
}

static inline void updateFriendPreview(UI::FriendButton* self) {
  UI::Pages::Globe* globe = getPage<UI::Pages::Globe>(UI::PAGE_GLOBE);
  switch (self->mStatus) {
  case 1:
    globe->showFriendCode(self->mFriendIdx);
    break;
  case 2:
  case 3:
  case 4:
  case 5: {
    u32 idx = self->mFriendIdx;
    UI::Mii* mii = self->mMiiGroup->getMii(idx);
    globe->showFriend(*mii, idx, nullptr);
    break;
  }
  }
}

namespace FriendButtonData {
extern "C" const AnimInit7 friendButtonStates = {
    {"State\0\0", "Offline", "Online\0", "RandomMatching\0", "FriendParent\0\0\0", 0, 0}};
}

extern "C" {

/* FriendButton_getTypeName: FriendButton::getTypeName */
const char* FriendButton_getTypeName() {
  return "FriendButton";
}

/* FriendButton_construct: FriendButton::__ct */
UI::FriendButton* FriendButton_construct(UI::FriendButton* self) {
  __ct__Q22UI10PushButtonFv(self);
  setVtable(self, lbl_1_data_6134);
  self->mIsSelected = false;
  return self;
}

/* FriendButton_destroy: FriendButton::__dt */
UI::FriendButton* FriendButton_destroy(UI::FriendButton* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI10PushButtonFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

/* FriendButton_load: FriendButton::load */
void FriendButton_load(UI::FriendButton* self, u32 idx, UI::MiiGroup* miiGroup) {
  union {
    char buf[0x20];
    double _align;
  } u;
  snprintf(u.buf, 0x1f, "ButtonMii%1d", idx);
  AnimInit7 anims = FriendButtonData::friendButtonStates;
  self->loadWithAnims(anims.p, "button", "FriendListMii", u.buf, 1, false);
  self->mMiiGroup = miiGroup;
  self->mStatus = 0;
  self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
}

/* FriendButton_setMii: FriendButton::setMii */
void FriendButton_setMii(UI::FriendButton* self, u32 friendIdx) {
  self->mFriendIdx = friendIdx;
  s32 status = FriendList_getFriendStatus(getFriendList(), friendIdx);
  if (status != -1) {
    if (status != 0 && self->mMiiGroup->hasMiiTexObjs(self->mFriendIdx)) {
      self->setMiiPane("chara", *self->mMiiGroup, self->mFriendIdx, 0);
      self->setMiiPane("chara_shadow", *self->mMiiGroup, self->mFriendIdx, 0);
      self->setMiiPane("chara_c_down", *self->mMiiGroup, self->mFriendIdx, 0);
      self->setMiiPane("chara_light_01", *self->mMiiGroup, self->mFriendIdx, 0);
      self->setMiiPane("chara_light_02", *self->mMiiGroup, self->mFriendIdx, 0);
      self->mStatus = 2;
      setPaneVisible(self, "w_null", true);
    } else {
      self->setPicturePane("chara", "no_linkmii");
      self->setPicturePane("chara_shadow", "no_linkmii");
      self->setPicturePane("chara_c_down", "no_linkmii");
      self->setPicturePane("chara_light_01", "no_linkmii");
      self->setPicturePane("chara_light_02", "no_linkmii");
      self->mStatus = 1;
      setPaneVisible(self, "w_null", false);
    }
    self->setPlayerBitfield(1);
    self->mIsHidden = false;
  } else {
    self->setPlayerBitfield(0);
    self->mIsHidden = true;
    self->mStatus = 0;
  }
  self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
}

/* fn_1_C37A8 */
void fn_1_C37A8(UI::FriendButton* self) {
  updateFriendPreview(self);
}

/* FriendButton_initSelf: FriendButton::initSelf */
void FriendButton_initSelf(UI::FriendButton* self) {}

/* FriendButton_onUpdate: FriendButton::onUpdate */
void FriendButton_onUpdate(UI::FriendButton* self) {
  s32 nextState;
  if (self->mStatus == 0) {
    nextState = 0;
  }
  if (self->mStatus == 1 && !self->mMiiGroup->hasMiiTexObjs(self->mFriendIdx)) {
    nextState = 1;
  } else {
    s32 status = FriendList_getFriendStatus(getFriendList(), self->mFriendIdx);
    switch (status) {
    case 1:
      nextState = 2;
      break;
    case 2:
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20:
    case 25: case 26:
      nextState = 3;
      break;
    case 21: case 22: case 23: case 24:
      nextState = 4;
      break;
    case 3:
      nextState = 5;
      break;
    }
  }

  bool needRefresh = false;
  if (self->isSelected()) {
    if (self->mStatus == 1 && nextState != (s32)self->mStatus) {
      needRefresh = true;
    }
    if (self->mIsSelected == true && (self->mStatus == 4 || self->mStatus == 5)) {
      self->holdSound(0x40, -1);
    }
  }

  if (nextState != (s32)self->mStatus) {
    u32 expr;
    if (nextState < 0 || nextState > 1) {
      switch (nextState) {
      case 5:
        expr = 1;
        self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(3, 0.0f);
        if (self->mStatus == 3) {
          self->playSound(0x3e, 0);
        }
        break;
      case 4:
        expr = 1;
        self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(2, 0.0f);
        if (self->mStatus == 3) {
          self->playSound(0x3d, 0);
        }
        break;
      case 3:
        expr = 0;
        self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(1, 0.0f);
        if (self->mStatus == 4 || self->mStatus == 5) {
          self->playSound(0x3f, -1);
        }
        break;
      default:
        expr = 0;
        self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
        if (self->mStatus == 4 || self->mStatus == 5) {
          self->playSound(0x3f, -1);
        }
        break;
      }
    }
    self->setMiiPane("chara", *self->mMiiGroup, self->mFriendIdx, expr);
    self->setMiiPane("chara_shadow", *self->mMiiGroup, self->mFriendIdx, expr);
    self->setMiiPane("chara_c_down", *self->mMiiGroup, self->mFriendIdx, expr);
    self->setMiiPane("chara_light_01", *self->mMiiGroup, self->mFriendIdx, expr);
    self->setMiiPane("chara_light_02", *self->mMiiGroup, self->mFriendIdx, expr);
    setPaneVisible(self, "w_null", true);
    self->mStatus = nextState;
  }

  if (needRefresh) {
    updateFriendPreview(self);
  }

  self->mIsSelected = self->isSelected();
}

/* FriendButton_onSelect: FriendButton::onSelect */
void FriendButton_onSelect(UI::FriendButton* self) {
  updateFriendPreview(self);
}

/* FriendButton_onDeselect: FriendButton::onDeselect */
void FriendButton_onDeselect(UI::FriendButton* self) {
  UI::Pages::Globe* globe = UI::dynamicCast<UI::Pages::Globe>(
      UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_GLOBE]);
  globe->setView1();
}

} // extern "C"

namespace FriendListCallbacks {
extern "C" {
void FriendListPage_onFriendButtonClick(UI::Pages::FriendList*, UI::PushButton*);
void FriendListPage_onBackButtonClick(UI::Pages::FriendList*, UI::PushButton*);
void FriendListPage_onRightArrowPress(UI::Pages::FriendList*);
void FriendListPage_onLeftArrowPress(UI::Pages::FriendList*);
void FriendListPage_onBackPress(UI::Pages::FriendList*);
}
static Method method4954 = {0, -1, (void (*)())FriendListPage_onFriendButtonClick};
static Method method4A9C = {0, -1, (void (*)())FriendListPage_onBackButtonClick};
static Method method4B30 = {0, -1, (void (*)())FriendListPage_onRightArrowPress};
static Method method4C60 = {0, -1, (void (*)())FriendListPage_onLeftArrowPress};
static Method method4D58 = {0, -1, (void (*)())FriendListPage_onBackPress};
} // namespace FriendListCallbacks

static inline void updateButtons(UI::Pages::FriendList* self, s32 page) {
  for (s32 i = 0; i < 5; i++) {
    s32 idx = page * 5 + i;
    if (idx >= 30) break;
    FriendButton_setMii(&self->mFriendButtons[i], self->mSortedFriendsIdx[idx]);
  }
}

extern "C" {

/* __ct__Q32UI5Pages10FriendListFv: Pages::FriendList::__ct */
UI::Pages::FriendList* __ct__Q32UI5Pages10FriendListFv(UI::Pages::FriendList* self) {
  __ct__Q22UI4PageFv(self);
  setVtable(self, lbl_1_data_6088);
  __ct__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager);
  __construct_array(self->mFriendButtons, (void*)FriendButton_construct, (void*)FriendButton_destroy,
                    sizeof(UI::FriendButton), 5);
  UI::CtrlMenuPageTitleText* title = &self->mTitleText;
  __ct__Q22UI15LayoutUIControlFv(title);
  setVtable(title, __vt__Q22UI21CtrlMenuPageTitleText);
  UI::CtrlMenuBackButton* back = &self->mBackButton;
  __ct__Q22UI10PushButtonFv(back);
  setVtable(back, __vt__Q22UI18CtrlMenuBackButton);
  back->mBmgId = 0x7d1;
  back->mIsFading = FALSE;
  back->mFade = 0.0f;
  __ct__Q22UI18SheetSelectControlFv(&self->mArrows);
  __ct__Q22UI15LayoutUIControlFv(&self->mPageCounter);
  __ct__Q22UI8MiiGroupFv(&self->mMiiGroup);
  reinterpret_cast<Handler*>(&self->mOnFriendButtonClickHandler)
      ->set(lbl_1_data_611C, self, FriendListCallbacks::method4954);
  reinterpret_cast<Handler*>(&self->mOnBackButtonClickHandler)
      ->set(lbl_1_data_611C, self, FriendListCallbacks::method4A9C);
  reinterpret_cast<Handler*>(&self->mOnRightArrowPressHandler)
      ->set(lbl_1_data_6104, self, FriendListCallbacks::method4B30);
  reinterpret_cast<Handler*>(&self->mOnLeftArrowPressHandler)
      ->set(lbl_1_data_6104, self, FriendListCallbacks::method4C60);
  reinterpret_cast<Handler*>(&self->mOnBackPressHandler)
      ->set(lbl_1_data_60EC, self, FriendListCallbacks::method4D58);
  return self;
}

/* FriendListPage_destroy: Pages::FriendList::__dt */
UI::Pages::FriendList* FriendListPage_destroy(UI::Pages::FriendList* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI8MiiGroupFv(&self->mMiiGroup, -1);
    __dt__Q22UI15LayoutUIControlFv(&self->mPageCounter, -1);
    __dt__Q22UI18SheetSelectControlFv(&self->mArrows, -1);
    destroyCtrlMenuBackButton(&self->mBackButton);
    destroyCtrlMenuTitleText(&self->mTitleText);
    __destroy_arr(self->mFriendButtons, (void*)FriendButton_destroy, sizeof(UI::FriendButton), 5);
    __dt__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager, -1);
    __dt__Q22UI4PageFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

/* FriendListPage_onInit: Pages::FriendList::onInit */
void FriendListPage_onInit(UI::Pages::FriendList* self) {
#ifdef __MWERKS__
  extern AnimInit7 friendButtonStates;
#else
  extern const AnimInit7 friendButtonStates;
#endif
  self->mUpdateFrequency = (u32)-1;
  self->mCurPageIdx = 0;
  for (s32 i = 0; i < 30; i++) {
    self->mSortedFriendsIdx[i] = i;
  }
  self->mManipulatorManager.init(1, false);
  self->setManipulatorManager(&self->mManipulatorManager);
  self->mManipulatorManager.setDistanceFunc(2);
  self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
  self->initControlGroup(9);
  for (s32 i = 0; i < 5; i++) {
    UI::FriendButton* btn = &self->mFriendButtons[i];
    self->addControl(i, btn, 0);
    AnimInit7 anims;
    char name[0x20];
    snprintf(name, 0x1f, "ButtonMii%1d", i);
    anims = friendButtonStates;
    btn->loadWithAnims(anims.p, "button", "FriendListMii", name, 1, false);
    self->mFriendButtons[i].mMiiGroup = &self->mMiiGroup;
    self->mFriendButtons[i].mStatus = 0;
    btn->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
    btn->setOnClickHandler(
        *reinterpret_cast<const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>*>(
            &self->mOnFriendButtonClickHandler),
        false);
  }
  self->addControl(5, &self->mTitleText, 0);
  self->mTitleText.load(0);
  self->mTitleText.setMessage(0x1393, nullptr);
  self->addControl(6, &self->mBackButton, 0);
  self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  self->mBackButton.setOnClickHandler(
      *reinterpret_cast<const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>*>(
          &self->mOnBackButtonClickHandler),
      false);
  self->addControl(7, &self->mArrows, 0);
  self->mArrows.load("button", "FriendListArrowRight", "ButtonArrowRight", "FriendListArrowLeft",
                     "ButtonArrowLeft", 1, false, false);
  self->mArrows.setRightArrowHandler(self->mOnRightArrowPressHandler);
  self->mArrows.setLeftArrowHandler(self->mOnLeftArrowPressHandler);
  self->addControl(8, &self->mPageCounter, 0);
  {
    UI::ControlLoader loader(&self->mPageCounter);
    loader.load("control", "FriendListPageNum", "FriendListPageNum", nullptr);
  }
  self->mBackButton.selectInitial(0);
  self->mMiiGroup.init(30, 7, getGameScene()->getStructHeap(0));
  UI::SectionMgr::sInstance->mCurSection->createFriendList();
  FriendListPage_updateMiiGroup(self);
}

/* FriendListPage_onDispose: Pages::FriendList::onDispose */
void FriendListPage_onDispose(UI::Pages::FriendList* self) {}

/* FriendListPage_onActivate: Pages::FriendList::onActivate */
void FriendListPage_onActivate(UI::Pages::FriendList* self) {
  self->mNextPage = UI::PAGE_NONE;
  FriendList_updateStatuses(getFriendList());
  FriendListPage_updateMiiGroup(self);
  self->mUpdateFrequency = 300;
  if (!getFriendList()->isUpdating()) {
    fn_1_C2628(getFriendList());
  }
  qsort(self->mSortedFriendsIdx, 30, sizeof(u32),
        (int (*)(const void*, const void*))FriendListPage_compareFriendIndexes);
  self->mBackButton.selectInitial(0);
  self->mCurPageIdx = 0;
  updateButtons(self, self->mCurPageIdx);
  UI::Text::Info info;
  info.mIntToPass[0] = 1;
  s32 cnt = FriendList_getFriendCount(getFriendList());
  info.mIntToPass[1] = (cnt - 1) / 5 + 1;
  self->mPageCounter.setMessage(0x7d9, &info);
  if (self->mFriendButtons[0].mLocalPlayerBitfield & 1) {
    self->mFriendButtons[0].selectInitial(0);
  } else {
    self->mBackButton.selectInitial(0);
    getPage<UI::Pages::Globe>(UI::PAGE_GLOBE)->setView1();
  }
  self->mArrows.setArrowsEnabled(
      false, FriendList_getFriendStatus(getFriendList(), self->mSortedFriendsIdx[5]) != -1);
}

/* FriendListPage_beforeEntranceAnimations: Pages::FriendList::beforeEntranceAnimations */
void FriendListPage_beforeEntranceAnimations(UI::Pages::FriendList* self) {
  if (self->mFriendButtons[0].isSelected()) {
    UI::Pages::Globe* globe = getPage<UI::Pages::Globe>(UI::PAGE_GLOBE);
    switch (self->mFriendButtons[0].mStatus) {
    case 1:
      globe->showFriendCode(self->mFriendButtons[0].mFriendIdx);
      break;
    case 2:
    case 3:
    case 4:
    case 5: {
      u32 idx = self->mFriendButtons[0].mFriendIdx;
      UI::Mii* mii = self->mFriendButtons[0].mMiiGroup->getMii(idx);
      globe->showFriend(*mii, idx, nullptr);
      break;
    }
    }
  }
}

/* FriendListPage_beforeExitAnimations: Pages::FriendList::beforeExitAnimations */
void FriendListPage_beforeExitAnimations(UI::Pages::FriendList* self) {
  fn_1_C2650(getFriendList());
}

/* FriendListPage_onDeactivate: Pages::FriendList::onDeactivate */
void FriendListPage_onDeactivate(UI::Pages::FriendList* self) {
  if (Net::NetManager::spInstance->m_friendStatusChanged) {
    System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
    memcpy(license->getDwcFriends(), lbl_1_bss_4A30->m_friendListCopy,
           sizeof(lbl_1_bss_4A30->m_friendListCopy));
    UI::SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
    Net::NetManager::spInstance->m_friendStatusChanged = false;
  }
}

/* FriendListPage_afterControlUpdate: Pages::FriendList::afterControlUpdate */
void FriendListPage_afterControlUpdate(UI::Pages::FriendList* self) {
  if (self->mCurrentState == UI::STATE_ACTIVE) {
    s32 v = (s32)self->mUpdateFrequency - 1;
    self->mUpdateFrequency = v;
    if (v < 0) {
      FriendListPage_updateMiiGroup(self);
      self->mUpdateFrequency = 300;
      if (!getFriendList()->isUpdating()) {
        fn_1_C2628(getFriendList());
      }
    }
  }
}

/* addNewFriend__Q32UI5Pages10FriendListFUl: Pages::FriendList::addNewFriend */
void addNewFriend__Q32UI5Pages10FriendListFUl(UI::Pages::FriendList* self, u32 idx) {
  System::Friend* fr = getFriendList()->getFriend(idx);
  System::RawMii rawMii = fr->mData.mMii;
  self->mMiiGroup.loadMii(idx, reinterpret_cast<const RFLStoreData*>(&rawMii));
}

/* FriendListPage_onFriendButtonClick: Pages::FriendList::onFriendButtonClick */
void FriendListPage_onFriendButtonClick(UI::Pages::FriendList* self, UI::PushButton* btn) {
  UI::FriendButton* fb = castByRawInfo<UI::FriendButton>(btn, &lbl_1_bss_4528);
  UI::Page* raw = UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_FRIEND_INFO];
  UI::Pages::FriendInfo* infoPage = castByRawInfo<UI::Pages::FriendInfo>(raw, &lbl_1_bss_4534);
  FriendInfoPage_setInfoText(infoPage, &self->mMiiGroup, fb->mFriendIdx);
  self->mNextPage = UI::PAGE_FRIEND_INFO;
  f32 delay = fb->getAnimationFrameSize();
  self->endStateAnimated(UI::ANIM_NEXT, delay);
}

/* FriendListPage_onBackButtonClick: Pages::FriendList::onBackButtonClick */
void FriendListPage_onBackButtonClick(UI::Pages::FriendList* self, UI::PushButton* btn) {
  s32 id = UI::SectionMgr::sInstance->mCurSection->mSectionId;
  if (UI::SECTION_P1_WIFI <= id && id <= UI::SECTION_P1_WIFI_FROM_FIND_FRIEND) goto set8d;
  if (UI::SECTION_P2_WIFI <= id && id <= UI::SECTION_P2_WIFI_FROM_FIND_FRIEND) goto set8d;
  if (UI::SECTION_FRIENDS_LIST_1 <= id && id <= UI::SECTION_FRIENDS_LIST_2) goto set8e;
  goto done;
set8d:
  self->mNextPage = UI::PAGE_WFC_FRIENDS_MENU;
  goto done;
set8e:
  self->mNextPage = UI::PAGE_MKCHANNEL_FRIENDS_MENU;
done:
  f32 delay = btn->getAnimationFrameSize();
  self->endStateAnimated(UI::ANIM_BACK, delay);
}

static inline bool hasNextPage(UI::Pages::FriendList* self) {
  bool hasNext = false;
  s32 nextIdx = (self->mCurPageIdx + 1) * 5;
  if (nextIdx < 30 && FriendList_getFriendStatus(getFriendList(), self->mSortedFriendsIdx[nextIdx]) != -1) {
    hasNext = true;
  }
  return hasNext;
}

/* FriendListPage_onRightArrowPress: Pages::FriendList::onRightArrowPress */
void FriendListPage_onRightArrowPress(UI::Pages::FriendList* self) {
  s32 page = ++self->mCurPageIdx;
  updateButtons(self, page);
  UI::Text::Info info;
  info.mIntToPass[0] = page + 1;
  s32 cnt = FriendList_getFriendCount(getFriendList());
  info.mIntToPass[1] = (cnt - 1) / 5 + 1;
  self->mPageCounter.setMessage(0x7d9, &info);
  self->mFriendButtons[0].select(0);
  self->mArrows.setArrowsEnabled(true, hasNextPage(self));
}

/* FriendListPage_onLeftArrowPress: Pages::FriendList::onLeftArrowPress */
void FriendListPage_onLeftArrowPress(UI::Pages::FriendList* self) {
  s32 page = --self->mCurPageIdx;
  updateButtons(self, page);
  UI::Text::Info info;
  info.mIntToPass[0] = page + 1;
  s32 cnt = FriendList_getFriendCount(getFriendList());
  info.mIntToPass[1] = (cnt - 1) / 5 + 1;
  self->mPageCounter.setMessage(0x7d9, &info);
  self->mFriendButtons[4].select(0);
  self->mArrows.setArrowsEnabled(self->mCurPageIdx > 0, true);
}

/* FriendListPage_onBackPress: Pages::FriendList::onBackPress */
void FriendListPage_onBackPress(UI::Pages::FriendList* self) {
  s32 id = UI::SectionMgr::sInstance->mCurSection->mSectionId;
  if (UI::SECTION_P1_WIFI <= id && id <= UI::SECTION_P1_WIFI_FROM_FIND_FRIEND) goto set8d;
  if (UI::SECTION_P2_WIFI <= id && id <= UI::SECTION_P2_WIFI_FROM_FIND_FRIEND) goto set8d;
  if (UI::SECTION_FRIENDS_LIST_1 <= id && id <= UI::SECTION_FRIENDS_LIST_2) goto set8e;
  goto done;
set8d:
  self->mNextPage = UI::PAGE_WFC_FRIENDS_MENU;
  goto done;
set8e:
  self->mNextPage = UI::PAGE_MKCHANNEL_FRIENDS_MENU;
done:
  self->endStateAnimated(UI::ANIM_BACK, 0.0f);
}

/* fn_1_C4DC0 */
void fn_1_C4DC0(UI::Pages::FriendList* self) {
  qsort(self->mSortedFriendsIdx, 30, sizeof(u32),
        (int (*)(const void*, const void*))FriendListPage_compareFriendIndexes);
}

/* FriendListPage_compareFriendIndexes */
int FriendListPage_compareFriendIndexes(const u32* a, const u32* b) {
  u32 av = a[0];
  u32 bv = b[0];
  int va = FriendListPage_friendStatusToValue(FriendList_getFriendStatus(getFriendList(), av));
  int vb = FriendListPage_friendStatusToValue(FriendList_getFriendStatus(getFriendList(), bv));
  if (va < vb) return -1;
  if (va > vb) return 1;
  return av - bv;
}

/* FriendListPage_friendStatusToValue */
int FriendListPage_friendStatusToValue(int x) {
  switch (x) {
  case -2: return 10;
  case -1: return 5;
  case 0: return 4;
  case 1: return 3;
  case 2: return 2;
  case 3: return 0;
  case 4: return 2;
  case 5: return 2;
  case 6: return 2;
  case 7: return 2;
  case 8: return 2;
  case 9: return 2;
  case 10: return 2;
  case 11: return 2;
  case 12: return 2;
  case 13: return 2;
  case 14: return 2;
  case 15: return 2;
  case 16: return 2;
  case 17: return 2;
  case 18: return 2;
  case 19: return 2;
  case 20: return 2;
  case 21: return 1;
  case 22: return 1;
  case 23: return 1;
  case 24: return 1;
  case 25: return 2;
  case 26: return 2;
  default: return 10;
  }
}

/* FriendListPage_updatePageCounter */
void FriendListPage_updatePageCounter(UI::Pages::FriendList* self, s32 pageIdx) {
  for (s32 i = 0; i < 5; i++) {
    s32 pos = pageIdx * 5 + i;
    if (pos >= 30) break;
    FriendButton_setMii(&self->mFriendButtons[i], self->mSortedFriendsIdx[pos]);
  }
  UI::Text::Info info;
  info.mIntToPass[0] = pageIdx + 1;
  int n = FriendList_getFriendCount(getFriendList());
  info.mIntToPass[1] = (n - 1) / 5 + 1;
  self->mPageCounter.setMessage(0x7d9, &info);
}

/* FriendListPage_updateMiiGroup */
void FriendListPage_updateMiiGroup(UI::Pages::FriendList* self) {
  for (s32 i = 0; i < 30; i++) {
    int st = FriendList_getFriendStatus(getFriendList(), i);
    bool ok = ((u32)(st + 1) > 1);
    if (ok == true && !self->mMiiGroup.hasMii(i)) {
      System::RawMii raw = getFriendList()->getFriend(i)->mData.mMii;
      self->mMiiGroup.loadMii(i, reinterpret_cast<const RFLStoreData*>(&raw));
    } else if (ok == false && self->mMiiGroup.hasMii(i) == true) {
      self->mMiiGroup.deleteMii(i);
    }
  }
}

/* JoinFriendButton_getTypeName */
const char* JoinFriendButton_getTypeName() {
  return "JoinFriendButton";
}

/* JoinFriendButton_construct */
UI::JoinFriendButton* JoinFriendButton_construct(UI::JoinFriendButton* self) {
  __ct__Q22UI10PushButtonFv(self);
  setVtable(self, lbl_1_data_603C);
  return self;
}

} // extern "C"

static inline void setJoinBtnState(UI::JoinFriendButton* self, u32 anim, bool hidden, u32 bitfield) {
  self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(anim, 0.0f);
  self->mAnimator.getAnimationGroupById(5).playAnimationAtFrame(anim, 0.0f);
  self->mIsHidden = hidden;
  self->setPlayerBitfield(bitfield);
}

namespace FriendInfoCallbacks {
extern "C" {
void FriendInfoPage_onJoinButtonClick(UI::Pages::FriendInfo*, UI::PushButton*);
void FriendInfoPage_onRemoveButtonClick(UI::Pages::FriendInfo*, UI::PushButton*);
void FriendInfoPage_onBackButtonClick(UI::Pages::FriendInfo*, UI::PushButton*);
void FriendInfoPage_onBackPress(UI::Pages::FriendInfo*);
}
static Method method62C4 = {0, -1, (void (*)())FriendInfoPage_onJoinButtonClick};
static Method method6558 = {0, -1, (void (*)())FriendInfoPage_onRemoveButtonClick};
static Method method659C = {0, -1, (void (*)())FriendInfoPage_onBackButtonClick};
static Method method65E0 = {0, -1, (void (*)())FriendInfoPage_onBackPress};
} // namespace FriendInfoCallbacks

static inline bool isJoinable(s32 status) {
  if ((status >= 0x15 && status <= 0x18) || status == 3) return true;
  return false;
}

extern "C" {

/* JoinFriendButton_destroy_805D554C: JoinFriendButton::__dt */
UI::JoinFriendButton* JoinFriendButton_destroy_805D554C(UI::JoinFriendButton* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI10PushButtonFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

/* JoinFriendButton_destroy_805D55A4: JoinFriendButton::load */
static const AnimTable13 sJoinButtonStates = {
    {"State\0\0", "Offline", "Online\0", "RandomMatching\0", "FriendParent\0\0\0", 0, "State2\0",
     "Offline2\0\0\0\0\0\0\0", "Online2", "RandomMatching2", "FriendParent2\0\0", 0, 0}};
void JoinFriendButton_destroy_805D55A4(UI::JoinFriendButton* self) {
  AnimTable13 tbl = sJoinButtonStates;
  self->loadWithAnims(tbl.names, "button", "FriendSelectL", "Join", 1, false);
  setJoinBtnState(self, 0, true, 0);
}

/* JoinFriendButton_setStatus: JoinFriendButton::setStatus */
void JoinFriendButton_setStatus(UI::JoinFriendButton* self, s32 state) {
  s32 anim;
  switch (state) {
  case 3:
    anim = 3;
    break;
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
    anim = 2;
    break;
  default:
    anim = 0;
    break;
  }
  UI::AnimationGroup& grp = self->mAnimator.getAnimationGroupById(4);
  if (anim != grp.mCurAnimation) {
    switch (anim) {
    case 0:
      setJoinBtnState(self, 0, true, 0);
      break;
    case 2:
      setJoinBtnState(self, 2, false, 1);
      break;
    case 3:
      setJoinBtnState(self, 3, false, 1);
      break;
    }
  }
}

/* JoinFriendButton_onUpdate: JoinFriendButton::onUpdate */
void JoinFriendButton_onUpdate(UI::JoinFriendButton* self) {
  if (self->isSelected()) {
    self->holdSound(0x40, -1);
  }
}

/* __ct__Q32UI5Pages10FriendInfoFv */
UI::Pages::FriendInfo* __ct__Q32UI5Pages10FriendInfoFv(UI::Pages::FriendInfo* self) {
  __ct__Q22UI4PageFv(self);
  setVtable(self, lbl_1_data_5FC0);
  reinterpret_cast<Handler*>(&self->mOnJoinButtonClickHandler)
      ->set(lbl_1_data_6030, self, FriendInfoCallbacks::method62C4);
  reinterpret_cast<Handler*>(&self->mOnRemoveButtonClick)
      ->set(lbl_1_data_6030, self, FriendInfoCallbacks::method6558);
  reinterpret_cast<Handler*>(&self->mOnBackButtonClickHandler)
      ->set(lbl_1_data_6030, self, FriendInfoCallbacks::method659C);
  reinterpret_cast<Handler*>(&self->mOnBackPressHandler)
      ->set(lbl_1_data_6024, self, FriendInfoCallbacks::method65E0);
  __ct__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager);
  UI::CtrlMenuPageTitleText* title = &self->mTitleText;
  __ct__Q22UI15LayoutUIControlFv(title);
  setVtable(title, __vt__Q22UI21CtrlMenuPageTitleText);
  UI::JoinFriendButton* joinBtn = &self->mJoinButton;
  __ct__Q22UI10PushButtonFv(joinBtn);
  setVtable(joinBtn, lbl_1_data_603C);
  __ct__Q22UI10PushButtonFv(&self->mRemoveButton);
  UI::CtrlMenuBackButton* back = &self->mBackButton;
  __ct__Q22UI10PushButtonFv(back);
  setVtable(back, __vt__Q22UI18CtrlMenuBackButton);
  back->mBmgId = 0x7d1;
  back->mIsFading = FALSE;
  back->mFade = 0.0f;
  __ct__Q22UI15LayoutUIControlFv(&self->mControl1);
  __ct__Q22UI15LayoutUIControlFv(&self->mControl2);
  __ct__Q22UI15LayoutUIControlFv(&self->mControl3);
  __ct__Q22UI15LayoutUIControlFv(&self->mControl4);
  __ct__Q22UI8MiiGroupFv(&self->mMiiGroup);
  return self;
}

/* FriendInfoPage_destroy */
UI::Pages::FriendInfo* FriendInfoPage_destroy(UI::Pages::FriendInfo* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI8MiiGroupFv(&self->mMiiGroup, -1);
    __dt__Q22UI15LayoutUIControlFv(&self->mControl4, -1);
    __dt__Q22UI15LayoutUIControlFv(&self->mControl3, -1);
    __dt__Q22UI15LayoutUIControlFv(&self->mControl2, -1);
    __dt__Q22UI15LayoutUIControlFv(&self->mControl1, -1);
    destroyCtrlMenuBackButton(&self->mBackButton);
    __dt__Q22UI10PushButtonFv(&self->mRemoveButton, -1);
    if (&self->mJoinButton != nullptr) __dt__Q22UI10PushButtonFv(&self->mJoinButton, 0);
    destroyCtrlMenuTitleText(&self->mTitleText);
    __dt__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager, -1);
    __dt__Q22UI4PageFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

static inline void loadJoinBtn(UI::JoinFriendButton* btn, const AnimTable13* src) {
  AnimTable13 tbl = *src;
  btn->loadWithAnims(tbl.names, "button", "FriendSelectL", "Join", 1, false);
  setJoinBtnState(btn, 0, true, 0);
}

/* FriendSelectPage_init: Pages::FriendInfo::onInit */
static const AnimInit7 sFadeAnims = {
    {"Fade\0\0\0", "Show\0\0\0", 0, "Loop\0\0\0", "Loop\0\0\0", 0, 0}};
void FriendSelectPage_init(UI::Pages::FriendInfo* self) {
  self->mSelectedFriendIdx = (u32)-1;
  self->mNextPage = UI::PAGE_NONE;
  self->mMiiGroup.init(2, 12, nullptr);
  self->mMiiGroup.loadMii(
      0, reinterpret_cast<const RFLCreateID*>(
             &System::SaveDataManager::spInstance->getCurrentLicense()->miiId()));
  self->mManipulatorManager.init(1, false);
  self->setManipulatorManager(&self->mManipulatorManager);
  self->mManipulatorManager.setDistanceFunc(2);
  self->initControlGroup(8);
  self->addControl(1, &self->mJoinButton, 0);
  self->addControl(2, &self->mRemoveButton, 0);
  self->addControl(3, &self->mBackButton, 0);
  self->addControl(4, &self->mControl1, 0);
  self->addControl(5, &self->mControl2, 0);
  self->addControl(6, &self->mControl3, 0);
  self->addControl(7, &self->mControl4, 0);
  self->addControl(0, &self->mTitleText, 0);
  self->mTitleText.load(0);
  self->mTitleText.setMessage(0x1393, nullptr);
  loadJoinBtn(&self->mJoinButton, &sJoinButtonStates);
  self->mRemoveButton.load("button", "FriendSelectS", "Delete", 1, false, false);
  self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  {
    AnimInit7 anims = sFadeAnims;
    {
      UI::ControlLoader loader(&self->mControl1);
      loader.load("globe", "FriendSelectMessageWindow", "CantMatching", anims.p);
      self->mControl1.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
      self->mControl1.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    }
    {
      UI::ControlLoader loader(&self->mControl2);
      loader.load("globe", "FriendSelectMessageWindow", "NotBuddy", anims.p);
      self->mControl2.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
      self->mControl2.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    }
  }
  {
    const char* emptyAnims[2] = {nullptr, nullptr};
    {
      UI::ControlLoader loader(&self->mControl3);
      loader.load("globe", "FriendSelectRecordMe", "RecordMe", emptyAnims);
      self->mControl3.setMiiPane("chara_icon", self->mMiiGroup, 0, 3);
      self->mControl3.setMiiPane("chara_icon_sha", self->mMiiGroup, 0, 3);
      UI::Text::Info info;
      info.mMiis[0] = self->mMiiGroup.getMii(0);
      self->mControl3.setTextBoxMessage("mii_name", 0x251d, &info);
      self->mControl3.setTextBoxMessage("shadow", 0x251d, &info);
    }
    {
      UI::ControlLoader loader(&self->mControl4);
      loader.load("globe", "FriendSelectRecordFriend", "RecordFriend", emptyAnims);
      self->mControl4.setMiiPane("chara_icon", self->mMiiGroup, 1, 2);
      self->mControl4.setMiiPane("chara_icon_sha", self->mMiiGroup, 1, 2);
    }
  }
  self->mJoinButton.setOnClickHandler(
      *reinterpret_cast<const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>*>(
          &self->mOnJoinButtonClickHandler),
      false);
  self->mRemoveButton.setOnClickHandler(self->mOnRemoveButtonClick, false);
  self->mBackButton.setOnClickHandler(
      *reinterpret_cast<const UI::PtmfHolderBase_2A<void, UI::PushButton&, u32>*>(
          &self->mOnBackButtonClickHandler),
      false);
  self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
  self->mBackButton.selectInitial(0);
}

/* FriendInfoPage_onActivate */
void FriendInfoPage_onActivate(UI::Pages::FriendInfo* self) {
  self->mNextPage = UI::PAGE_NONE;
  self->mIsFriend = FriendList_getFriendStatus(getFriendList(), self->mSelectedFriendIdx);
  if (!self->mMiiGroup.hasMii(1)) {
    self->mIsFriend = 0;
  }
  s32 cur = (s32)self->mIsFriend;
  if (cur == 0) {
    self->mControl1.mIsHidden = true;
    self->mControl2.mIsHidden = false;
    self->mControl3.mIsHidden = true;
    self->mControl4.mIsHidden = true;
  } else if (isJoinable(cur)) {
    self->mControl1.mIsHidden = true;
    self->mControl2.mIsHidden = true;
    self->mControl3.mIsHidden = false;
    self->mControl4.mIsHidden = false;
  } else {
    self->mControl1.mIsHidden = false;
    self->mControl2.mIsHidden = true;
    self->mControl3.mIsHidden = false;
    self->mControl4.mIsHidden = false;
  }
  JoinFriendButton_setStatus(&self->mJoinButton, self->mIsFriend);
  if (self->mJoinButton.mLocalPlayerBitfield & 1) {
    self->mJoinButton.selectInitial(0);
  } else {
    self->mBackButton.selectInitial(0);
  }
}

/* FriendInfoPage_afterControlUpdate */
void FriendInfoPage_afterControlUpdate(UI::Pages::FriendInfo* self) {
  if (self->mIsFriend == 0) return;
  if ((self->mDuration % 300) != 0) return;
  FriendList_updateStatuses(getFriendList());
  s32 st = FriendList_getFriendStatus(getFriendList(), self->mSelectedFriendIdx);
  JoinFriendButton_setStatus(&self->mJoinButton, st);
  fn_1_C5FDC(self, st);
  if (isJoinable(st) == true && isJoinable(self->mIsFriend) == false) {
    self->mControl1.mIsHidden = true;
  } else if (isJoinable(st) == false && isJoinable(self->mIsFriend) == true) {
    if (self->mJoinButton.isSelected()) {
      self->mBackButton.select(0);
    }
    self->mControl1.mIsHidden = false;
  }
  self->mIsFriend = st;
}

/* fn_1_C5FDC: Pages::FriendInfo::playSound */
void fn_1_C5FDC(UI::Pages::FriendInfo* self, s32 st) {
  s32 old = (s32)self->mIsFriend;
  if (!isJoinable(old) && isJoinable(st) == true) {
    switch (st) {
    case 3:
      self->Page::playSound(0x3e, 0);
      break;
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
      self->Page::playSound(0x3d, 0);
      break;
    }
  } else if (isJoinable(old) == true && !isJoinable(st)) {
    self->Page::playSound(0x3f, -1);
  }
}

/* FriendInfoPage_setInfoText */
void FriendInfoPage_setInfoText(UI::Pages::FriendInfo* self, UI::MiiGroup* mgr, s32 idx) {
  self->mSelectedFriendIdx = idx;
  if (FriendList_getFriendStatus(getFriendList(), idx) != 0 && mgr->hasMii(idx)) {
    self->mMiiGroup.copyMiiFrom(*mgr, idx, 1);
    self->mFriendMii = mgr->getMii(idx);
    UI::Text::Info nameInfo;
    nameInfo.mMiis[0] = self->mMiiGroup.getMii(1);
    self->mControl4.setTextBoxMessage("mii_name", 0x251d, &nameInfo);
    self->mControl4.setTextBoxMessage("shadow", 0x251d, &nameInfo);
    System::Friend* fr = getFriendList()->getFriend(idx);
    UI::Text::Info winInfo;
    winInfo.mIntToPass[0] = fr->mData.mWins;
    self->mControl3.setTextBoxMessage("point", 0x13f1, &winInfo);
    self->mControl3.setTextBoxMessage("point_sha", 0x13f1, &winInfo);
    self->mControl3.setTextBoxMessage("pts", 0x1460, &winInfo);
    self->mControl3.setTextBoxMessage("pts_sha", 0x1460, &winInfo);
    UI::Text::Info lossInfo;
    lossInfo.mIntToPass[0] = fr->mData.mLosses;
    self->mControl4.setTextBoxMessage("point", 0x13f1, &lossInfo);
    self->mControl4.setTextBoxMessage("point_sha", 0x13f1, &lossInfo);
    self->mControl4.setTextBoxMessage("pts", 0x1460, &lossInfo);
    self->mControl4.setTextBoxMessage("pts_sha", 0x1460, &lossInfo);
  } else {
    self->mMiiGroup.deleteMii(1);
    self->mFriendMii = nullptr;
  }
}

/* fn_1_C62A0 */
int fn_1_C62A0(u32 arg) {
  if ((arg >= 0x15 && arg <= 0x18) || (s32)arg == 3) {
    return 1;
  }
  return 0;
}

/* FriendInfoPage_onJoinButtonClick */
void FriendInfoPage_onJoinButtonClick(UI::Pages::FriendInfo* self, UI::PushButton* btn) {
  switch (self->mIsFriend) {
  case 3: {
    UI::Pages::FriendRoomWaiting* page =
        getPage<UI::Pages::FriendRoomWaiting>(UI::PAGE_FRIEND_ROOM_WAITING);
    page->setRole(UI::Pages::FriendRoomWaiting::ROLE_GUEST);
    page->mFriendIdx = self->mSelectedFriendIdx;
    self->mNextPage = UI::PAGE_FRIEND_ROOM_WAITING;
    f32 delay = btn->getAnimationFrameSize();
    self->endStateAnimated(UI::ANIM_NEXT, delay);
    break;
  }
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18: {
    UI::Pages::GlobeSearch* page = getPage<UI::Pages::GlobeSearch>(UI::PAGE_GLOBE_SEARCH);
    page->mFriendIdx = self->mSelectedFriendIdx;
    switch (self->mIsFriend) {
    case 0x15:
    case 0x16:
      page->mSearchMode = UI::Pages::GlobeSearch::SEARCH_MODE_FRIEND_WORLDWIDE;
      break;
    case 0x17:
    case 0x18:
      page->mSearchMode = UI::Pages::GlobeSearch::SEARCH_MODE_FRIEND_REGIONAL;
      break;
    }
    switch (self->mIsFriend) {
    case 0x15:
    case 0x17:
      page->setGameMode(UI::Pages::GlobeSearch::GAME_MODE_VS);
      break;
    case 0x16:
    case 0x18:
      page->setGameMode(UI::Pages::GlobeSearch::GAME_MODE_BATTLE);
      break;
    }
    self->mNextPage = UI::PAGE_GLOBE_SEARCH;
    f32 delay = btn->getAnimationFrameSize();
    self->endStateAnimated(UI::ANIM_NEXT, delay);
    break;
  }
  }
  getPage<UI::Pages::Globe>(UI::PAGE_GLOBE)->setView0();
}

/* FriendInfoPage_onRemoveButtonClick */
void FriendInfoPage_onRemoveButtonClick(UI::Pages::FriendInfo* self, UI::PushButton* btn) {
  self->mNextPage = UI::PAGE_FRIEND_REMOVE;
  f32 delay = btn->getAnimationFrameSize();
  self->endStateAnimated(UI::ANIM_NEXT, delay);
}

/* FriendInfoPage_onBackButtonClick */
void FriendInfoPage_onBackButtonClick(UI::Pages::FriendInfo* self, UI::PushButton* btn) {
  self->mNextPage = UI::PAGE_FRIEND_LIST;
  f32 delay = btn->getAnimationFrameSize();
  self->endStateAnimated(UI::ANIM_BACK, delay);
}

/* FriendInfoPage_onBackPress */
void FriendInfoPage_onBackPress(UI::Pages::FriendInfo* self) {
  self->mNextPage = UI::PAGE_FRIEND_LIST;
  self->endStateAnimated(UI::ANIM_BACK, 0.0f);
}

} // extern "C"

namespace FriendRemoveCallbacks {
extern "C" {
void FriendRemovePage_onRemoveButtonClick(UI::Pages::FriendRemove*, UI::PushButton*);
void FriendRemovePage_onCancelAndBackButtonClick(UI::Pages::FriendRemove*, UI::PushButton*);
void FriendRemovePage_onBackPress(UI::Pages::FriendRemove*);
}
static Method method6BE8 = {0, -1, (void (*)())FriendRemovePage_onRemoveButtonClick};
static Method method6DDC = {0, -1, (void (*)())FriendRemovePage_onCancelAndBackButtonClick};
static Method method6E38 = {0, -1, (void (*)())FriendRemovePage_onBackPress};
} // namespace FriendRemoveCallbacks

extern "C" {

/* __ct__Q32UI5Pages12FriendRemoveFv */
UI::Pages::FriendRemove* __ct__Q32UI5Pages12FriendRemoveFv(UI::Pages::FriendRemove* self) {
  __ct__Q22UI4PageFv(self);
  setVtable(self, lbl_1_data_5F44);
  reinterpret_cast<Handler*>(&self->mOnRemoveButtonClickHandler)
      ->set(lbl_1_data_5FB4, self, FriendRemoveCallbacks::method6BE8);
  reinterpret_cast<Handler*>(&self->mOnCancelAndBackButtonClickHandler)
      ->set(lbl_1_data_5FB4, self, FriendRemoveCallbacks::method6DDC);
  reinterpret_cast<Handler*>(&self->mOnBackPressHandler)
      ->set(lbl_1_data_5FA8, self, FriendRemoveCallbacks::method6E38);
  __ct__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager);
  UI::CtrlMenuPageTitleText* title = &self->mTitleText;
  __ct__Q22UI15LayoutUIControlFv(title);
  setVtable(title, __vt__Q22UI21CtrlMenuPageTitleText);
  __ct__Q22UI10PushButtonFv(&self->mRemoveButton);
  __ct__Q22UI10PushButtonFv(&self->mCancelButton);
  UI::CtrlMenuBackButton* back = &self->mBackButton;
  __ct__Q22UI10PushButtonFv(back);
  setVtable(back, __vt__Q22UI18CtrlMenuBackButton);
  back->mBmgId = 0x7d1;
  back->mIsFading = FALSE;
  back->mFade = 0.0f;
  return self;
}

/* FriendRemovePage_destroy */
UI::Pages::FriendRemove* FriendRemovePage_destroy(UI::Pages::FriendRemove* self, int flag) {
  if (self != nullptr) {
    destroyCtrlMenuBackButton(&self->mBackButton);
    __dt__Q22UI10PushButtonFv(&self->mCancelButton, -1);
    __dt__Q22UI10PushButtonFv(&self->mRemoveButton, -1);
    destroyCtrlMenuTitleText(&self->mTitleText);
    __dt__Q22UI26ControlsManipulatorManagerFv(&self->mManipulatorManager, -1);
    __dt__Q22UI4PageFv(self, 0);
    if (flag > 0) __dl__FPv(self);
  }
  return self;
}

/* FriendDeletePage_init: Pages::FriendRemove::onInit */
void FriendDeletePage_init(UI::Pages::FriendRemove* self) {
  self->mNextPage = UI::PAGE_NONE;
  self->mManipulatorManager.init(1, false);
  self->mManipulatorManager.setDistanceFunc(1);
  self->setManipulatorManager(&self->mManipulatorManager);
  self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
  self->initControlGroup(4);
  self->addControl(0, &self->mTitleText, 0);
  self->mTitleText.load(0);
  self->mTitleText.setMessage(0x145d, nullptr);
  self->addControl(1, &self->mRemoveButton, 0);
  self->mRemoveButton.load("button", "FriendDeleteConfirm", "ButtonYes", 1, false, false);
  self->mRemoveButton.setOnClickHandler(self->mOnRemoveButtonClickHandler, false);
  self->addControl(2, &self->mCancelButton, 0);
  self->mCancelButton.load("button", "FriendDeleteConfirm", "ButtonNo", 1, false, false);
  self->mCancelButton.setOnClickHandler(self->mOnCancelAndBackButtonClickHandler, false);
  self->addControl(3, &self->mBackButton, 0);
  self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  self->mBackButton.setOnClickHandler(self->mOnCancelAndBackButtonClickHandler, false);
  self->mCancelButton.selectInitial(0);
}

/* FriendRemovePage_onActivate */
void FriendRemovePage_onActivate(UI::Pages::FriendRemove* self) {
  self->mNextPage = UI::PAGE_NONE;
  self->mCancelButton.selectInitial(0);
  if (self->mAnimDirection == UI::ANIM_NEXT) {
    getPage<UI::Pages::Globe>(UI::PAGE_GLOBE)->setFriendActivityVisible(false);
  }
}

/* FriendRemovePage_onDeactivate */
void FriendRemovePage_onDeactivate(UI::Pages::FriendRemove* self) {
  if (self->mAnimDirection == UI::ANIM_BACK) {
    getPage<UI::Pages::Globe>(UI::PAGE_GLOBE)->setFriendActivityVisible(true);
  }
}

/* FriendRemovePage_onResume */
void FriendRemovePage_onResume(UI::Pages::FriendRemove* self) {
  UI::Pages::YesNo* page = getPage<UI::Pages::YesNo>(UI::PAGE_VOTERANDOM_MESSAGE_BOX);
  if (page->mClickedButtonId == 0) {
    self->mNextPage = UI::PAGE_FRIEND_REMOVING;
    self->endStateAnimated(UI::ANIM_NEXT, 0.0f);
  }
}

/* FriendRemovePage_onRemoveButtonClick */
void FriendRemovePage_onRemoveButtonClick(UI::Pages::FriendRemove* self, UI::PushButton* button) {
  UI::Page* raw = UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_FRIEND_INFO];
  UI::Pages::FriendInfo* infoPage = castByRawInfo<UI::Pages::FriendInfo>(raw, &lbl_1_bss_4534);
  if (FriendList_isFriendStatusLessThan25(getFriendList(), infoPage->mSelectedFriendIdx) != 0) {
    UI::Pages::YesNo* yesNo = getPage<UI::Pages::YesNo>(UI::PAGE_VOTERANDOM_MESSAGE_BOX);
    yesNo->reset();
    yesNo->setMessageBoxMsg(0x1461, nullptr);
    yesNo->prepareButton(0, 0x7d2, nullptr, (u32)-1, nullptr);
    yesNo->prepareButton(1, 0x7d3, nullptr, (u32)-1, nullptr);
    yesNo->mInitialButtonIdx = 1;
    self->addPageLayer(UI::PAGE_VOTERANDOM_MESSAGE_BOX, 0);
    button->setClickSoundId(0);
  } else {
    self->mNextPage = UI::PAGE_FRIEND_REMOVING;
    f32 delay = button->getAnimationFrameSize();
    self->endStateAnimated(UI::ANIM_NEXT, delay);
  }
}

/* FriendRemovePage_onCancelAndBackButtonClick */
void FriendRemovePage_onCancelAndBackButtonClick(UI::Pages::FriendRemove* self,
                                                 UI::PushButton* button) {
  button->setClickSoundId(6);
  self->mNextPage = UI::PAGE_FRIEND_INFO;
  f32 delay = button->getAnimationFrameSize();
  self->endStateAnimated(UI::ANIM_BACK, delay);
}

/* FriendRemovePage_onBackPress */
void FriendRemovePage_onBackPress(UI::Pages::FriendRemove* self) {
  self->mNextPage = UI::PAGE_FRIEND_INFO;
  self->endStateAnimated(UI::ANIM_BACK, 0.0f);
}

/* __ct__Q32UI5Pages14FriendRemovingFv: Pages::FriendRemoving::__ct */
UI::Pages::FriendRemoving* __ct__Q32UI5Pages14FriendRemovingFv(UI::Pages::FriendRemoving* self) {
  __ct__Q22UI4PageFv(self);
  setVtable(self, lbl_1_data_5EE0);
  __ct__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager);
  UI::CtrlMenuPageTitleText* title = &self->mTitleText;
  __ct__Q22UI15LayoutUIControlFv(title);
  setVtable(title, __vt__Q22UI21CtrlMenuPageTitleText);
  __ct__Q22UI10BusySymbolFv(&self->mBusySymbol);
  __ct__Q22UI20MessageWindowControlFv(&self->mMessageWindow);
  return self;
}

/* FriendRemovingPage_destroy: Pages::FriendRemoving::__dt */
UI::Pages::FriendRemoving* FriendRemovingPage_destroy(UI::Pages::FriendRemoving* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI20MessageWindowControlFv(&self->mMessageWindow, -1);
    __dt__Q22UI10BusySymbolFv(&self->mBusySymbol, -1);
    destroyCtrlMenuTitleText(&self->mTitleText);
    __dt__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager, -1);
    __dt__Q22UI4PageFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

/* FriendRemovingPage_onInit: Pages::FriendRemoving::onInit */
void FriendRemovingPage_onInit(UI::Pages::FriendRemoving* self) {
  self->mManipulatorManager.init(0, false);
  self->setManipulatorManager(&self->mManipulatorManager);
  self->initControlGroup(3);
  self->addControl(0, &self->mTitleText, 0);
  self->mTitleText.load(0);
  self->mTitleText.setMessage(0x145d, nullptr);
  self->addControl(1, &self->mBusySymbol, 0);
  self->mBusySymbol.load("message_window", "FriendDeleteBusySymbol", "BusySymbol");
  self->addControl(2, &self->mMessageWindow, 0);
  self->mMessageWindow.load("message_window", "FriendDeleteMessageWindow", "FriendDelete");
  self->mMessageWindow.setMessage(0x145c, nullptr);
}

/* FriendRemovingPage_onActivate: Pages::FriendRemoving::onActivate */
void FriendRemovingPage_onActivate(UI::Pages::FriendRemoving* self) {
  UI::Page* raw = UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_FRIEND_INFO];
  UI::Pages::FriendInfo* infoPage = castByRawInfo<UI::Pages::FriendInfo>(raw, &lbl_1_bss_4534);
  u32 id = infoPage->mSelectedFriendIdx;
  self->mRemovedIdx = id;
  FriendList_removeFriend(getFriendList(), id);
  getFriendList()->saveToRKSYS();
  getFriendList()->sendFriendCodes();
  self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_IDLE;
}

/* FriendRemovingPage_beforeExitAnimations: Pages::FriendRemoving::beforeExitAnimations */
void FriendRemovingPage_beforeExitAnimations(UI::Pages::FriendRemoving* self) {
  getPage<UI::Pages::Globe>(UI::PAGE_GLOBE)->setView1();
  UI::Pages::MessageBox* msgBox = UI::castPage<UI::Pages::MessageBox>(
      UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGEBOX]);
  msgBox->reset();
  msgBox->setTitleText(0x145d, nullptr);
  msgBox->setMessageWindowText(0x145b, nullptr);
  msgBox->mNextPageId = UI::PAGE_FRIEND_LIST;
}

/* FriendRemovingPage_afterControlUpdate: Pages::FriendRemoving::afterControlUpdate */
void FriendRemovingPage_afterControlUpdate(UI::Pages::FriendRemoving* self) {
  if (self->mCurrentState < UI::STATE_ENTERING) return;
  if (self->mCurrentState > UI::STATE_ACTIVE) return;
  switch (self->mRemoveStatus) {
  case UI::Pages::FriendRemoving::FRIEND_REMOVE_IDLE:
    if (!getFriendList()->isUpdating()) {
      memcpy(System::SaveDataManager::spInstance->getCurrentLicense()->getDwcFriends(),
             lbl_1_bss_4A30->m_friendListCopy, sizeof(lbl_1_bss_4A30->m_friendListCopy));
      self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_STARTING;
    }
    break;
  case UI::Pages::FriendRemoving::FRIEND_REMOVE_STARTING: {
    UI::Pages::GhostManager* ghostMgr = getPage<UI::Pages::GhostManager>(UI::PAGE_GHOST_MANAGER);
    if (ghostMgr->mState == UI::Pages::GhostManager::STATE_IDLE) {
      ghostMgr->mList.fillWithDownloadedGhosts();
      s32 target = self->mRemovedIdx + UI::GHOST_FRIEND_FIRST;
      s32 idx = -1;
      for (s32 i = 0; i < ghostMgr->mList.getCount(); i++) {
        if (target == ghostMgr->mList.getGhostData(i)->getType()) {
          idx = i;
          break;
        }
      }
      if (idx >= 0) {
        ghostMgr->mList.eraseEntry(idx);
      } else {
        UI::SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
        self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_WAITING;
      }
    }
    break;
  }
  case UI::Pages::FriendRemoving::FRIEND_REMOVE_WAITING:
    if (!UI::SectionMgr::sInstance->mRksysRequester->checkRequests()) {
      if (fn_1_15E6CC(System::ptr_Nwc24Manager, self->mHasNewFriendChallenge) != 0) {
        self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_REQUEST_COMPLETE;
      } else {
        s16 lic = System::SaveDataManager::spInstance->getCurrentLicenseId();
        UI::SectionMgr::sInstance->mSectionParams->mHasNewFriendChallenge[lic] = false;
        self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_DONE;
      }
    }
    break;
  case UI::Pages::FriendRemoving::FRIEND_REMOVE_REQUEST_COMPLETE:
    if (System::ptr_Nwc24Manager->getJobState() != System::Nwc24Manager::JOB_STATE_RUNNING) {
      if (System::ptr_Nwc24Manager->getJobResult() == System::Nwc24Manager::JOB_RESULT_SUCCESS) {
        s16 lic = System::SaveDataManager::spInstance->getCurrentLicenseId();
        UI::SectionMgr::sInstance->mSectionParams->mHasNewFriendChallenge[lic] =
            self->mHasNewFriendChallenge[lic];
      } else {
        if (System::ptr_Nwc24Manager->getJobResult() == System::Nwc24Manager::FAILURE_SYSTEM_MEMORY) {
          UI::SectionMgr::sInstance->mRksysRequester->showMemoryError();
        }
        s16 lic = System::SaveDataManager::spInstance->getCurrentLicenseId();
        UI::SectionMgr::sInstance->mSectionParams->mHasNewFriendChallenge[lic] = false;
      }
      self->mRemoveStatus = UI::Pages::FriendRemoving::FRIEND_REMOVE_DONE;
    }
    break;
  case UI::Pages::FriendRemoving::FRIEND_REMOVE_DONE:
    if (self->mCurrentState == UI::STATE_ACTIVE && self->mCurStateDuration >= 30) {
      self->endStateAnimated(UI::ANIM_NEXT, 0.0f);
    }
    break;
  }
}

/* __ct__Q32UI5Pages13FriendJoinMgrFv: Pages::FriendJoinMgr::__ct */
UI::Pages::FriendJoinMgr* __ct__Q32UI5Pages13FriendJoinMgrFv(UI::Pages::FriendJoinMgr* self) {
  __ct__Q22UI4PageFv(self);
  setVtable(self, lbl_1_data_5E7C);
  __ct__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager);
  return self;
}

/* FriendJoinMgrPage_destroy: Pages::FriendJoinMgr::__dt */
UI::Pages::FriendJoinMgr* FriendJoinMgrPage_destroy(UI::Pages::FriendJoinMgr* self, int flags) {
  if (self != nullptr) {
    __dt__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager, -1);
    __dt__Q22UI4PageFv(self, 0);
    if (flags > 0) __dl__FPv(self);
  }
  return self;
}

/* FriendJoinMgrPage_onInit: Pages::FriendJoinMgr::onInit */
void FriendJoinMgrPage_onInit(UI::Pages::FriendJoinMgr* self) {
  self->mManipulatorManager.init(0, false);
  self->setManipulatorManager(&self->mManipulatorManager);
  self->initControlGroup(0);
  UI::SectionMgr::sInstance->mCurSection->createFriendList();
}

/* FriendJoinMgrPage_onActivate: Pages::FriendJoinMgr::onActivate */
void FriendJoinMgrPage_onActivate(UI::Pages::FriendJoinMgr* self) {
  FriendList_updateStatuses(getFriendList());
  UI::SectionMgr* sm = UI::SectionMgr::sInstance;
  s32 status = FriendList_getFriendStatus(sm->mCurSection->mFriendList,
                                          sm->mSectionParams->mFriendIdxJoinedViaChannel);
  switch (status) {
  case 3: {
    UI::Pages::FriendRoomWaiting* page =
        getPage<UI::Pages::FriendRoomWaiting>(UI::PAGE_FRIEND_ROOM_WAITING);
    page->setRole(UI::Pages::FriendRoomWaiting::ROLE_GUEST);
    page->mFriendIdx = UI::SectionMgr::sInstance->mSectionParams->mFriendIdxJoinedViaChannel;
    self->mNextPage = UI::PAGE_FRIEND_ROOM_WAITING;
    break;
  }
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18: {
    UI::Pages::GlobeSearch* page = getPage<UI::Pages::GlobeSearch>(UI::PAGE_GLOBE_SEARCH);
    page->mFriendIdx = UI::SectionMgr::sInstance->mSectionParams->mFriendIdxJoinedViaChannel;
    switch (status) {
    case 0x15:
    case 0x16:
      page->mSearchMode = UI::Pages::GlobeSearch::SEARCH_MODE_FRIEND_WORLDWIDE;
      break;
    case 0x17:
    case 0x18:
      page->mSearchMode = UI::Pages::GlobeSearch::SEARCH_MODE_FRIEND_REGIONAL;
      break;
    }
    switch (status) {
    case 0x15:
    case 0x17:
      page->setGameMode(UI::Pages::GlobeSearch::GAME_MODE_VS);
      break;
    case 0x16:
    case 0x18:
      page->setGameMode(UI::Pages::GlobeSearch::GAME_MODE_BATTLE);
      break;
    }
    self->mNextPage = UI::PAGE_GLOBE_SEARCH;
    break;
  }
  default: {
    UI::Pages::MessageBox* page = UI::castPage<UI::Pages::MessageBox>(
        UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGEBOX]);
    page->reset();
    page->setMessageWindowText(0xfb6, nullptr);
    page->mNextPageId = UI::PAGE_FRIEND_LIST;
    self->mNextPage = UI::PAGE_MESSAGEBOX;
    break;
  }
  }
}

/* FriendJoinMgrPage_beforeEntranceAnimations */
void FriendJoinMgrPage_beforeEntranceAnimations(UI::Pages::FriendJoinMgr* self) {
  self->endState();
}

/* FriendJoinMgrPage_afterEntranceAnimations */
void FriendJoinMgrPage_afterEntranceAnimations(UI::Pages::FriendJoinMgr* self) {
  self->endStateAnimated(UI::ANIM_NONE, 0.0f);
}

/* FriendJoinMgrPage_beforeExitAnimations */
void FriendJoinMgrPage_beforeExitAnimations(UI::Pages::FriendJoinMgr* self) {
  self->endExitState();
}

/* FriendJoinMgrPage_getNextPage */
UI::PageId FriendJoinMgrPage_getNextPage(UI::Pages::FriendJoinMgr* self) {
  return self->mNextPage;
}

/* FriendJoinMgrPage_GetRuntimeTypeInfo */
void* FriendJoinMgrPage_GetRuntimeTypeInfo() {
  return &lbl_1_bss_4540;
}

/* FriendRemovingPage_isHomeMenuWorking */
s32 FriendRemovingPage_isHomeMenuWorking() {
  return 3;
}

/* FriendRemovingPage_getNextPage */
UI::PageId FriendRemovingPage_getNextPage() {
  return UI::PAGE_MESSAGEBOX;
}

/* FriendRemovingPage_GetRuntimeTypeInfo */
void* FriendRemovingPage_GetRuntimeTypeInfo() {
  return &lbl_1_bss_453C;
}

/* FriendRemovePage_getNextPage */
UI::PageId FriendRemovePage_getNextPage(UI::Pages::FriendRemove* self) {
  return self->mNextPage;
}

/* FriendRemovePage_GetRuntimeTypeInfo */
void* FriendRemovePage_GetRuntimeTypeInfo() {
  return &lbl_1_bss_4538;
}

/* FriendInfoPage_getNextPage */
UI::PageId FriendInfoPage_getNextPage(UI::Pages::FriendInfo* self) {
  return self->mNextPage;
}

/* FriendInfoPage_GetRuntimeTypeInfo */
void* FriendInfoPage_GetRuntimeTypeInfo() {
  return &lbl_1_bss_4534;
}

/* JoinFriendButton_GetRuntimeTypeInfo */
void* JoinFriendButton_GetRuntimeTypeInfo() {
  return &lbl_1_bss_4530;
}

/* FriendListPage_getNextPage */
UI::PageId FriendListPage_getNextPage(UI::Pages::FriendList* self) {
  return self->mNextPage;
}

/* FriendListPage_GetRuntimeTypeInfo */
const nw4r::ut::detail::RuntimeTypeInfo* FriendListPage_GetRuntimeTypeInfo() {
  return &UI::Pages::FriendList::typeInfo;
}

/* FriendButton_GetRuntimeTypeInfo */
void* FriendButton_GetRuntimeTypeInfo() {
  return &lbl_1_bss_4528;
}

} // extern "C"

namespace FriendHandlers {
struct Target;

struct Ptmf1 {
  u32 vtable;
  Target* obj;
  void (Target::*fn)(u32);
};

struct Ptmf2 {
  u32 vtable;
  Target* obj;
  void (Target::*fn)(u32, u32);
};

extern "C" {
void TriggerPtmf_805D7DF0(Ptmf2* self, u32 a, u32 b) {
  (self->obj->*(self->fn))(a, b);
}

void TriggerPtmf_805D7E20(Ptmf2* self, u32 a, u32 b) {
  (self->obj->*(self->fn))(a, b);
}

void TriggerPtmf_805D7E50(Ptmf2* self, u32 a, u32 b) {
  (self->obj->*(self->fn))(a, b);
}

void TriggerPtmf_805D7E80(Ptmf2* self, u32 a, u32 b) {
  (self->obj->*(self->fn))(a, b);
}

void TriggerPtmf_805D7EB0(Ptmf1* self, u32 a) {
  (self->obj->*(self->fn))(a);
}

void TriggerPtmf_805D7EE0(Ptmf1* self, u32 a) {
  (self->obj->*(self->fn))(a);
}

void TriggerPtmf_805D7F10(Ptmf1* self, u32 a) {
  (self->obj->*(self->fn))(a);
}
}
} // namespace FriendHandlers

namespace FriendTables {
extern "C" {
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void init__Q22UI10PushButtonFv();
void update__Q22UI10PushButtonFv();
void draw__Q22UI15LayoutUIControlFi();
void initSelf__Q22UI9UIControlFv();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();
void onLoad__Q22UI10PushButtonFv();
void onSelect__Q22UI10PushButtonFUl();
void onDeselect__Q22UI10PushButtonFUl();
void onClick__Q22UI10PushButtonFUlUl();

void* lbl_1_data_5E7C[] = {
    0,
    0,
    (void*)FriendJoinMgrPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)FriendJoinMgrPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)FriendJoinMgrPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)FriendJoinMgrPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)FriendJoinMgrPage_beforeEntranceAnimations,
    (void*)FriendJoinMgrPage_afterEntranceAnimations,
    (void*)FriendJoinMgrPage_beforeExitAnimations,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)FriendJoinMgrPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_5EE0[] = {
    0,
    0,
    (void*)FriendRemovingPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)FriendRemovingPage_getNextPage,
    (void*)FriendRemovingPage_isHomeMenuWorking,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)FriendRemovingPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)FriendRemovingPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)FriendRemovingPage_beforeExitAnimations,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)FriendRemovingPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)FriendRemovingPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_5F44[] = {
    0,
    0,
    (void*)FriendRemovePage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)FriendRemovePage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)FriendDeletePage_init,
    (void*)onDispose__Q22UI4PageFv,
    (void*)FriendRemovePage_onActivate,
    (void*)FriendRemovePage_onDeactivate,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)FriendRemovePage_onResume,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)FriendRemovePage_GetRuntimeTypeInfo,
};

void* lbl_1_data_5FA8[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7EB0,
};

void* lbl_1_data_5FB4[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7DF0,
};

void* lbl_1_data_5FC0[] = {
    0,
    0,
    (void*)FriendInfoPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)FriendInfoPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)FriendSelectPage_init,
    (void*)onDispose__Q22UI4PageFv,
    (void*)FriendInfoPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)FriendInfoPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)FriendInfoPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_6024[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7EE0,
};

void* lbl_1_data_6030[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7E20,
};

void* lbl_1_data_603C[] = {
    0,
    0,
    (void*)JoinFriendButton_destroy_805D554C,
    (void*)init__Q22UI10PushButtonFv,
    (void*)update__Q22UI10PushButtonFv,
    (void*)draw__Q22UI15LayoutUIControlFi,
    (void*)initSelf__Q22UI9UIControlFv,
    (void*)JoinFriendButton_onUpdate,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf,
    (void*)onPlayAnimSound__Q22UI9UIControlFUlUl,
    (void*)JoinFriendButton_GetRuntimeTypeInfo,
    (void*)JoinFriendButton_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv,
    (void*)vf34__Q22UI9UIControlFv,
    (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
    (void*)onLoad__Q22UI10PushButtonFv,
    (void*)onSelect__Q22UI10PushButtonFUl,
    (void*)onDeselect__Q22UI10PushButtonFUl,
    (void*)onClick__Q22UI10PushButtonFUlUl,
};

void* lbl_1_data_6088[] = {
    0,
    0,
    (void*)FriendListPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)FriendListPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)FriendListPage_onInit,
    (void*)FriendListPage_onDispose,
    (void*)FriendListPage_onActivate,
    (void*)FriendListPage_onDeactivate,
    (void*)FriendListPage_beforeEntranceAnimations,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)FriendListPage_beforeExitAnimations,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)FriendListPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)FriendListPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_60EC[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7F10,
    0,
    0,
    0,
};

void* lbl_1_data_6104[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7E50,
    0,
    0,
    0,
};

void* lbl_1_data_611C[] = {
    0,
    0,
    (void*)FriendHandlers::TriggerPtmf_805D7E80,
    0,
    0,
    0,
};

void* lbl_1_data_6134[] = {
    0,
    0,
    (void*)FriendButton_destroy,
    (void*)init__Q22UI10PushButtonFv,
    (void*)update__Q22UI10PushButtonFv,
    (void*)draw__Q22UI15LayoutUIControlFi,
    (void*)FriendButton_initSelf,
    (void*)FriendButton_onUpdate,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf,
    (void*)onPlayAnimSound__Q22UI9UIControlFUlUl,
    (void*)FriendButton_GetRuntimeTypeInfo,
    (void*)FriendButton_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv,
    (void*)vf34__Q22UI9UIControlFv,
    (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
    (void*)onLoad__Q22UI10PushButtonFv,
    (void*)FriendButton_onSelect,
    (void*)FriendButton_onDeselect,
    (void*)onClick__Q22UI10PushButtonFUlUl,
};
}
} // namespace FriendTables

extern "C" {
extern RuntimeTypeInfo typeInfo__Q22UI10PushButton;
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo lbl_1_bss_4528(&typeInfo__Q22UI10PushButton);
RuntimeTypeInfo typeInfo__Q32UI5Pages10FriendList(&typeInfo__Q22UI4Page);
RuntimeTypeInfo lbl_1_bss_4530(&typeInfo__Q22UI10PushButton);
RuntimeTypeInfo lbl_1_bss_4534(&typeInfo__Q22UI4Page);
RuntimeTypeInfo lbl_1_bss_4538(&typeInfo__Q22UI4Page);
RuntimeTypeInfo lbl_1_bss_453C(&typeInfo__Q22UI4Page);
RuntimeTypeInfo lbl_1_bss_4540(&typeInfo__Q22UI4Page);
}
