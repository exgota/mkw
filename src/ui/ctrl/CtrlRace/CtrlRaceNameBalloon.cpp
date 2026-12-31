#define EGG_VECTOR3F_DESTRUCTOR
#define NW4R_UT_COLOR_NO_DESTRUCTOR
#include <ui/ctrl/CtrlRace/CtrlRaceNameBalloon.hpp>

#include <camera/CameraManager.hpp>
#include <geo/obj/Object.hpp>
#include <item/ItemId.hpp>
#include <item/ItemObjKouraTogezo.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartState.hpp>
#include <float.h>
#include <math.h>
#include <system/GameScreen.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

#ifndef FLT_MAX
#define FLT_MAX 3.4028234663852886e+38f
#endif

extern "C" int snprintf(char* str, size_t n, const char* format, ...);
extern "C" u32 fn_1_3233C0(s32 characterId, BOOL isShort);
extern "C" const char* getCharacterPane(s32 characterId);
extern "C" const char* GetItemIconPaneName_80860AF0(s32 itemId, s32 count);
extern "C" u32 getCurrentID__Q22UI10SectionPadCFUl(void* padManager, u32 hudSlotId);
extern "C" u16 GetFrameSize__Q34nw4r3lyt13AnimTransformCFv(const nw4r::lyt::AnimTransform* animation);
extern "C" EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& vector);
extern "C" EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
extern "C" EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
extern "C" EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& vector, f32 scale);
//! Which player a spiny or a red shell chases, or 12
extern "C" u8 getTargetPlayerIdx__Q24Item15ItemObjKouraRedCFv(const Item::ItemObj* item);

//! Course objects that show up on the map
struct MapObjectList {
  s32 getCount() const { return count; }
  Object* getObject(u32 idx) const { return objects[idx]; }

  s32 count;
  Object* objects[0x100];
};
extern "C" MapObjectList* spInstance__16MapObjectMarkers;

struct Hanachan : Object {
  u8 _ac[0x124 - 0xac];
  s32 mState; // 0x124
};

struct MapObjManagerFlags {
  u8 _00[0x60];
  bool mHasHanachan;
};
extern "C" MapObjManagerFlags* spInstance__13MapObjManager;

//! Beeps when an item comes close from behind
struct ItemWarning;
struct ItemWarningMgr;
extern "C" ItemWarningMgr* lbl_1_bss_4C40;
extern "C" ItemWarning* AudioItemWarningMgr_getItemWarning(ItemWarningMgr* manager, u8 hudSlotId);
extern "C" void AudioItemWarningMgr_playUntargetedWarning(ItemWarning* warning, f32 position, f32 volume);

//! The race page, which knows how far the end of the race has got
struct RaceEndState {
  enum State { STATE_0, STATE_1, STATE_2 };

  State getState() const { return state; }

  u8 _00[0x8];
  State state;
};
struct RacePage {
  bool isRaceEnding() const {
    return endState != nullptr &&
           (s32)endState->getState() >= RaceEndState::STATE_2;
  }

  u8 _00[0x7c];
  RaceEndState* endState;
};
extern "C" RacePage* sInstance__Q32UI5Pages7RaceHUD;

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

//! Balloons float above their player.
static EGG::Vector3f sPlayerOffset(0.0f, 120.0f, 0.0f);

} // namespace UI

inline EGG::Vector3f::~Vector3f() {}

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceNameBalloon, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceItemBalloon, LayoutUIControl);

//! No name balloons this early in the race
static u32 sFirstFrame = 420;
static f32 sMaxDistance = 7500.0f;
static f32 sMaxDistanceBehind = 7500.0f;

enum { GROUP_FADE, GROUP_COLOR };
enum { FADE_HIDDEN, FADE_IN, FADE_SHOWN, FADE_OUT };

enum {
  MESSAGE_PLAYER_NAME = 0x251d,
  MESSAGE_WHEEL = 0x25f2
};

enum { FIRST_MII_CHARACTER = 24 };

//! These two still have other names in KartState.hpp.
enum { KART_FLAG_STAR = 63, KART_FLAG_THUNDER_CLOUD = 93 };

enum {
  OBJECT_BOWSER_CHAIN_CHOMP = 0xf2,
  OBJECT_HANACHAN = 0x1a9
};

static inline bool isMirrored(const System::RaceConfig* raceConfig) {
  return (raceConfig->mRaceScenario.mSettings.mModeFlags &
          System::RaceConfig::Settings::MODE_FLAG_MIRROR) != 0;
}

static inline bool isLookingBack(u8 hudSlotId) {
  return CameraManager::spInstance->mSortedCameras[hudSlotId]->isLookingBack();
}

static inline GameScreen* getScreen(s32 hudSlotId) {
  return lbl_1_bss_4188.getScreen(hudSlotId);
}

static inline bool isDisconnected(u8 playerId) {
  return (System::RaceManager::spInstance->players[playerId]->flags &
          System::DISCONNECTED) != 0;
}

static inline f32 getScreenWidth() {
  return getSection()->mPointerTranslationBoxSize.x;
}

static inline s8 getHudPlayerId(u8 hudSlotId) {
  return getRaceConfig()->getHudPlayerId(hudSlotId);
}

static inline Kart::KartState* getKartState(s32 playerId) {
  return Kart::KartObjectManager::spInstance->getObject(playerId)->kartState();
}

static inline bool isRespawning(s32 playerId) {
  return getKartState(playerId)->on(Kart::KART_FLAG_BEFORE_RESPAWN);
}

//! The part of an animation that is still to come
static inline f32 getRemainder(const AnimationGroup& group) {
  return 1.0f - group.mCurFrame /
                    GetFrameSize__Q34nw4r3lyt13AnimTransformCFv(
                        group.mAnimations[group.mCurAnimation].mTransform);
}

