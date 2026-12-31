#define VEC2_DTOR_INLINE

#include <ui/ctrl/Menu/CtrlMenuCourse.hpp>

#include <stdio.h>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/ctrl/Menu/CtrlMenuCup.hpp>
#include <ui/page/Menu/CourseSelect.hpp>
#include <ui/page/Menu/CupSelect.hpp>
#include <ui/page/Other/GhostRankings.hpp>

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns the message with a cup's name.
extern "C" u32 GetCupNameMsgId(s32 cup);
//! Returns the message with a track's name.
extern "C" u32 getTrackBmgId(s32 courseId);
//! Returns the picture pane with a cup's icon.
extern "C" const char* GetCupIconPaneName(s32 cup);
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

static inline void setInaccessible(Pages::CourseSelect& page,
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

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCupSub, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCup, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCourse, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CourseButton, CtrlMenuMovieButton);

static inline s32 getSelectedCup() {
  return Pages::CupSelect::getPageById()->mClickedCupId;
}

//! Not among the known sections, which end at 0x94.
static const SectionId SECTION_A1 = (SectionId)0xa1;

static const s32 COURSES[8][4] = {
    {0x08, 0x01, 0x02, 0x04}, {0x00, 0x05, 0x06, 0x07},
    {0x09, 0x0f, 0x0b, 0x03}, {0x0e, 0x0a, 0x0c, 0x0d},
    {0x10, 0x14, 0x19, 0x1a}, {0x1b, 0x1f, 0x17, 0x12},
    {0x15, 0x1e, 0x1d, 0x11}, {0x18, 0x16, 0x13, 0x1c},
};

const char* CtrlMenuCourseSelectCupSub::getTypeName() const {
  return "CtrlMenuCourseSelectCupSub";
}

const char* CtrlMenuCourseSelectCup::getTypeName() const {
  return "CtrlMenuCourseSelectCup";
}

const char* CtrlMenuCourseSelectCourse::getTypeName() const {
  return "CtrlMenuCourseSelectCourse";
}

const char* CourseButton::getTypeName() const {
  return "CourseButton";
}

void CtrlMenuCourseSelectCup::load() {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCupNULL" : "CupSelectCupNULL_4";
  loader.load("control", "CupSelectNULL", variant, nullptr);
  initControlGroup(8);
  for (s32 i = 0; i < 8; i++) {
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
    iconLoader.load("control", "CourseSelectCup", name, groups);
    mCupIcons[i].setPicturePane("icon", GetCupIconPaneName(i));
    mCupIcons[i].setPicturePane("icon_light_01", GetCupIconPaneName(i));
    mCupIcons[i].setPicturePane("icon_light_02", GetCupIconPaneName(i));
  }
}

void CtrlMenuCourseSelectCup::initSelf() {
  s32 cup = Pages::CupSelect::getPageById()->mClickedCupId;
  for (s32 i = 0; i < 8; i++) {
    bool isSelected = i == cup;
    s32 icon = i;
    if (CtrlMenuCupSelectCup::isCupUnlocked(i)) {
      mCupIcons[i].setMessage(GetCupNameMsgId(i));
    } else {
      mCupIcons[i].resetMsg();
      icon = -1;
    }
    mCupIcons[i].setPicturePane("icon", GetCupIconPaneName(icon));
    mCupIcons[i].setPicturePane("icon_light_01", GetCupIconPaneName(icon));
    mCupIcons[i].setPicturePane("icon_light_02", GetCupIconPaneName(icon));
    playAnimation(mCupIcons[i], 0, 0);
    playAnimation(mCupIcons[i], 1, isSelected ? 0 : 1);
    playAnimation(mCupIcons[i], 2, isSelected ? 0 : 1);
    playAnimation(mCupIcons[i], 3, isSelected);
    mCupIcons[i].setRelativePosition(mAbsolutePosition);
    mCupIcons[i].mSelected = isSelected;
  }
}

void CtrlMenuCourseSelectCupSub::setRelativePosition(
    const Element& parentPosition) {
  EGG::Vector3f vertical =
      Vec3_scale(RKSystem_ey, parentPosition.trans.y);
  EGG::Vector3f horizontal =
      Vec3_scale(RKSystem_ex, parentPosition.trans.x);
  EGG::Vector3f position = Vec3_add(vertical, horizontal);
  mRelativePosition = position;
}

void CtrlMenuCourseSelectCupSub::initSelf() {
  mSelectFrame = 0.0f;
  mRootNull = mLayout.getPaneByName("root_null");
  mIsLeaving = false;
  mRootNull->SetTranslate(lbl_802A4100);
  mRootNull->SetAlpha(0xff);
  mRootNull->SetScale(nw4r::math::VEC2(1.0f, 1.0f));
}

