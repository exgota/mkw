#include <ui/page/Menu/MenuBG.hpp>

#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/layout/ControlLoader.hpp>

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(MenuBG, Menu);

Page* MenuBG::getPageById(PageId id) {
  return dynamicCast<MenuBG>(dynamicCast<Menu>(getSection()->mPages[id]));
}

UIControl* MenuBG::createControl(u32 controlId) {
  LayoutUIControl* background = new LayoutUIControl;
  addControl(controlId, background, 0);

  ControlLoader loader(background);
  const char* animations[] = {"eAFLoop", "Loop", nullptr, nullptr};

  s32 section = getSectionId();
  if (SECTION_MSG_UNLOCK_ORANGE1 <= section &&
      section <= SECTION_MSG_UNLOCK_YELLOW) {
    loader.load("common", "MenuBG", "MenuBG", animations);
  } else {
    switch (mPageId) {
    case PAGE_MENU_BG:
      loader.load("bg", "MenuBG", "MenuBG", animations);
      break;
    case PAGE_OPTIONS_BG:
      loader.load("bg", "OptionBG", "OptionBG", animations);
      break;
    }
  }

  background->mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  return background;
}

void MenuBG::afterControlUpdate() {}

int MenuBG::getPlayerBitfield() const { return 0; }

int MenuBG::getActivePlayerBitfield() const { return 0x10; }

ManipulatorManager& MenuBG::getManipulatorManager() {
  return mManipulatorManager;
}

void MenuBG::beforeEntranceAnimations() { endState(); }

MenuBG::~MenuBG() {}

} // namespace Pages
} // namespace UI