const char* CtrlRaceNameBalloon::getTypeName() const {
  0.0f;
  1.0f;

  return "CtrlRaceNameBalloon";
}

void CtrlRaceNameBalloon::load(u8 hudCount, u8 hudSlotId,
                               RaceBalloons* balloons) {
  mBalloons = balloons;
  mHudSlotId = hudSlotId;
  mHudCount = hudCount;
  mIsOnline = getRaceConfig()->mRaceScenario.mSettings.mGameMode >=
              System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS;
  ControlLoader loader(this);
  char variant[20];
  snprintf(variant, sizeof(variant), "balloon_%d_%d",
           hudCount == 3 ? 4 : hudCount, hudSlotId);
  const char* groups[] = {
      "eFade",      "alpha_0",        "fade_in",         "alpha_255",
      "fade_out",   nullptr,          "eTextColor",      "text_color_red",
      "text_color_blue", "text_color_white", nullptr,    nullptr};
  loader.load("game_image", "balloon", variant, groups);
  playAnimation(GROUP_FADE, FADE_HIDDEN);
  playAnimation(GROUP_COLOR, 2);
  if (isBattle(getRaceConfig())) {
    sMaxDistance = 75000.0f;
  }
}

void CtrlRaceNameBalloon::initSelf() {
  mPane = getPaneByName("chara_name_null");
  mLine = getPaneByName("line");
  switch (getRaceConfig()->mRaceScenario.getHudCount()) {
  case 1:
    mPane->SetScale(nw4r::math::VEC2(1.0f, 1.0f));
    break;
  case 2:
    mPane->SetScale(nw4r::math::VEC2(0.9f, 0.9f));
    break;
  case 3:
  case 4:
    mPane->SetScale(nw4r::math::VEC2(0.7f, 0.7f));
    break;
  }
  hide();
}

static inline const System::RaceConfig::Player&
getPlayer(const System::RaceConfig* raceConfig, u8 playerId) {
  return raceConfig->mRaceScenario.mPlayers[playerId];
}

static inline s32 getCharacterId(const System::RaceConfig::Player& player) {
  return player.mCharacterId;
}

#pragma legacy_struct_alignment on // copies the colors byte by byte
void CtrlRaceNameBalloon::updateInfo(u8 playerId) {
  if (mPlayerId == playerId) {
    return;
  }
  mPlayerId = playerId;

  if (isTeamMode(getRaceConfig())) {
    switch (getRaceConfig()->mRaceScenario.mPlayers[playerId].mTeam) {
    case System::BATTLE_TEAM_RED:
      playAnimation(GROUP_COLOR, 0);
      break;
    case System::BATTLE_TEAM_BLUE:
      playAnimation(GROUP_COLOR, 1);
      break;
    }
  } else {
    playAnimation(GROUP_COLOR, 2);
  }

  static const GXColor RED_TEAM = {0xe6, 0x14, 0x14, 0xff};
  static const GXColor BLUE_TEAM = {0x00, 0x78, 0xdc, 0xff};
  static const GXColor JAPAN = {0xff, 0x00, 0x00, 0xff};
  static const GXColor AMERICA = {0x00, 0x00, 0xff, 0xff};
  static const GXColor EUROPE = {0x00, 0xff, 0x00, 0xff};
  static const GXColor AUSTRALIA = {0xff, 0xff, 0x00, 0xff};
  static const GXColor KOREA = {0xff, 0x00, 0xff, 0xff};
  static const GXColor BLACK = {0x00, 0x00, 0x00, 0xff};
  static const GXColor WHITE = {0xff, 0xff, 0xff, 0xff};
  GXColor color = WHITE;
  if (isTeamMode(getRaceConfig())) {
    switch (getRaceConfig()->mRaceScenario.mPlayers[playerId].mTeam) {
    case System::BATTLE_TEAM_RED: {
      GXColor lineColor = RED_TEAM;
      color = lineColor;
      break;
    }
    case System::BATTLE_TEAM_BLUE: {
      GXColor lineColor = BLUE_TEAM;
      color = lineColor;
      break;
    }
    }
  } else if (isOnline(getRaceConfig())) {
    switch ((s32)getSectionParams()->mOnlineParams.mRegionId[playerId]) {
    case 0: {
      GXColor lineColor = JAPAN;
      color = lineColor;
      break;
    }
    case 1: {
      GXColor lineColor = AMERICA;
      color = lineColor;
      break;
    }
    case 2: {
      GXColor lineColor = EUROPE;
      color = lineColor;
      break;
    }
    case 3: {
      GXColor lineColor = AUSTRALIA;
      color = lineColor;
      break;
    }
    case 5: {
      GXColor lineColor = KOREA;
      color = lineColor;
      break;
    }
    }
  } else if (getRaceConfig()->mRaceScenario.mPlayers[playerId].mPlayerType ==
             System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    GXColorS10 first;
    GXColorS10 second;
    getHudSlotColor(playerId, first, second);
    GXColor average = BLACK;
    // The original stores the four channels strictly in this order.
    volatile GXColor& channels = average;
    channels.a = average.a;
    channels.r = (first.r + second.r) * 0.5f;
    channels.g = (first.g + second.g) * 0.5f;
    channels.b = (first.b + second.b) * 0.5f;
    color = average;
  }
  for (u32 i = 0; i < 4; i++) {
    mLine->SetVtxColor(i, color);
  }

  const s32 playerType =
      getRaceConfig()->mRaceScenario.mPlayers[playerId].mPlayerType;
  if (System::RaceConfig::Player::TYPE_GHOST <= playerType &&
          playerType <= System::RaceConfig::Player::TYPE_REAL_ONLINE ||
      playerType == System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    setPaneVisibility("chara", true);
    s32 characterId = getCharacterId(
        getRaceConfig()->mRaceScenario.mPlayers[playerId]);
    if (mIsOnline || (s32)getSectionParams()->mLocalPlayerCount <= 1 ||
        characterId >= FIRST_MII_CHARACTER) {
      MiiGroup& miis = getSectionParams()->mPlayerMiis;
      if (playerId < (s32)miis.mMiiCount) {
        setMiiPane("chara", miis, playerId, 2);
        Text::Info info;
        info.mMiis[0] = miis.getMii(playerId);
        setTextBoxMessage("chara_name", MESSAGE_PLAYER_NAME, &info);
      }
    } else {
      setPicturePane("chara", getCharacterPane(characterId));
      setTextBoxMessage("chara_name", fn_1_3233C0(characterId, true));
    }
    if (isOnline(getRaceConfig())) {
      setTextBoxMessage("handle_text",
                        getSectionParams()->mOnlineParams.mRankBMG[playerId]);
      return;
    }
    const System::RaceConfig::Player& player =
        getPlayer(getRaceConfig(), playerId);
    if (player.mPlayerType == System::RaceConfig::Player::TYPE_GHOST &&
        player.mControllerId == WHEEL) {
      setTextBoxMessage("handle_text", MESSAGE_WHEEL);
    } else if (player.mPlayerType ==
                   System::RaceConfig::Player::TYPE_REAL_LOCAL &&
               SectionPad::getType(getCurrentID__Q22UI10SectionPadCFUl(&SectionMgr::sInstance->pad,
                                                 playerId)) == WHEEL) {
      setTextBoxMessage("handle_text", MESSAGE_WHEEL);
    } else {
      resetTextBoxMessage("handle_text");
    }
  } else {
    setTextBoxMessage(
        "chara_name",
        fn_1_3233C0(getCharacterId(getPlayer(getRaceConfig(), playerId)), true));
    setPaneVisibility("chara", false);
    resetTextBoxMessage("handle_text");
  }
}
#pragma legacy_struct_alignment reset