void CtrlMenuCourseSelectCupSub::onUpdate() {
  f32 step = 20.0f;
  nw4r::lyt::Pane* pattern;
  if (!mIsLeaving && mSelectFrame <= 300.0f) {
    setInaccessible(*Pages::CourseSelect::getPageById(), true);
    mSelectFrame += step;
    if (mSelected) {
      mDrawPriority = 100.0f;
      EGG::Vector3f distance = VEC3_sub(mRelativePosition, getPosition(*this));
      EGG::Vector3f moved = Vec3_scale(distance, mSelectFrame / 300.0f);
      EGG::Vector3f depth = Vec3_scale(lbl_802A4148, 200.0f);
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
    setInaccessible(*Pages::CourseSelect::getPageById(), true);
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
      EGG::Vector3f depth = Vec3_scale(lbl_802A4148, 160.0f);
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
    setInaccessible(*Pages::CourseSelect::getPageById(), true);
    Pages::CourseSelect::getPageById()->loadPrevPageWithDelay(0.0f);
  } else {
    setInaccessible(*Pages::CourseSelect::getPageById(), false);
  }
}

void CtrlMenuCourseSelectCourse::load(u32 localPlayerBitfield, bool r8) {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCourseNULL" : "CupSelectCourseNULL_4";
  loader.load("control", "CupSelectNULL", variant, nullptr);
  initControlGroup(4);
  for (s32 i = 0; i < 4; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mCourseButtons[i]);
    mCourseButtons[i].load("button", "CourseSelectCourse", name,
                           localPlayerBitfield, r8, false);
    mCourseButtons[i].setOnClickHandler(mOnCourseButtonClickHandler, 0);
    mCourseButtons[i].setOnSelectHandler(mOnCourseButtonSelectkHandler);
    mCourseButtons[i].cropMovie("black_base", 0.25f * i, 0.25f * (i + 1), 0.0f,
                                1.0f);
  }
  mCourseButtons[0].selectInitial(0);
}

void CtrlMenuCourseSelectCourse::initSelf() {
  s32 cup = getSelectedCup();
  SectionMgr* sectionMgr = SectionMgr::sInstance;
  s32 lastCourse = sectionMgr->mSectionParams->mLastSelectedCourse;
  if (sectionMgr->mCurSection->mSectionId == SECTION_TIME_TRIAL_LEADERBOARDS ||
      sectionMgr->mCurSection->mSectionId == SECTION_A1) {
    Pages::RankingGraph* rankings =
        dynamicCast<Pages::RankingGraph>(
            sectionMgr->mCurSection->mPages[PAGE_COURSE_RANKING_GRAPH]);
    if (rankings != nullptr) {
      lastCourse = static_cast<CourseId>(rankings->mCourseId);
    }
  }
  for (s32 i = 0; i < 4; i++) {
    s32 course = COURSES[cup][i];
    mCourseButtons[i].setMessage(getTrackBmgId(course));
    mCourseButtons[i].mButtonId = course;
    if (lastCourse == course) {
      Pages::CourseSelect::getPageById()->selectButton(mCourseButtons[i]);
      onCourseButtonSelect(mCourseButtons[i], 0);
    }
  }
  s32 index = -1;
  for (s32 i = 0; i < 4; i++) {
    if (lastCourse == COURSES[cup][i]) {
      index = i;
    }
  }
  if (index != -1) {
    Pages::CourseSelect::getPageById()->selectButton(mCourseButtons[index]);
  } else {
    Pages::CourseSelect::getPageById()->selectButton(mCourseButtons[0]);
  }
}

void CtrlMenuCourseSelectCourse::onCourseButtonClick(PushButton& button,
        u32 hudSlotId) {
  Pages::CourseSelect::getPageById()->loadNextPage(*this, button, hudSlotId);
}

void CtrlMenuCourseSelectCourse::onCourseButtonSelect(PushButton& button,
        u32 hudSlotId) {
  Pages::CourseSelect::getPageById()
      ->updateBottomText(*this, button, hudSlotId);
  s32 index = -1;
  for (s32 i = 0; i < 4; i++) {
    if (&mCourseButtons[i] == &button) {
      index = i;
    }
  }
  for (s32 i = 0; i < 4; i++) {
    mCourseButtons[i].cropMovie(
        "black_base", 0.25f * index + 0.0625f * i,
        0.25f * index + 0.0625f * (i + 1), 0.0f, 1.0f);
  }
}

} // namespace UI
