#include <ui/ctrl/Menu/CtrlMenuTeamConfirmTeam.hpp>

#include <stdio.h>
#include <system/RaceConfig.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/text/Text.hpp>

//! Returns the number of players in the menu's scenario.
extern "C" u8 GetActiveRacedataPlayers();
//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns the message with a character's name.
extern "C" u32 fn_1_3233C0(s32 characterId, BOOL isShort);
extern "C" const char* getCharacterPane(s32 characterId);
extern "C" BOOL isMii(s32 characterId);

namespace UI {

// The file also holds unused copies of the course select controls. The linker
// dropped their functions, but their names and type infos are still there.
namespace Unused {

struct CtrlMenuCourseSelectCupSub {
  NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCupSub);
};
struct CtrlMenuCourseSelectCup {
  NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCup);
};
struct CtrlMenuCourseSelectCourse {
  NW4R_UT_RTTI_DECL(CtrlMenuCourseSelectCourse);
};

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCupSub, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCup, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCourseSelectCourse, LayoutUIControl);

} // namespace Unused

extern "C" {
__declspec(weak) const char* getTypeName__Q22UI26CtrlMenuCourseSelectCupSubCFv() {
  return "CtrlMenuCourseSelectCupSub";
}
__declspec(weak) const char* getTypeName__Q22UI23CtrlMenuCourseSelectCupCFv() {
  return "CtrlMenuCourseSelectCup";
}
__declspec(weak) const char* getTypeName__Q22UI26CtrlMenuCourseSelectCourseCFv() {
  return "CtrlMenuCourseSelectCourse";
}
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuTeamConfirmTeam, LayoutUIControl);

const char* CtrlMenuTeamConfirmTeam::getTypeName() const {
  return "CtrlMenuTeamConfirmTeam";
}

void CtrlMenuTeamConfirmTeam::load(s32 team) {
  mTeam = team;
  char variant[0x14];
  snprintf(variant, sizeof(variant), "TeamConfirmNULL%d", team);
  ControlLoader loader(this);
  loader.load("control", "TeamConfirmNULL", variant, nullptr);
  initControlGroup(6);
  for (s32 i = 0; i < 6; i++) {
    snprintf(variant, sizeof(variant), "BlueRed%d", i);
    addControl(i, &mPlayerElements[i]);
    ControlLoader playerLoader(&mPlayerElements[i]);
    const char* groups[] = {"Loop", "Loop", nullptr,
                            "Select", "SelectOn", "SelectOff", nullptr,
                            "Select2", "Select2On", "Select2Off", nullptr,
                            nullptr};
    playerLoader.load("control", "TeamConfirmBlueRed", variant, groups);
    switch (mTeam) {
    case System::BATTLE_TEAM_RED:
      mPlayerElements[i].setPaneVisibility("blue_null", false);
      break;
    case System::BATTLE_TEAM_BLUE:
      mPlayerElements[i].setPaneVisibility("red_null", false);
      break;
    }
  }
}

static inline void playAnimation(LayoutUIControl* control, u32 groupId,
                                 s32 animId, f32 frame) {
  control->mAnimator.getAnimationGroupById(groupId).playAnimationAtFrame(
      animId, frame);
}

static inline u8 toPlayerId(s32 index) {
  u8 playerId = index;
  return playerId;
}

void CtrlMenuTeamConfirmTeam::initSelf() {
  s32 playerCount = GetActiveRacedataPlayers();
  for (s32 i = 0; i < 6; i++) {
    mPlayerElements[i].mIsHidden = true;
    LayoutUIControl* element = &mPlayerElements[i];
    playAnimation(element, 0, 0, 0.0f);
    playAnimation(element, 1, 0, 0.0f);
    playAnimation(element, 2, 0, 0.0f);
  }
  if (mParentGroup->getPage()->mCurrentState <= 1) {
    return;
  }

  s32 elementId = 0;
  for (s32 i = 0; toPlayerId(i) < playerCount; i++) {
    const System::BattleTeam team =
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[toPlayerId(i)].mTeam;
    if (mTeam != team) {
      continue;
    }
    LayoutUIControl* element = &mPlayerElements[elementId];
    s32 characterId =
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[toPlayerId(i)].mCharacterId;
    if (isMii(characterId)) {
      element->setMiiPane("chara_icon", getSectionParams()->mPlayerMiis, toPlayerId(i), 2);
      element->setMiiPane("chara_icon_sha", getSectionParams()->mPlayerMiis, toPlayerId(i),
                          2);
      Text::Info info;
      info.mMiis[0] = getSectionParams()->mPlayerMiis.getMii(toPlayerId(i));
      element->setTextBoxMessage("mii_name", 0x251d, &info);
    } else {
      element->setTextBoxMessage("mii_name", fn_1_3233C0(characterId, true),
                                 nullptr);
      const char* picture = getCharacterPane(characterId);
      element->setPicturePane("chara_icon", picture);
      element->setPicturePane("chara_icon_sha", picture);
    }
    if (getSectionId() == SECTION_SINGLE_P_FROM_MENU && toPlayerId(i) == 0) {
      Text::Info info;
      info.mMiis[0] = getSectionParams()->mPlayerMiis.getMii(toPlayerId(i));
      element->setTextBoxMessage("mii_name", 0x251d, &info);
    }
    mPlayerElements[elementId].mIsHidden = false;
    playAnimation(element, 0, 0, 0.0f);
    playAnimation(element, 1, toPlayerId(i) >= GetLocalPlayerCount(), 0.0f);
    playAnimation(element, 2, toPlayerId(i) >= GetLocalPlayerCount(), 0.0f);
    element->setPaneVisibility("Null_00", false);
    elementId++;
  }
}

} // namespace UI