void CtrlRaceNameBalloon::onUpdate() {
  if (getRaceConfig()->mRaceScenario.mSettings.getGameMode() ==
          System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX ||
      getRaceConfig()->mRaceScenario.mSettings.getCameraMode() ==
          System::RaceConfig::Settings::CAMERA_MODE_REPLAY) {
    mIsHidden = true;
    return;
  }
  if (isPaused(getSection()) || sInstance__Q32UI5Pages7RaceHUD->isRaceEnding()) {
    fadeOut();
    return;
  }
  s32 state = mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation;
  if (mBalloons == nullptr) {
    return;
  }
  switch (state) {
  case FADE_IN:
  case FADE_SHOWN:
  case FADE_OUT:
    if (mBalloons->findPlayer(mPlayerId) == -1 || hasPlayerFinished(mPlayerId) ||
        isDisconnected(mPlayerId) ||
        isRespawning(mPlayerId)) {
      fadeOut();
    } else {
      fadeIn();
    }
    updatePosition(mPlayerId);
    break;
  case FADE_HIDDEN: {
    s32 playerId = mBalloons->takeNewPlayer();
    if (playerId != -1) {
      updateInfo(playerId);
      fadeIn();
      updatePosition(playerId);
    }
    break;
  }
  }
}

void CtrlRaceNameBalloon::fadeOut() {
  mIsHidden = false;
  switch ((s32)mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation) {
  case FADE_SHOWN:
    playAnimation(GROUP_FADE, FADE_OUT);
    break;
  case FADE_IN: {
    f32 start = getRemainder(mAnimator.getAnimationGroupById(GROUP_FADE));
    mAnimator.getAnimationGroupById(GROUP_FADE)
        .playAnimationAtPercent(FADE_OUT, start);
    break;
  }
  case FADE_HIDDEN:
    hide();
    break;
  }
}

void CtrlRaceNameBalloon::hide() {
  mIsHidden = true;
  playAnimation(GROUP_FADE, FADE_HIDDEN);
  releasePlayer();
}

void CtrlRaceNameBalloon::fadeIn() {
  mIsHidden = false;
  switch ((s32)mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation) {
  case FADE_HIDDEN:
    playAnimation(GROUP_FADE, FADE_IN);
    break;
  case FADE_OUT: {
    f32 start = getRemainder(mAnimator.getAnimationGroupById(GROUP_FADE));
    mAnimator.getAnimationGroupById(GROUP_FADE)
        .playAnimationAtPercent(FADE_IN, start);
    break;
  }
  }
}

static inline bool isNan(f32 value) { return __fpclassifyf(value) == 1; }

void CtrlRaceNameBalloon::updatePosition(u8 playerId) {
  GameScreen_setAndLoadProjection(getScreen(mHudSlotId), 1, 0);
  EGG::Vector3f position = mBalloons->getPosition(playerId);
  EGG::Vector3f screenPosition;
  thunk_unk_80227e18(getScreen(mHudSlotId), &screenPosition, position);
  if (isNan(screenPosition.x)) {
    screenPosition.x = 0.0f;
  }
  if (isNan(screenPosition.y)) {
    screenPosition.y = 0.0f;
  }
  if (isNan(screenPosition.z)) {
    screenPosition.z = 0.0f;
  }
  screenPosition.z = -100.0f + 100.0f * position.z / sMaxDistance;
  mDrawPriority = screenPosition.z;
  if (isMirrored(getRaceConfig())) {
    screenPosition.x = -screenPosition.x;
  }
  mPane->mTranslate = screenPosition;
  if (0.0f < position.z) {
    hide();
  }
}

