#include <ui/ctrl/CtrlRace/CtrlRaceItemWindow.hpp>

#include <item/ItemManager.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartState.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

extern "C" EGG::Vector3f Vec3_scale(const EGG::Vector3f& vector, f32 scale);
extern "C" const EGG::Vector3f RKSystem_ex;

extern "C" const char* GetItemIconPaneName_80860AF0(s32 item, s32 count);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceItemWindow, LayoutUIControl);

enum { POP_DURATION = 8 };


static inline Item::ItemPlayer* getItemPlayer(u8 playerId) {
  return Item::ItemManager::spInstance->getPlayer(playerId);
}

static inline void setRotation(nw4r::lyt::Pane* pane,
                               const EGG::Vector3f& rotation) {
  pane->mRotate.x = rotation.x;
  pane->mRotate.y = rotation.y;
  pane->mRotate.z = rotation.z;
}

static inline void setTranslation(nw4r::lyt::Pane* pane,
                                  const EGG::Vector3f& translation) {
  pane->mTranslate.x = translation.x;
  pane->mTranslate.y = translation.y;
  pane->mTranslate.z = translation.z;
}

static f32 getRemaining(f32 progress) { return 1.0f - progress; }

template <typename T>
static inline T* findPane(const MainLayout& layout, const char* name) {
  nw4r::lyt::Pane* pane = layout.getPaneByName(name);
  if (pane == nullptr) {
    return nullptr;
  }
  return nw4r::ut::DynamicCast<T*>(pane);
}

const char* CtrlRaceItemWindow::getTypeName() const {
  // Only the constants of this unused code are left, first in .rodata
  0.0f;
  1.0f;

  return "CtrlRaceItemWindow";
}

void CtrlRaceItemWindow::init() {
  mPopFrame = 0;
  mItemCurr = findPane<nw4r::lyt::Picture>(mLayout, "item_curr");
  mItemNext = findPane<nw4r::lyt::Picture>(mLayout, "item_next");
  mHighlightCurr = findPane<nw4r::lyt::Picture>(mLayout, "hilight_curr");
  mHighlightNext = findPane<nw4r::lyt::Picture>(mLayout, "hilight_next");
  mItemCurrNull = findPane<nw4r::lyt::Pane>(mLayout, "item_curr_null");
  mItemNextNull = findPane<nw4r::lyt::Pane>(mLayout, "item_next_null");
  setRotation(mItemCurrNull, Vec3_scale(RKSystem_ex, 90.0f));
  setRotation(mItemNextNull, Vec3_scale(RKSystem_ex, 0.0f));
  mItem = Item::ITEM_NONE;
  hudSlotColorEnable("hilight_curr", true);
  hudSlotColorEnable("hilight_next", true);
  LayoutUIControl::init();
}

static inline bool hasNoItem(const Item::ItemPlayer* player) {
  bool isEmpty = false;
  if (!player->mRoulette.mState &&
      player->mInventory.mItem == Item::ITEM_NONE) {
    isEmpty = true;
  }
  return isEmpty;
}

bool CtrlRaceItemWindow::isInactive() {
  u8 playerId = getPlayerId();
  if (isPaused(getSection())) {
    return true;
  }
  if (Kart::KartObjectManager::spInstance->getObject(playerId)
          ->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN)) {
    return true;
  }
  const Item::ItemPlayer* player = getItemPlayer(playerId);
  bool isInactive = false;
  if (hasNoItem(player) && player->mRoulette.mActiveItem == Item::ITEM_NONE) {
    isInactive = true;
  }
  return isInactive;
}

bool CtrlRaceItemWindow::hasStarted() {
  u8 playerId = getPlayerId();
  if (System::RaceManager::spInstance->timer == 0) {
    return false;
  }
  const Item::ItemPlayer* player = getItemPlayer(playerId);
  if (player->mInventory.mItem != Item::ITEM_NONE) {
    return true;
  }
  if (player->mRoulette.mState != Item::ItemRoulette::STATE_IDLE) {
    return true;
  }
  return player->mRoulette.mActiveItem != Item::ITEM_NONE;
}

