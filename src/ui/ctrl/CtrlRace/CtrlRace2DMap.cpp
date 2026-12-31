#include <ui/ctrl/CtrlRace/CtrlRace2DMap.hpp>

#include <egg/math/eggMath.hpp>
#include <geo/obj/Object.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartState.hpp>
#include <nw4r/math/mathTriangular.hpp>
#include <stdio.h>
#include <system/CourseMap.hpp>
#include <ui/MinimapMgr.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

extern "C" EGG::Vector3f Vec3_add(const EGG::Vector3f& a,
                                  const EGG::Vector3f& b);
extern "C" EGG::Vector3f Vec3_scale(const EGG::Vector3f& vector, f32 scale);
extern "C" EGG::Vector3f Vec3_div(const EGG::Vector3f& vector, f32 divisor);
extern "C" EGG::Vector3f getMatrixRotation__FRCQ23EGG9Matrix34f(const f32 (&matrix)[3][4]);
extern "C" void Holder_KTPT_calcCoordinates(const System::MapdataStartPoint* startPoint,
                          EGG::Vector3f* position, EGG::Vector3f* rotation,
                          u8 playerPosition, u8 playerCount);
extern "C" const char* GetMapIconPaneName(s32 objectId);
extern "C" const char* getCharacterPane(s32 characterId);
//! The zero vector
extern "C" const EGG::Vector3f lbl_802A4100;

//! Course objects that show up on the map
struct MapObjectList {
  Object* getObject(u32 idx) const { return objects[idx]; }

  s32 count;
  Object* objects[0x100];
};
struct MapObjectHolder {
  MapObjectList bosses; // 0x000
  MapObjectList coins;  // 0x404
  GXTexObj* coinTexObj; // 0x808
};
extern "C" MapObjectHolder* spInstance__16MapObjectMarkers;

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

CtrlRace2DMap* CtrlRace2DMap::spInstance;

NW4R_UT_RTTI_DEF_DERIVED(CtrlRace2DMap, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRace2DMapObject, CtrlRaceBase);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRace2DMapCharacter, CtrlRace2DMapObject);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRace2DMapBossObj, CtrlRace2DMapObject);

static u8 sMapAlpha = 100;
static f32 sMapWidth = 220.0f;
static f32 sMapHeight = 220.0f;
static s16 sIconAlpha = 160;
static s16 sShadowAlpha = 160;
static f32 sLocalIconScale = 0.8f;
static f32 sLocalShadowScale = 0.85f;
static f32 sIconScale = 0.6f;
static f32 sShadowScale = 0.65f;

template <typename T>
static inline T* findPane(const MainLayout& layout, const char* name) {
  nw4r::lyt::Pane* pane = layout.getPaneByName(name);
  if (pane == nullptr) {
    return nullptr;
  }
  return nw4r::ut::DynamicCast<T*>(pane);
}

static inline void setTevColor(nw4r::lyt::Pane* pane, u32 idx, s16 r, s16 g,
                               s16 b, s16 a) {
  GXColorS10& color = pane->GetMaterial()->mTevCols[idx];
  color.r = r;
  color.g = g;
  color.b = b;
  color.a = a;
}

static inline System::RaceConfig::Player& getPlayer(u8 playerId) {
  return getRaceConfig()->mRaceScenario.mPlayers[playerId];
}

static inline f32 getLength(const EGG::Vector2f& vector) {
  return EGG::Math<f32>::sqrt(vector.x * vector.x + vector.y * vector.y);
}

static inline nw4r::lyt::AlphaCompare
getAlphaCompare(const nw4r::lyt::Material* material) {
  nw4r::lyt::AlphaCompare alphaCompare;
  alphaCompare = material->GetAlphaCompare();
  return alphaCompare;
}

static inline void setAlphaCompare(nw4r::lyt::Pane* pane,
                                   nw4r::lyt::AlphaCompare alphaCompare) {
  pane->GetMaterial()->SetAlphaCompare(alphaCompare);
}

