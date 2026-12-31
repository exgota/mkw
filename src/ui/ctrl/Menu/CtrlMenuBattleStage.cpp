#define VEC2_DTOR_INLINE

#include <ui/ctrl/Menu/CtrlMenuBattleStage.hpp>

#include <stdio.h>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/BattleCupSelect.hpp>
#include <ui/page/Menu/BattleStageSelect.hpp>

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns the message with a battle cup's name.
extern "C" u32 fn_1_323350(s32 cup);
//! Returns the message with an arena's name.
extern "C" u32 getArenaBmgId(s32 courseId);
//! Returns the picture pane with a battle cup's icon.
extern "C" const char* GetBattleCupIconPaneName(s32 cup);
extern "C" EGG::Vector2f Vec2_multiplyByScalar(const EGG::Vector2f& vector, f32 scale);
//! The zero vector and the unit vectors that the game itself defines.
extern "C" const EGG::Vector3f lbl_802A4100;
extern "C" const EGG::Vector3f RKSystem_ex;
extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" const EGG::Vector3f lbl_802A4148;
extern "C" EGG::Vector3f VEC3_sub(const EGG::Vector3f& a,
                                  const EGG::Vector3f& b);
extern "C" EGG::Vector3f Vec3_add(const EGG::Vector3f& a,
                                  const EGG::Vector3f& b);
extern "C" EGG::Vector3f Vec3_scale(const EGG::Vector3f& vector, f32 scale);

inline EGG::Vector2f::~Vector2f() {}

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

static inline void playAnimation(LayoutUIControl& control, u32 group,
                                 u32 animation) {
  control.mAnimator.getAnimationGroupById(group).playAnimationAtFrame(animation,
                                                                      0.0f);
}

static inline s32 getAnimation(LayoutUIControl& control, u32 group) {
  return control.mAnimator.getAnimationGroupById(group).mCurAnimation;
}

static inline const EGG::Vector3f& getPosition(const UIControl& control) {
  return static_cast<const EGG::Vector3f&>(control.mAbsolutePosition.trans);
}

static inline void setInaccessible(Pages::BattleStageSelect& page,
                                   bool inaccessible) {
  ManipulatorManager& manager = page.getManipulatorManager();
  manager.mInaccessible = inaccessible;
}

static inline nw4r::lyt::Pane* getPane(LayoutUIControl& control,
                                       const char* name) {
  return control.mLayout.getPaneByName(name);
}

static inline void setScale(nw4r::lyt::Pane* pane, const EGG::Vector2f& scale) {
  pane->SetScale(reinterpret_cast<const nw4r::math::VEC2&>(scale));
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBattleStageSelectCupSub, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBattleStageSelectCup, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBattleStageSelectStage, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(StageButton, CtrlMenuMovieButton);

static const s32 ARENAS[2][5] = {
    {0x21, 0x20, 0x23, 0x22, 0x24},
    {0x27, 0x28, 0x29, 0x25, 0x26},
};

//! The preview movies share one texture, three in a row.
static const s32 MOVIES_PER_ROW = 3;
static const f32 MOVIE_WIDTH = 1 / 3.0f;

static inline s32 getMovieColumn(s32 index) { return index % MOVIES_PER_ROW; }

static inline s32 getMovieRow(s32 index) { return index / MOVIES_PER_ROW; }

const char* CtrlMenuBattleStageSelectCupSub::getTypeName() const {
  return "CtrlMenuBattleStageSelectCupSub";
}

const char* CtrlMenuBattleStageSelectCup::getTypeName() const {
  return "CtrlMenuBattleStageSelectCup";
}

const char* CtrlMenuBattleStageSelectStage::getTypeName() const {
  return "CtrlMenuBattleStageSelectStage";
}

const char* StageButton::getTypeName() const {
  return "StageButton";
}

void CtrlMenuBattleStageSelectCup::load() {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCupNULL" : "CupSelectCupNULL_4";
  loader.load("control", "BattleCupSelectNULL", variant, nullptr);
  initControlGroup(2);
  for (s32 i = 0; i < 2; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mCupIcons[i]);
    ControlLoader iconLoader(&mCupIcons[i]);
    const char* groups[] = {
        "Loop",      "Loop",            nullptr,       "OK",
        "OK",        "OKStop",          nullptr,       "SelectIn",
        "SelectIn",  "SelectStop",      nullptr,       "Fuchi",
        "free",      "fuchi_on_to_off", "fuchi_off",   "fuchi_off_to_on",
        "select",    nullptr,           nullptr};
    iconLoader.load("control", "BattleStageSelectCup", name, groups);
    mCupIcons[i].setMessage(fn_1_323350(i));
    mCupIcons[i].setPicturePane("icon", GetBattleCupIconPaneName(i));
    mCupIcons[i].setPicturePane("icon_light_01", GetBattleCupIconPaneName(i));
    mCupIcons[i].setPicturePane("icon_light_02", GetBattleCupIconPaneName(i));
  }
}