static inline BOOL isInSection(SectionId sectionId) {
  return getSectionId() == sectionId;
}

static inline const System::RaceConfig::Player& getPlayer(u8 playerId) {
  return getRaceConfig()->mRaceScenario.mPlayers[playerId];
}

static inline System::BattleTeam getPlayerTeam(u8 playerId) {
  const System::RaceConfig::Player& player = getPlayer(playerId);
  return player.mTeam;
}

static inline bool isRedPlayer(u8 playerId) {
  return getPlayerTeam(playerId) == System::BATTLE_TEAM_RED;
}

void RaceBalloons::update() {
  mDangerousPlayerId = -1;
  if (!System::RaceManager::spInstance->isAtLeastStage(System::RACE) &&
      System::RaceManager::spInstance->getCountdown() > 180) {
    mPlayerIds[0] = getRaceConfig()->getHudPlayerId(mHudSlotId);
    for (s32 i = 1; i < mNameCount; i++) {
      mIsShown[i] = false;
      mPlayerIds[i] = -1;
    }
    return;
  }
  if (!System::RaceManager::spInstance->isAtLeastStage(System::RACE)) {
    for (s32 i = 0; i < mNameCount; i++) {
      mIsShown[i] = false;
      mPlayerIds[i] = -1;
    }
    return;
  }
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE) &&
          System::RaceManager::spInstance->timer < sFirstFrame ||
      System::RaceManager::spInstance->isAtLeastStage(
          (System::RaceStage)4)) {
    for (s32 i = 0; i < mNameCount; i++) {
      mIsShown[i] = false;
      mPlayerIds[i] = -1;
    }
    return;
  }

  const u8 playerCount = getRaceConfig()->mRaceScenario.mPlayerCount;
  GameScreen_setAndLoadProjection(getScreen(mHudSlotId), 1, 0);
  f32 smallestDistance = FLT_MAX;
  for (u8 i = 0; i < playerCount; i++) {
    if (!isInSection(SECTION_P1_WIFI_VS_LIVEVIEW) &&
            !isInSection(SECTION_P2_WIFI_VS_LIVEVIEW) &&
            !isInSection(SECTION_P1_WIFI_BT_LIVEVIEW) &&
            !isInSection(SECTION_P2_WIFI_BT_LIVEVIEW) &&
            !isInSection(SECTION_WATCH_GHOST_FROM_MENU) &&
            !isInSection(SECTION_WATCH_GHOST_FROM_CHANNEL) &&
            !isInSection(SECTION_WATCH_GHOST_FROM_DOWNLOADS) &&
            i == getHudPlayerId(mHudSlotId) ||
        hasPlayerFinished(i) || isDisconnected(i) ||
        isRespawning(getHudPlayerId(mHudSlotId))) {
      for (s32 slot = 0; slot < mNameCount; slot++) {
        if (i == mPlayerIds[slot]) {
          mPlayerIds[slot] = -1;
        }
      }
      continue;
    }

    EGG::Vector3f position =
        Vec3_add(Kart::KartObjectManager::spInstance->getObject(i)->getPos(),
                 sPlayerOffset);
    EGG::Vector3f viewPosition;
    GameScreen_getAbsoluteToView(getScreen(mHudSlotId), &viewPosition, position);
    EGG::Vector3f screenPosition;
    thunk_unk_80227e18(getScreen(mHudSlotId), &screenPosition, viewPosition);
    mPositions[i] = viewPosition;

    s32 slot = findPlayer(i);
    if (slot != -1) {
      if (viewPosition.z < -sMaxDistance || 0.0f < viewPosition.z ||
        getScreenWidth() / 2.0f < fabsf(screenPosition.x)) {
        clearSlot(slot);
      }
      if (!isLookingBack(mHudSlotId)) {
        continue;
      }
    }

    if (viewPosition.z < -sMaxDistance || 0.0f < viewPosition.z ||
        getScreenWidth() / 2.0f < fabsf(screenPosition.x)) {
      if (viewPosition.z <= 0.0f || isLookingBack(mHudSlotId)) {
        continue;
      }
      const Kart::KartState* state = getKartState(i);
      if (!(state->on(KART_FLAG_STAR) || state->on(Kart::KART_FLAG_MEGA) ||
          state->on(Kart::KART_FLAG_IN_A_BULLET) ||
          state->on(KART_FLAG_THUNDER_CLOUD))) {
        continue;
      }
      if (isTeamMode(getRaceConfig()) &&
          isRedPlayer(i) ==
              isRedPlayer(getRaceConfig()->getHudPlayerId(mHudSlotId))) {
        continue;
      }
      f32 distance = viewPosition.squaredLength();
      if (distance < smallestDistance) {
        smallestDistance = distance;
        mDangerousPlayerId = i;
      }
      continue;
    }

    if (isLookingBack(mHudSlotId)) {
      const Kart::KartState* state = getKartState(i);
      if ((state->on(KART_FLAG_STAR) || state->on(Kart::KART_FLAG_MEGA) ||
          state->on(Kart::KART_FLAG_IN_A_BULLET) ||
          state->on(KART_FLAG_THUNDER_CLOUD)) &&
          !(isTeamMode(getRaceConfig()) &&
          isRedPlayer(i) ==
              isRedPlayer(getRaceConfig()->getHudPlayerId(mHudSlotId)))) {
      f32 distance = viewPosition.squaredLength();
      if (distance < smallestDistance) {
        smallestDistance = distance;
        mDangerousPlayerId = i;
      }
      }
    }

    for (s32 j = 0; j < mNameCount; j++) {
      if (mPlayerIds[j] == -1) {
        mIsShown[j] = false;
        slot = j;
        mPositions[i] = viewPosition;
        mPlayerIds[j] = i;
        break;
      }
    }
    if (slot != -1) {
      continue;
    }

    // All balloons are taken: replace the one farthest away.
    f32 farthestZ = 0.0f;
    s32 farthestSlot = -1;
    for (s32 j = 0; j < mNameCount; j++) {
      if (mPlayerIds[j] != -1 && mPositions[mPlayerIds[j]].z < farthestZ) {
        farthestZ = mPositions[mPlayerIds[j]].z;
        farthestSlot = j;
      }
    }
    if (farthestSlot >= 0 && farthestZ < viewPosition.z &&
        viewPosition.z < 0.0f &&
        fabsf(screenPosition.x) < getScreenWidth() / 2.0f) {
      mIsShown[farthestSlot] = false;
      mPlayerIds[farthestSlot] = i;
    }
  }
}