static inline EGG::Vector3f toMapPosition(const EGG::Vector2f& position) {
  return EGG::Vector3f(sMapWidth * (position.x - 0.5f),
                       sMapHeight * (position.y - 0.5f), 0.0f);
}

static inline EGG::Vector3f toVector3f(const nw4r::math::VEC3& vector) {
  return EGG::Vector3f(vector.x, vector.y, vector.z);
}

const char* CtrlRace2DMap::getTypeName() const { return "CtrlRace2DMap"; }

static inline System::CourseId getCourseId(const System::RaceConfig* raceConfig) {
  System::CourseId courseId = raceConfig->mRaceScenario.mSettings.mCourseId;
  return courseId;
}

static inline System::RaceConfig::Settings::GameMode getGameMode(const System::RaceConfig* raceConfig) {
  return raceConfig->mRaceScenario.mSettings.mGameMode;
}

static inline bool isBattleMode(const System::RaceConfig* raceConfig) {
  System::RaceConfig::Settings::GameMode mode = raceConfig->mRaceScenario.mSettings.mGameMode;
  return mode == System::RaceConfig::Settings::GAMEMODE_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
         mode == System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

void CtrlRace2DMap::load(const char* variant) {
  0.0f;

  const System::RaceConfig* raceConfig = getRaceConfig();
  switch (raceConfig->mRaceScenario.mSettings.mGameMode) {
  case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
  case System::RaceConfig::Settings::GAMEMODE_GHOST_RACE:
    sIconScale = sLocalIconScale;
    sShadowScale = sLocalShadowScale;
    break;
  }
  sMapAlpha = getCourseId(raceConfig) == System::GALAXY_COLOSSEUM ? 255 : 100;

  s32 playerCount = raceConfig->mRaceScenario.mPlayerCount;
  mCharacters = new CtrlRace2DMapCharacter[playerCount];
  mTexMap = new nw4r::lyt::TexMap(MinimapMgr::spInstance->mTexObj);

  ControlLoader loader(this);
  loader.load("game_image", "map", variant, nullptr);
  nw4r::lyt::Picture* map = findPane<nw4r::lyt::Picture>(mLayout, "race_null");
  map->GetMaterial()->SetTexMap(0, *mTexMap);
  map->SetAlpha(sMapAlpha);

  s32 controlId;
  s32 controlCount = playerCount + 1;
  s32 bossCount = 0;
  if (spInstance__16MapObjectMarkers != nullptr) {
    bossCount = spInstance__16MapObjectMarkers->bosses.count;
    controlCount += bossCount;
    mBossObjs = new CtrlRace2DMapBossObj[bossCount];
  }
  initControlGroup(controlCount);
  controlId = 0;
  for (s32 i = 0; i < bossCount; i++) {
    addControl(controlId++, &mBossObjs[i]);
    mBossObjs[i].load(spInstance__16MapObjectMarkers->bosses.getObject(i));
  }
  for (s32 i = 0; i < playerCount; i++) {
    addControl(controlId++, &mCharacters[i]);
    mCharacters[i].load(i);
  }
  mDrawPriority = -100.0f;
  spInstance = this;

  CtrlRace2DMapObject* startLine = new CtrlRace2DMapObject;
  addControl(controlId, startLine);
  ControlLoader startLineLoader(startLine);
  startLineLoader.load("game_image", "map_start_line", "start_line", nullptr);
  const System::RaceConfig* modeConfig = System::RaceConfig::spInstance;
  if (isBattleMode(modeConfig) || isCompetition(modeConfig) ||
      getGameMode(modeConfig) == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
    startLine->mIsHidden = true;
  }
  EGG::Vector3f position;
  EGG::Vector3f rotation;
  const System::MapdataStartPoint* startPoint =
      System::CourseMap::instance()->getStartPoint(0);
  if (startPoint != nullptr) {
    Holder_KTPT_calcCoordinates(startPoint, &position, &rotation, 1, 1);
  } else {
    position.setZero();
    rotation.set(1.0f, 0.0f, 0.0f);
  }
  startLine->setMapPosition(position);
  startLine->setMapRotation(rotation);

  if (spInstance__16MapObjectMarkers != nullptr && spInstance__16MapObjectMarkers->coinTexObj != nullptr) {
    nw4r::lyt::TexMap* coinTexMap =
        new nw4r::lyt::TexMap(*spInstance__16MapObjectMarkers->coinTexObj);
    nw4r::lyt::Picture* coin = findPane<nw4r::lyt::Picture>(mLayout, "coin");
    coin->GetMaterial()->SetTexMap(0, *coinTexMap);
    coin->SetVisible(true);
  } else {
    setPaneVisibility("coin", false);
  }
}

void CtrlRace2DMap::initSelf() {
  if (spInstance__16MapObjectMarkers != nullptr && spInstance__16MapObjectMarkers->coins.count != 0) {
    setPaneVisibility("coin", true);
  } else {
    setPaneVisibility("coin", false);
  }
  CtrlRaceBase::initSelf();
}

void CtrlRace2DMap::onUpdate() { updatePausePosition(); }

EGG::Vector3f CtrlRace2DMap::getScreenPosition(const EGG::Vector3f& position) {
  EGG::Vector2f mapPosition;
  MinimapMgr::spInstance->convertPosition(position, mapPosition);
  nw4r::math::VEC2 scale = mAbsolutePosition.scale;
  EGG::Vector3f screenPosition(scale.x * (sMapWidth * (mapPosition.x - 0.5f)),
                               scale.y * (sMapHeight * (mapPosition.y - 0.5f)),
                               0.0f);
  screenPosition.x += mAbsolutePosition.trans.x;
  screenPosition.y += mAbsolutePosition.trans.y;
  screenPosition.z += mAbsolutePosition.trans.z;
  return screenPosition;
}

const char* CtrlRace2DMapObject::getTypeName() const {
  return "CtrlRace2DMapObject";
}

void CtrlRace2DMapObject::initSelf() {
  mIconPane = mLayout.getPaneByName(getPaneName());
  CtrlRaceBase::initSelf();
}

void CtrlRace2DMapObject::onUpdate() {
  updatePausePosition();
  calculatePosition(mMapPosition, mMapRotation,
                    toVector3f(mIconPane->mTranslate));
}

void CtrlRace2DMapObject::calculatePosition(const EGG::Vector3f& position,
                                            const EGG::Vector3f& rotation,
                                            const EGG::Vector3f& offset) {
  EGG::Vector3f iconPosition;
  EGG::Vector3f iconRotation(0.0f, 0.0f, rotation.y);
  EGG::Vector2f mapPosition;
  MinimapMgr::spInstance->convertPosition(position, mapPosition);
  iconPosition.set(sMapWidth * (mapPosition.x - 0.5f),
                   sMapHeight * (mapPosition.y - 0.5f), 0.0f);
  mIconPane->SetTranslate(Vec3_add(iconPosition, offset));
  mIconPane->SetRotate(iconRotation);
  mDrawPriority = 0.0f;
}

const char* CtrlRace2DMapCharacter::getTypeName() const {
  return "CtrlRace2DMapCharacter";
}

void CtrlRace2DMapCharacter::load(s32 playerId) {
  mPlayerId = playerId;
  mKartObject = Kart::KartObjectManager::spInstance->getObject(mPlayerId);
  ControlLoader loader(this);
  const char* groups[] = {"rotate", "default", "rotate", nullptr, "shadow",
                          "black",  "red",     "blue",   nullptr, nullptr};
  loader.load("game_image", "map_chara", "map_chara", groups);
}

void CtrlRace2DMapCharacter::initSelf() {
  setDigit(0, 0);
  setDigit(1, 0);
  mIcon = getPaneByName("chara_0_0");
  mShadow = getPaneByName("chara_shadow_0_0");
  mTeamShadow = getPaneByName("chara_shadow_0_1");
  mLight = getPaneByName("light");

  s8 hudSlotId = getRaceConfig()->getLocalPlayerCount(mPlayerId);
  if (hudSlotId >= 0) {
    char paneName[32];
    snprintf(paneName, sizeof(paneName), "text_line_%d_n", hudSlotId);
    setMessage(hudSlotId + 9550);
    GXColorS10 first;
    GXColorS10 second;
    getHudSlotColor(hudSlotId, first, second);
    s32 color[3];
    color[0] = (first.r + second.r) * 0.5f;
    color[1] = (first.g + second.g) * 0.5f;
    color[2] = (first.b + second.b) * 0.5f;
    setTevColor(mLight, 0, color[0], color[1], color[2], 0);
    setTevColor(mLight, 1, color[0], color[1], color[2], 255);
  }
  getPaneByName("text_line_0_n")->SetVisible(false);
  getPaneByName("text_line_1_n")->SetVisible(false);
  getPaneByName("text_line_2_n")->SetVisible(false);
  getPaneByName("text_line_3_n")->SetVisible(false);
  mLight->SetVisible(false);
  mLight->SetScale(nw4r::math::VEC2(sLocalIconScale, sLocalIconScale));
  mLight->SetAlpha(180);

  s32 characterId = UI::getPlayer(mPlayerId).mCharacterId;
  if (characterId < 0x18) {
    const char* picture = getCharacterPane(characterId);
    if (picture != nullptr) {
      setPicturePane("chara_0_0", picture);
      setPicturePane("chara_shadow_0_0", picture);
      setPicturePane("chara_shadow_0_1", picture);
    }
  } else {
    const MiiGroup& miis = getSectionParams()->mPlayerMiis;
    setMiiPane("chara_0_0", miis, mPlayerId, 5);
    setMiiPane("chara_shadow_0_0", miis, mPlayerId, 5);
    setMiiPane("chara_shadow_0_1", miis, mPlayerId, 5);
  }
  CtrlRace2DMapObject::initSelf();
}

void CtrlRace2DMapCharacter::onUpdate() {
  updatePausePosition();
  u32 flags = System::RaceManager::spInstance->players[mPlayerId]->flags;
  if ((flags & 0x10) ||
      UI::getPlayer(mPlayerId).mPlayerType ==
              System::RaceConfig::Player::TYPE_GHOST &&
          (flags & System::FINISHED)) {
    mIsHidden = true;
    return;
  }
  mIsHidden = false;
  EGG::Vector3f rotation;
  calculatePosition(
      Kart::KartObjectManager::spInstance->getObject(mPlayerId)->getPos(),
      rotation, lbl_802A4100);
  if ((s32)mAnimator.getAnimationGroupById(0).mCurAnimation == 1) {
    if (isPaused(getSection())) {
      mAnimator.getAnimationGroupById(0).setActive(false);
    } else {
      AnimationGroup& group = mAnimator.getAnimationGroupById(0);
      if (group.mAnimations[group.mCurAnimation].mTransform != nullptr) {
        group.setActive(true);
      }
    }
  } else if (mKartObject->kartState()->on(Kart::KART_FLAG_HIT_ITEM_OR_OBJ)) {
    playAnimation(0, 1);
  }
}

void CtrlRace2DMapCharacter::calculatePosition(const EGG::Vector3f& position,
                                               const EGG::Vector3f& rotation,
                                               const EGG::Vector3f& offset) {
  EGG::Vector2f mapPosition;
  MinimapMgr::spInstance->convertPosition(position, mapPosition);
  EGG::Vector3f iconPosition = toMapPosition(mapPosition);
  if (getPlayer().mPlayerType ==
      System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    iconPosition.z += 10.0f;
  }
  iconPosition.z +=
      getRaceConfig()->mRaceScenario.mPlayerCount -
      0.1f * (u8)System::RaceManager::spInstance->players[mPlayerId]->position;
  mDrawPriority = 1.0f + iconPosition.z;
  mIconPane->SetTranslate(iconPosition);

  bool isWatched = false;
  if (SECTION_P1_WIFI_VS_LIVEVIEW <= getSectionId() &&
          getSectionId() <= SECTION_P2_WIFI_VS_LIVEVIEW ||
      SECTION_P1_WIFI_BT_LIVEVIEW <= getSectionId() &&
          getSectionId() <= SECTION_P2_WIFI_BT_LIVEVIEW) {
    isWatched = getPlayerId() == mPlayerId;
  }
  if (UI::getPlayer(mPlayerId).mPlayerType ==
          System::RaceConfig::Player::TYPE_REAL_LOCAL ||
      isWatched) {
    const EGG::Vector3f& kartDirection = Kart::KartObjectManager::spInstance
                                             ->getObject(mPlayerId)->kartMove()->smoothedForward();
    EGG::Vector3f ahead;
    ahead.x = kartDirection.x;
    ahead.y = kartDirection.y;
    ahead.z = kartDirection.z;
    const EGG::Vector3f& kartPosition =
        Kart::KartObjectManager::spInstance->getObject(mPlayerId)->getPos();
    ahead.x += kartPosition.x;
    ahead.y += kartPosition.y;
    ahead.z += kartPosition.z;
    EGG::Vector2f direction;
    MinimapMgr::spInstance->convertPosition(ahead, direction);
    direction.x -= mapPosition.x;
    direction.y -= mapPosition.y;
    f32 angle = nw4r::math::Atan2Deg(-direction.x / getLength(direction),
                                     direction.y / getLength(direction));
    mLight->SetRotate(nw4r::math::VEC3(0.0f, 0.0f, angle));
    mLight->SetVisible(true);
    mIcon->SetAlpha(255);
    mShadow->SetAlpha(255);
    mTeamShadow->SetAlpha(255);
    mIcon->SetScale(nw4r::math::VEC2(sLocalIconScale, sLocalIconScale));
    mShadow->SetScale(nw4r::math::VEC2(sLocalShadowScale, sLocalShadowScale));
    mTeamShadow->SetScale(
        nw4r::math::VEC2(sLocalShadowScale, sLocalShadowScale));
  } else {
    mLight->SetVisible(false);
    mIcon->SetAlpha(sIconAlpha);
    mShadow->SetAlpha(sShadowAlpha);
    mTeamShadow->SetAlpha(sShadowAlpha);
    mIcon->SetScale(nw4r::math::VEC2(sIconScale, sIconScale));
    mShadow->SetScale(nw4r::math::VEC2(sShadowScale, sShadowScale));
    mTeamShadow->SetScale(nw4r::math::VEC2(sShadowScale, sShadowScale));
    if (getPlayer().mCharacterId > 0x18) {
      // Mii heads are cut out by their alpha, so the limit has to fade with it
      nw4r::lyt::AlphaCompare faded;
      nw4r::lyt::AlphaCompare alphaCompare =
          getAlphaCompare(mIcon->GetMaterial());
      faded.comp = alphaCompare.comp;
      faded.op = alphaCompare.op;
      faded.ref1 = alphaCompare.ref1;
      faded.ref0 = 140.0f * (sIconAlpha / 255.0f);
      setAlphaCompare(mIcon, faded);
    }
  }

  s32 shadowColor = 0;
  if (isTeamMode(getRaceConfig())) {
    switch (getPlayer().mTeam) {
    case System::BATTLE_TEAM_RED:
      shadowColor = 1;
      mShadow->SetVisible(true);
      mTeamShadow->SetVisible(true);
      break;
    case System::BATTLE_TEAM_BLUE:
      shadowColor = 2;
      mShadow->SetVisible(true);
      mTeamShadow->SetVisible(true);
      break;
    }
  } else if (getPlayer().mPlayerType ==
                 System::RaceConfig::Player::TYPE_REAL_LOCAL ||
             isWatched) {
    mShadow->SetVisible(true);
    mShadow->SetVisible(true);
  } else {
    mShadow->SetVisible(false);
    mTeamShadow->SetVisible(false);
  }
  mAnimator.getAnimationGroupById(1).playAnimationAtFrameAndDisable(shadowColor,
                                                                    0.0f);
}

enum {
  OBJECT_ID_24 = 24,
  OBJECT_ID_379 = 379,
  OBJECT_ID_501 = 501,
  OBJECT_ID_502 = 502,
  OBJECT_ID_506 = 506,
  OBJECT_ID_754 = 754
};

//! The object works its rotation out from its matrix when it is first needed.
static inline const EGG::Vector3f& getRotation(Object* object) {
  if (object->_54[0]) {
    return object->mRotation;
  }
  object->_54[0] = true;
  object->mRotation = getMatrixRotation__FRCQ23EGG9Matrix34f(object->mTransform);
  return object->mRotation;
}

static inline void setScaleFromObject(nw4r::lyt::Pane* pane,
                                      const Object* object) {
  pane->SetScale(nw4r::math::VEC2(object->mScale.x, object->mScale.z));
}

const char* CtrlRace2DMapBossObj::getTypeName() const {
  return "CtrlRace2DMapBossObj";
}

void CtrlRace2DMapBossObj::load(Object* object) {
  mObject = object;
  ControlLoader loader(this);
  loader.load("game_image", "map_obj", "map_obj", nullptr);
}

void CtrlRace2DMapBossObj::initSelf() {
  mIcon = getPaneByName("chara_0_0");
  const char* picture = GetMapIconPaneName(mObject->GetID());
  if (picture != nullptr) {
    setPicturePane("chara_0_0", picture);
  } else {
    setPaneVisibility("chara_0_0", false);
  }
  mIcon->SetScale(nw4r::math::VEC2(sLocalIconScale, sLocalIconScale));
  CtrlRace2DMapObject::initSelf();
  calculatePosition(mObject->mPosition, lbl_802A4100, lbl_802A4100);

  switch (mObject->GetID()) {
  case OBJECT_ID_501:
  case OBJECT_ID_502:
  case OBJECT_ID_506:
    mIcon->SetAlpha(40);
    mIcon->SetScale(nw4r::math::VEC2(0.48f, 0.48f));
    break;
  case OBJECT_ID_379:
  case OBJECT_ID_754: {
    mIcon->SetScale(nw4r::math::VEC2(0.2f, 0.5f));
    EGG::Vector3f rotation(0.0f, 0.0f, getRotation(mObject).y);
    EGG::Vector3f scaled = Vec3_scale(rotation, 180.0f);
    EGG::Vector3f degrees = Vec3_div(scaled, 3.1415927f);
    mIcon->SetRotate(degrees);
    break;
  }
  case OBJECT_ID_24: {
    setScaleFromObject(mIcon, mObject);
    EGG::Vector3f rotation(0.0f, 0.0f, getRotation(mObject).y);
    EGG::Vector3f scaled = Vec3_scale(rotation, 180.0f);
    EGG::Vector3f degrees = Vec3_div(scaled, 3.1415927f);
    mIcon->SetRotate(degrees);
    break;
  }
  }
}

void CtrlRace2DMapBossObj::onUpdate() {
  updatePausePosition();
  if ((!mObject->mIsVisible || !mObject->_9c[1]) &&
      mObject->GetID() != OBJECT_ID_24) {
    mIsHidden = true;
    return;
  }
  mIsHidden = false;
  switch (mObject->GetID()) {
  case OBJECT_ID_501:
  case OBJECT_ID_502:
  case OBJECT_ID_24:
  case OBJECT_ID_506:
  case OBJECT_ID_379:
  case OBJECT_ID_754:
    break;
  default:
    calculatePosition(mObject->mPosition, lbl_802A4100, lbl_802A4100);
    break;
  }
}

} // namespace UI