void CtrlMenuBattleStageSelectCup::initSelf() {
  s32 cup = Pages::BattleCupSelect::getPageById()->mCurCupId;
  for (s32 i = 0; i < 2; i++) {
    bool isSelected = i == cup;
    playAnimation(mCupIcons[i], 0, 0);
    playAnimation(mCupIcons[i], 1, isSelected ? 0 : 1);
    playAnimation(mCupIcons[i], 2, isSelected ? 0 : 1);
    playAnimation(mCupIcons[i], 3, isSelected);
    mCupIcons[i].setRelativePosition(mAbsolutePosition);
    mCupIcons[i].mSelected = i == cup;
  }
}

void CtrlMenuBattleStageSelectCupSub::setRelativePosition(
    const Element& parentPosition) {
  EGG::Vector3f vertical =
      Vec3_scale(RKSystem_ey, parentPosition.trans.y);
  EGG::Vector3f horizontal =
      Vec3_scale(RKSystem_ex, parentPosition.trans.x);
  EGG::Vector3f position = Vec3_add(vertical, horizontal);
  mRelativePosition = position;
}

void CtrlMenuBattleStageSelectCupSub::initSelf() {
  mSelectFrame = 0.0f;
  mRootNull = mLayout.getPaneByName("root_null");
  mIsLeaving = false;
  mRootNull->SetTranslate(lbl_802A4100);
  mRootNull->SetAlpha(0xff);
  mRootNull->SetScale(nw4r::math::VEC2(1.0f, 1.0f));
}

void CtrlMenuBattleStageSelectCupSub::onUpdate() {
  f32 step = 20.0f;
  nw4r::lyt::Pane* pattern;
  if (!mIsLeaving && mSelectFrame <= 300.0f) {
    setInaccessible(*Pages::BattleStageSelect::getPageById(), true);
    mSelectFrame += step;
    if (mSelected) {
      mDrawPriority = 100.0f;
      EGG::Vector3f distance = VEC3_sub(mRelativePosition, getPosition(*this));
      EGG::Vector3f moved = Vec3_scale(distance, mSelectFrame / 300.0f);
      EGG::Vector3f depth = Vec3_scale(lbl_802A4148, 100.0f);
      EGG::Vector3f position = Vec3_add(moved, depth);
      mRootNull->SetTranslate(position);
      setScale(mRootNull, Vec2_multiplyByScalar(EGG::Vector2f(1.0f, 1.0f),
                                     (300.0f + mSelectFrame / 2.0f) / 300.0f));
      getPane(*this, "color_base")->SetAlpha(100);
      pattern = getPane(*this, "fuchi_pattern");
      pattern->SetAlpha(200);
      GXColorS10 first;
      GXColorS10 second;
      getHudSlotColor(0, first, second);
      pattern->GetMaterial()->SetTevColor(0, first);
      pattern->GetMaterial()->SetTevColor(1, second);
    } else {
      mDrawPriority = 0.0f;
      s32 alpha = 300.0f - mSelectFrame;
      if (alpha < 0) {
        alpha = 0;
      }
      if (alpha > 0xff) {
        alpha = 0xff;
      }
      mRootNull->SetAlpha(alpha);
      getPane(*this, "color_base")->SetAlpha(100 / 255.0f * alpha);
      pattern = getPane(*this, "fuchi_pattern");
      pattern->SetAlpha(200 / 255.0f * alpha);
      GXColorS10 first;
      GXColorS10 second;
      getHudSlotColor(0, first, second);
      pattern->GetMaterial()->SetTevColor(0, first);
      pattern->GetMaterial()->SetTevColor(1, second);
    }
  } else if (mIsLeaving && 0.0f < mSelectFrame) {
    setInaccessible(*Pages::BattleStageSelect::getPageById(), true);
    mSelectFrame -= step;
    if (mSelectFrame < 0.0f) {
      mSelectFrame = 0.0f;
    }
    if (mSelected) {
      mDrawPriority = 100.0f;
      if (getAnimation(*this, 3) == 2) {
        playAnimation(*this, 1, 1);
        playAnimation(*this, 2, 0);
        playAnimation(*this, 3, 3);
      }
      EGG::Vector3f distance = VEC3_sub(mRelativePosition, getPosition(*this));
      EGG::Vector3f moved = Vec3_scale(distance, mSelectFrame / 300.0f);
      EGG::Vector3f depth = Vec3_scale(lbl_802A4148, 100.0f);
      EGG::Vector3f position = Vec3_add(moved, depth);
      mRootNull->SetTranslate(position);
      setScale(mRootNull, Vec2_multiplyByScalar(EGG::Vector2f(1.0f, 1.0f),
                                     (300.0f + mSelectFrame / 2.0f) / 300.0f));
      getPane(*this, "color_base")->SetAlpha(100);
      pattern = getPane(*this, "fuchi_pattern");
      pattern->SetAlpha(200);
      GXColorS10 first;
      GXColorS10 second;
      getHudSlotColor(0, first, second);
      pattern->GetMaterial()->SetTevColor(0, first);
      pattern->GetMaterial()->SetTevColor(1, second);
    } else {
      mDrawPriority = 0.0f;
      s32 alpha = 300.0f - mSelectFrame;
      if (alpha < 0) {
        alpha = 0;
      }
      if (alpha > 0xff) {
        alpha = 0xff;
      }
      mRootNull->SetAlpha(alpha);
      getPane(*this, "color_base")->SetAlpha(100 / 255.0f * alpha);
      pattern = getPane(*this, "fuchi_pattern");
      pattern->SetAlpha(200 / 255.0f * alpha);
      GXColorS10 first;
      GXColorS10 second;
      getHudSlotColor(0, first, second);
      pattern->GetMaterial()->SetTevColor(0, first);
      pattern->GetMaterial()->SetTevColor(1, second);
    }
  } else if (mIsLeaving) {
    setInaccessible(*Pages::BattleStageSelect::getPageById(), true);
    Pages::BattleStageSelect::getPageById()->loadPrevPageWithDelay(0.0f);
  } else {
    setInaccessible(*Pages::BattleStageSelect::getPageById(), false);
  }
}