s32 RaceBalloons::takeNewPlayer() {
  for (s32 i = 0; i < mNameCount; i++) {
    if (!mIsShown[i] && mPlayerIds[i] != -1) {
      mIsShown[i] = true;
      return mPlayerIds[i];
    }
  }
  return -1;
}

s32 RaceBalloons::findPlayer(s32 playerId) const {
  for (s32 i = 0; i < mNameCount; i++) {
    if (mPlayerIds[i] != -1 && playerId == mPlayerIds[i]) {
      return i;
    }
  }
  return -1;
}

void RaceBalloons::addNameBalloon(CtrlRaceNameBalloon* balloon) {
  mNameBalloons[mNameCount++] = balloon;
}

void RaceBalloons::addItemBalloon(CtrlRaceItemBalloon* balloon) {
  mItemBalloon = balloon;
}

RaceBalloons::RaceBalloons() : mNameCount(0) {
  for (s32 i = 0; i < 12; i++) {
    mPositions[i].setZero();
  }
}

void RaceBalloons::init(u8 hudSlotId) {
  mHudSlotId = hudSlotId;
  for (s32 i = 0; i < MAX_NAMES; i++) {
    mPlayerIds[i] = -1;
    mIsShown[i] = false;
  }
  mPlayerIds[0] = getRaceConfig()->getHudPlayerId(hudSlotId);
}

const EGG::Vector3f& RaceBalloons::getPosition(u8 playerId) const {
  return mPositions[playerId];
}

static inline u8 getSpinyTarget(const Item::ItemObj* item) {
  return static_cast<const Item::ItemObjKouraTogezo*>(item)->getTargetPlayerIdx();
}

static inline u8 getRedShellTarget(const Item::ItemObj* item) {
  return getTargetPlayerIdx__Q24Item15ItemObjKouraRedCFv(item);
}

void RaceBalloons::onItemObjTargeting(Item::ItemObj* item) {
  if (isTeamMode(getRaceConfig()) &&
      item->isSameTeam((u8)getPlayerId())) {
    return;
  }
  if (mTargetingItem != nullptr) {
    return;
  }
  if ((item->mClipInfo->mFlags & 0x20202020) != 0) {
    return;
  }
  if (item->mObjId == Item::OBJ_KOURA_TOGEZO &&
      getSpinyTarget(item) == getPlayerId()) {
    mTargetingItem = item;
    mItemDistance = item->mClipInfo->mCameraDistanceSquared[mHudSlotId];
  }
  if (item->mObjId == Item::OBJ_KOURA_RED &&
      getRedShellTarget(item) == getPlayerId()) {
    mTargetingItem = item;
    mItemDistance = item->mClipInfo->mCameraDistanceSquared[mHudSlotId];
  }
  if (item->mObjId == Item::OBJ_KOURA_TOGEZO) {
    f32 distance = item->mClipInfo->mCameraDistanceSquared[mHudSlotId];
    if (distance < mItemDistance) {
      mItemDistance = distance;
      mClosestItem = item;
    }
  }
}

void RaceBalloons::resetItems() {
  mTargetingItem = nullptr;
  mClosestItem = nullptr;
  mItemDistance = FLT_MAX;
}

const char* CtrlRaceItemBalloon::getTypeName() const {
  return "CtrlRaceItemBalloon";
}

void CtrlRaceItemBalloon::load(u8 hudCount, u8 hudSlotId,
                               RaceBalloons* balloons) {
  mBalloons = balloons;
  mHudSlotId = hudSlotId;
  mHudCount = hudCount;
  mIsOnline = getRaceConfig()->mRaceScenario.mSettings.mGameMode >=
              System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS;
  ControlLoader loader(this);
  char variant[20];
  snprintf(variant, sizeof(variant), "chase_icon_%d",
           hudCount == 3 ? 4 : hudCount);
  const char* groups[] = {
      "eFade",    "alpha_0", "fade_in", "alpha_255",
      "fade_out", nullptr,   "roop",    "roop",
      nullptr,    "zoom",    "zoom",    nullptr,
      nullptr};
  loader.load("game_image", "chase_icon", variant, groups);
  playAnimation(GROUP_FADE, FADE_SHOWN);
  playAnimation(1, 0);
  playAnimation(2, 0);
  if (isBattle(getRaceConfig())) {
    sMaxDistance = 75000.0f;
  }
}