// The two constant colors are copied by halfwords here.
#pragma legacy_struct_alignment on
void CtrlRaceItemWindow::onUpdate() {
  updatePausePosition();
  u8 playerId = getPlayerId();
  if (getItemPlayer(playerId)->mRoulette.mState ==
      Item::ItemRoulette::STATE_IDLE) {
    animateItemIcon(mPopFrame++);

    s32 item = Item::ITEM_NONE;
    s32 count = 0;
    const Item::ItemPlayer* player = getItemPlayer(playerId);
    if (player->mInventory.mItem != Item::ITEM_NONE) {
      item = player->mInventory.mItem;
      count = player->mInventory.mCount;
      if (item == Item::ITEM_GOLDEN_MUSHROOM && player->mUsedKinoko) {
        mPopFrame = 0;
      }
    } else if (player->mRoulette.mActiveItem != Item::ITEM_NONE) {
      item = player->mRoulette.mActiveItem;
      count = 1;
    }

    if (item != Item::ITEM_NONE) {
      if (mItem != item || mItemCount != count) {
        const char* icon = GetItemIconPaneName_80860AF0(item, count);
        if (icon != nullptr) {
          mItemCurrNull->SetVisible(false);
          mItemNext->SetVisible(true);
          setPicturePane("item_next", icon);
          mPopFrame = 0;
        }
        mItem = item;
        mItemCount = count;
      }
    } else {
      mItem = Item::ITEM_NONE;
    }
    return;
  }

  f32 progress = getItemPlayer(playerId)->mRoulette.mProgress;
  u8 fade = getRemaining(progress) * 255.0f;
  GXColorS10 iconColor = {fade, fade, fade, fade};
  mItemNext->GetMaterial()->SetTevColor(0, iconColor);
  GXColorS10 currColor = {fade, fade, fade, 255};
  mItemCurr->GetMaterial()->SetTevColor(1, currColor);
  GXColorS10 highlightColor = {fade, fade, fade, 255};
  mHighlightCurr->GetMaterial()->SetTevColor(1, highlightColor);

  EGG::Vector3f currTranslation(
      0.0f, -20.0f * nw4r::math::SinDeg(90.0f * progress), 0.0f);
  setTranslation(mItemCurrNull, currTranslation);
  EGG::Vector3f currHidden = Vec3_scale(RKSystem_ex, 90.0f);
  EGG::Vector3f currRotation = Vec3_scale(currHidden, progress);
  setRotation(mItemCurrNull, currRotation);

  EGG::Vector3f nextTranslation(
      0.0f, 20.0f * nw4r::math::CosDeg(90.0f * progress), 0.0f);
  setTranslation(mItemNextNull, nextTranslation);
  EGG::Vector3f nextHidden = Vec3_scale(RKSystem_ex, 90.0f);
  EGG::Vector3f nextRotation = Vec3_scale(nextHidden, getRemaining(progress));
  setRotation(mItemNextNull, nextRotation);

  const char* icon = GetItemIconPaneName_80860AF0(
      getItemPlayer(playerId)->mRoulette.mCurrentItem, -1);
  if (icon != nullptr) {
    mItemCurr->SetVisible(true);
    mItemCurrNull->SetVisible(true);
    setPicturePane("item_curr", icon);
  }
  icon = GetItemIconPaneName_80860AF0(
      getItemPlayer(playerId)->mRoulette.mNextItem, -1);
  if (icon != nullptr) {
    mItemNext->SetScale(nw4r::math::VEC2(1.0f, 1.0f));
    mItemNext->SetVisible(true);
    mItemNextNull->SetVisible(true);
    setPicturePane("item_next", icon);
  }
}
#pragma legacy_struct_alignment off

void CtrlRaceItemWindow::load(const char* variant, u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  ControlLoader loader(this);
  loader.load("game_image", "item_window_new", variant, nullptr);
}

void CtrlRaceItemWindow::animateItemIcon(s32 frame) {
  if (frame <= POP_DURATION) {
    s32 square = POP_DURATION * POP_DURATION;
    f32 height =
        1.0 - 2.0 * frame * (frame - POP_DURATION) / (1.5f * square);
    f32 overshoot = height - 1.0f;
    f32 width = height + 0.5f * overshoot;
    nw4r::math::VEC2 scale(width, height);
    mItemNext->SetScale(scale);
    u8 brightness = 255.0f * (2.0f * overshoot);
    f32 alpha = 100.0f + 155.0f * overshoot;
    // Cleared by words, also when inlined in onUpdate
    union {
      GXColorS10 color;
      u32 words[2];
    } value = {{brightness, brightness, brightness, 0}};
    mItemNext->GetMaterial()->SetTevColor(0, value.color);
  }
}

} // namespace UI