void CtrlMenuBattleStageSelectStage::load(u32 localPlayerBitfield, bool r8) {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCourseNULL" : "CupSelectCourseNULL_4";
  loader.load("control", "BattleCupSelectNULL", variant, nullptr);
  initControlGroup(5);
  for (s32 i = 0; i < 5; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mStageButtons[i]);
    const char* groups[] = {"Waku",     "waku_on", "waku_on_to_off",
                            "waku_off", nullptr,   nullptr};
    mStageButtons[i].loadWithAnims(groups, "button", "BattleStageSelectStage",
                                   name, localPlayerBitfield, r8);
    mStageButtons[i].setOnClickHandler(mOnStageButtonClickHandler, 0);
    mStageButtons[i].setOnSelectHandler(mOnStageButtonSelectHandler);
  }
  mStageButtons[0].selectInitial(0);
}

void CtrlMenuBattleStageSelectStage::initSelf() {
  s32 cup = Pages::BattleCupSelect::getPageById()->mCurCupId;
  s32 lastArena = getSectionParams()->mLastSelectedArena;
  for (s32 i = 0; i < 5; i++) {
    s32 arena = ARENAS[cup][i];
    mStageButtons[i].setMessage(getArenaBmgId(arena));
    mStageButtons[i].mButtonId = arena;
    playAnimation(mStageButtons[i], 4, 0);
    if (lastArena == arena) {
      Pages::BattleStageSelect::getPageById()->selectButton(mStageButtons[i]);
      onStageButtonSelect(mStageButtons[i], 0);
    }
  }
  s32 index = -1;
  for (s32 i = 0; i < 5; i++) {
    if (lastArena == ARENAS[cup][i]) {
      index = i;
    }
  }
  if (index != -1) {
    for (s32 i = 0; i < 5; i++) {
      s32 column = getMovieColumn(index);
      mStageButtons[i].cropMovie(
          "black_base", MOVIE_WIDTH * (column + 0.2 * i),
          MOVIE_WIDTH * (column + 0.2f * (i + 1)), 0.5f * getMovieRow(index),
          0.5f * (getMovieRow(index) + 1));
    }
  }
}

void CtrlMenuBattleStageSelectStage::onStageButtonClick(PushButton& button,
        u32 hudSlotId) {
  Pages::BattleStageSelect::getPageById()
      ->loadNextPage(*this, button, hudSlotId);
}

void CtrlMenuBattleStageSelectStage::onStageButtonSelect(PushButton& button,
        u32 hudSlotId) {
  Pages::BattleStageSelect::getPageById()
      ->updateBottomText(*this, button, hudSlotId);
  s32 index = -1;
  for (s32 i = 0; i < 5; i++) {
    if (&mStageButtons[i] == &button) {
      index = i;
    }
  }
  for (s32 i = 0; i < 5; i++) {
    s32 column = getMovieColumn(index);
    mStageButtons[i].cropMovie(
        "black_base", MOVIE_WIDTH * (column + 0.2 * i),
        MOVIE_WIDTH * (column + 0.2f * (i + 1)), 0.5f * getMovieRow(index),
        0.5f * (getMovieRow(index) + 1));
  }
}

} // namespace UI