void CtrlRaceItemBalloon::initSelf() {
  mPlayerState = -1;
  mPane = getPaneByName("chase_icon_null");
  switch (mHudCount) {
  case 1:
    mPane->SetScale(nw4r::math::VEC2(0.8f, 0.8f));
    break;
  case 2:
    mPane->SetScale(nw4r::math::VEC2(0.7f, 0.7f));
    break;
  case 3:
  case 4:
    mPane->SetScale(nw4r::math::VEC2(0.6f, 0.6f));
    break;
  }
  AnimationGroup& fade = mAnimator.getAnimationGroupById(GROUP_FADE);
  fade.mSpeed = 0.75f;
  hide();
  mHasBoss = false;
  if (spInstance__16MapObjectMarkers != nullptr) {
    s32 count = spInstance__16MapObjectMarkers->getCount();
    for (s32 i = 0; i < count; i++) {
      switch (spInstance__16MapObjectMarkers->getObject(i)->GetID()) {
      case OBJECT_BOWSER_CHAIN_CHOMP:
        if (!spInstance__13MapObjManager->mHasHanachan) {
          mHasBoss = true;
          setPicturePane("item", "hone_ball");
        }
        break;
      case OBJECT_HANACHAN:
        mHasBoss = true;
        setPicturePane("item", "hanachan");
        break;
      }
    }
  }
}

void CtrlRaceItemBalloon::onUpdate() {
  if (isPaused(getSection()) ||
      hasPlayerFinished(getHudPlayerId(mHudSlotId)) ||
      isRespawning(getHudPlayerId(mHudSlotId))) {
    fadeOut();
    return;
  }
  s32 state = mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation;
  if (mBalloons == nullptr) {
    return;
  }
  s32 playerId = mBalloons->mDangerousPlayerId;
  Item::ItemObj* const item = mBalloons->getItem();
  switch (state) {
  case FADE_IN:
  case FADE_SHOWN:
  case FADE_OUT:
    mIsHidden = false;
    if (mHasBoss) {
      updateBossPosition();
      mIsHidden =
          !System::RaceManager::spInstance->isAtLeastStage(System::RACE);
    } else if (mBalloons->mTargetingItem != nullptr) {
      fadeIn();
      updateItemPosition(item);
      updateItemIcon(item);
    } else if (playerId != -1) {
      fadeIn();
      updatePlayerPosition(playerId);
      updatePlayerIcon(Kart::KartObjectManager::spInstance->getObject(playerId),
                       playerId);
    } else if (item != nullptr && mBalloons->mItemDistance < 1.0e7f) {
      fadeIn();
      updateItemPosition(item);
      updateItemIcon(item);
    } else {
      fadeOut();
    }
    break;
  case FADE_HIDDEN:
    mIsHidden = true;
    if (mHasBoss) {
      updateBossPosition();
      mIsHidden =
          !System::RaceManager::spInstance->isAtLeastStage(System::RACE);
    } else if (mBalloons->mTargetingItem != nullptr) {
      fadeIn();
      updateItemPosition(item);
      updateItemIcon(item);
    } else if (playerId != -1) {
      fadeIn();
      updatePlayerPosition(playerId);
      updatePlayerIcon(Kart::KartObjectManager::spInstance->getObject(playerId),
                       playerId);
    } else if (item != nullptr && mBalloons->mItemDistance < 1.0e7f) {
      fadeIn();
      updateItemPosition(item);
      updateItemIcon(item);
    }
    break;
  }
  if (isLookingBack(mHudSlotId)) {
    hide();
  }
}

void CtrlRaceItemBalloon::updateItemIcon(Item::ItemObj* item) {
  s32 state = mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation;
  if (state != FADE_IN && state != FADE_SHOWN) {
    return;
  }
  if (item != mItem) {
    mLastX = 0.0f;
  }
  mItem = item;
  mPlayerState = -1;
  if (mItemObjId != Item::OBJ_KOURA_TOGEZO &&
      item->mObjId == Item::OBJ_KOURA_TOGEZO) {
    mItemObjId = Item::OBJ_KOURA_TOGEZO;
    setPicturePane("item", GetItemIconPaneName_80860AF0(7, 1));
  } else if (item->mObjId == Item::OBJ_KOURA_TOGEZO) {
    return;
  } else if (mItemObjId != Item::OBJ_KOURA_RED &&
             item->mObjId == Item::OBJ_KOURA_RED) {
    mItemObjId = Item::OBJ_KOURA_RED;
    setPicturePane("item", GetItemIconPaneName_80860AF0(1, 1));
  } else if (item->mObjId == Item::OBJ_KOURA_RED) {
    return;
  }
}

static inline f32 getZoom(const EGG::Vector3f& viewPosition) {
  f32 zoom = 2000.0f / viewPosition.z;
  zoom = -zoom;
  if (0.01f > zoom) {
    zoom = 0.01f;
  } else if (2.0f < zoom) {
    zoom = 2.0f;
  }
  return zoom;
}

void CtrlRaceItemBalloon::updateItemPosition(Item::ItemObj* item) {
  EGG::Vector3f viewPosition;
  EGG::Vector3f screenPosition;
  GameScreen_setAndLoadProjection(getScreen(mHudSlotId), 1, 0);
  if (mBalloons->mTargetingItem == nullptr ||
      item->mObjId != Item::OBJ_KOURA_TOGEZO) {
    if (!isLookingBack(mHudSlotId)) {
      EGG::LookAtCamera camera;
      EGG::Vector3f direction =
          VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                   getScreen(mHudSlotId)->mCamera->mTarget);
      camera.mTarget = getScreen(mHudSlotId)->mCamera->mTarget;
      camera.mPosition = VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                                  Vec3_fromScale(direction, 2.0f));
      camera.mPosition.y = getScreen(mHudSlotId)->mCamera->mPosition.y;
      camera.mUp = VEC3_fromNeg(getScreen(mHudSlotId)->mCamera->mUp);
      camera.doUpdateMatrix();
      PSMTXMultVec(camera.mViewMatrix.mtx, item->mPos, viewPosition);
    } else {
      PSMTXMultVec(getScreen(mHudSlotId)->mCamera->getViewMatrix().mtx,
                   item->mPos, viewPosition);
    }
    if (0.0f < viewPosition.z) {
      fadeOut();
      return;
    }
    thunk_unk_80227e18(getScreen(mHudSlotId), &screenPosition, viewPosition);
    mDrawPriority = screenPosition.z;
    screenPosition.y = 0.0f;
    if (isMirrored(getRaceConfig())) {
      screenPosition.x = -screenPosition.x;
    }
    if (!isLookingBack(mHudSlotId) && 0.0f != mLastX) {
      screenPosition.x = 0.96f * mLastX + 0.04f * screenPosition.x;
    }
  } else {
    screenPosition.y = 0.0f;
    screenPosition.z = -100.0f;
    mDrawPriority = -100.0f;
    viewPosition.z = -500.0f;
    if (!isLookingBack(mHudSlotId) && 0.0f != mLastX) {
      screenPosition.x = 0.94f * mLastX;
    }
    fadeIn();
  }
  mLastX = isLookingBack(mHudSlotId) ? 0.0f : screenPosition.x;
  mPane->mTranslate = screenPosition;
  f32 zoom = getZoom(viewPosition);
  mAnimator.getAnimationGroupById(1).mSpeed = zoom;
  mAnimator.getAnimationGroupById(2).mSpeed = 1.5f * zoom;
  if (fabsf(screenPosition.x) < getScreenWidth() / 2.0f) {
    bool isMoving = true;
    if (item->mObjId == Item::OBJ_KOURA_TOGEZO &&
        static_cast<Item::ItemObjKouraTogezo*>(item)->mState ==
            Item::ItemObjKouraTogezo::STATE_EXPLODING) {
      isMoving = false;
    }
    if (isMoving) {
      AudioItemWarningMgr_playUntargetedWarning(AudioItemWarningMgr_getItemWarning(lbl_1_bss_4C40, mHudSlotId), mLastX, zoom);
    }
  }
}

enum {
  PLAYER_STATE_STAR,
  PLAYER_STATE_BULLET,
  PLAYER_STATE_MEGA,
  PLAYER_STATE_THUNDER_CLOUD
};

void CtrlRaceItemBalloon::updatePlayerIcon(Kart::KartObject* kart,
                                           u8 playerId) {
  mItemObjId = -1;
  mPlayerId = playerId;
  s32 state = mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation;
  if (state != FADE_IN && state != FADE_SHOWN) {
    return;
  }
  if (mPlayerState != PLAYER_STATE_STAR &&
      kart->kartState()->on(KART_FLAG_STAR)) {
    setPicturePane("item", GetItemIconPaneName_80860AF0(9, 1));
    mPlayerState = PLAYER_STATE_STAR;
  } else if (kart->kartState()->on(KART_FLAG_STAR)) {
    return;
  } else if (mPlayerState != PLAYER_STATE_BULLET &&
             kart->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    setPicturePane("item", GetItemIconPaneName_80860AF0(15, 1));
    mPlayerState = PLAYER_STATE_BULLET;
  } else if (kart->kartState()->on(Kart::KART_FLAG_IN_A_BULLET)) {
    return;
  } else if (mPlayerState != PLAYER_STATE_MEGA &&
             kart->kartState()->on(Kart::KART_FLAG_MEGA)) {
    setPicturePane("item", GetItemIconPaneName_80860AF0(11, 1));
    mPlayerState = PLAYER_STATE_MEGA;
  } else if (kart->kartState()->on(Kart::KART_FLAG_MEGA)) {
    return;
  } else if (mPlayerState != PLAYER_STATE_THUNDER_CLOUD &&
             kart->kartState()->on(KART_FLAG_THUNDER_CLOUD)) {
    setPicturePane("item", GetItemIconPaneName_80860AF0(14, 1));
    mPlayerState = PLAYER_STATE_THUNDER_CLOUD;
  } else if (kart->kartState()->on(KART_FLAG_THUNDER_CLOUD)) {
    return;
  }
}

void CtrlRaceItemBalloon::updatePlayerPosition(u8 playerId) {
  EGG::Vector3f viewPosition;
  EGG::Vector3f screenPosition;
  if (!isLookingBack(mHudSlotId)) {
    EGG::LookAtCamera camera;
    camera.mTarget = getScreen(mHudSlotId)->mCamera->mTarget;
    EGG::Vector3f direction =
        VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                 getScreen(mHudSlotId)->mCamera->mTarget);
    camera.mPosition = VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                                Vec3_fromScale(direction, 2.0f));
    camera.mPosition.y = getScreen(mHudSlotId)->mCamera->mPosition.y;
    camera.mUp = VEC3_fromNeg(getScreen(mHudSlotId)->mCamera->mUp);
    camera.doUpdateMatrix();
    PSMTXMultVec(
        camera.mViewMatrix.mtx,
        Kart::KartObjectManager::spInstance->getObject(playerId)->getPos(),
        viewPosition);
  } else {
    const EGG::Vector3f& position =
        Kart::KartObjectManager::spInstance->getObject(playerId)->getPos();
    PSMTXMultVec(CameraManager::spInstance->mSortedCameras[mHudSlotId]
                     ->getViewMatrix().mtx,
                 position, viewPosition);
  }
  if ((viewPosition.z < -sMaxDistanceBehind ||
       mBalloons->getPosition(playerId).z < 0.0f) &&
      !isLookingBack(mHudSlotId)) {
    fadeOut();
    return;
  }
  thunk_unk_80227e18(getScreen(mHudSlotId), &screenPosition, viewPosition);
  mDrawPriority = screenPosition.z;
  screenPosition.y = 0.0f;
  if (isMirrored(getRaceConfig())) {
    screenPosition.x = -screenPosition.x;
  }
  if (!isLookingBack(mHudSlotId) && 0.0f != mLastX) {
    screenPosition.x = 0.7f * mLastX + 0.3f * screenPosition.x;
  }
  mLastX = isLookingBack(mHudSlotId) ? 0.0f : screenPosition.x;
  mPane->mTranslate = screenPosition;
  f32 zoom = getZoom(viewPosition);
  mAnimator.getAnimationGroupById(1).mSpeed = zoom;
  mAnimator.getAnimationGroupById(2).mSpeed = 1.5f * zoom;
  if (fabsf(screenPosition.x) < getScreenWidth() / 2.0f) {
    AudioItemWarningMgr_playUntargetedWarning(AudioItemWarningMgr_getItemWarning(lbl_1_bss_4C40, mHudSlotId), mLastX, zoom);
  }
}

void CtrlRaceItemBalloon::updateBossPosition() {
  s32 count = spInstance__16MapObjectMarkers->count;
  f32 nearestZ = -sMaxDistanceBehind;
  s32 nearest = -1;
  EGG::Vector3f nearestPosition;
  for (s32 i = 0; i < count; i++) {
    Object* object = spInstance__16MapObjectMarkers->getObject(i);
    switch (object->GetID()) {
    case OBJECT_BOWSER_CHAIN_CHOMP:
    case OBJECT_HANACHAN: {
      if (!object->mIsVisible || !object->_9c[1]) {
        break;
      }
      if (object->GetID() == OBJECT_HANACHAN &&
          static_cast<Hanachan*>(object)->mState != 1) {
        break;
      }
      EGG::Vector3f viewPosition;
      if (!isLookingBack(mHudSlotId)) {
        EGG::LookAtCamera camera;
        camera.mTarget = getScreen(mHudSlotId)->mCamera->mTarget;
        EGG::Vector3f direction =
            VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                     getScreen(mHudSlotId)->mCamera->mTarget);
        camera.mPosition = VEC3_sub(getScreen(mHudSlotId)->mCamera->mPosition,
                                    Vec3_fromScale(direction, 2.0f));
        camera.mPosition.y = getScreen(mHudSlotId)->mCamera->mPosition.y;
        camera.mUp = VEC3_fromNeg(getScreen(mHudSlotId)->mCamera->mUp);
        camera.doUpdateMatrix();
        PSMTXMultVec(camera.mViewMatrix.mtx, object->mPosition, viewPosition);
      } else {
        PSMTXMultVec(CameraManager::spInstance->mSortedCameras[mHudSlotId]
                         ->getViewMatrix().mtx,
                     object->mPosition, viewPosition);
      }
      if (nearestZ < viewPosition.z && viewPosition.z < 0.0f) {
        nearestPosition = viewPosition;
        nearestZ = viewPosition.z;
        nearest = i;
      }
      break;
    }
    }
  }
  if (nearest == -1) {
    fadeOut();
    return;
  }
  EGG::Vector3f screenPosition;
  thunk_unk_80227e18(getScreen(mHudSlotId), &screenPosition, nearestPosition);
  mDrawPriority = screenPosition.z;
  screenPosition.y = 0.0f;
  if (isMirrored(getRaceConfig())) {
    screenPosition.x = -screenPosition.x;
  }
  if (!isLookingBack(mHudSlotId) && 0.0f != mLastX) {
    screenPosition.x = 0.7f * mLastX + 0.3f * screenPosition.x;
  }
  mLastX = isLookingBack(mHudSlotId) ? 0.0f : screenPosition.x;
  mPane->mTranslate = screenPosition;
  f32 zoom = -(2000.0f / nearestPosition.z);
  if (0.01f > zoom) {
    zoom = 0.01f;
  } else if (2.0f < zoom) {
    zoom = 2.0f;
  }
  mAnimator.getAnimationGroupById(1).mSpeed = zoom;
  f32 markerZoom = 1.5f * zoom;
  mAnimator.getAnimationGroupById(2).mSpeed = markerZoom;
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE) &&
      fabsf(screenPosition.x) < getScreenWidth() / 2.0f) {
    AudioItemWarningMgr_playUntargetedWarning(AudioItemWarningMgr_getItemWarning(lbl_1_bss_4C40, mHudSlotId), mLastX, zoom);
  }
  fadeIn();
}

void CtrlRaceItemBalloon::fadeOut() {
  mLastX = 0.0f;
  mIsHidden = false;
  switch ((s32)mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation) {
  case FADE_SHOWN:
    playAnimation(GROUP_FADE, FADE_OUT);
    break;
  case FADE_IN: {
    f32 start = getRemainder(mAnimator.getAnimationGroupById(GROUP_FADE));
    mAnimator.getAnimationGroupById(GROUP_FADE)
        .playAnimationAtPercent(FADE_OUT, start);
    break;
  }
  case FADE_HIDDEN:
    hide();
    break;
  }
}

void CtrlRaceItemBalloon::hide() {
  mIsHidden = true;
  playAnimation(GROUP_FADE, FADE_HIDDEN);
}

void CtrlRaceItemBalloon::fadeIn() {
  mIsHidden = false;
  switch ((s32)mAnimator.getAnimationGroupById(GROUP_FADE).mCurAnimation) {
  case FADE_HIDDEN:
    playAnimation(GROUP_FADE, FADE_IN);
    break;
  case FADE_OUT: {
    f32 start = getRemainder(mAnimator.getAnimationGroupById(GROUP_FADE));
    mAnimator.getAnimationGroupById(GROUP_FADE)
        .playAnimationAtPercent(FADE_IN, start);
    break;
  }
  }
}

} // namespace UI
