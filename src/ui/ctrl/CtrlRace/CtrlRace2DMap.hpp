#pragma once

// Class names and layouts informed by mkw-sp (MIT, Copyright 2021-2023 Pablo
// Stebler).

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRace2DMap.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/RaceConfig.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

class Object;

namespace Kart {
class KartObject;
}

namespace UI {

class CtrlRace2DMapCharacter;
class CtrlRace2DMapBossObj;

//! The map of the course. Everything shown on it is a child control.
class CtrlRace2DMap : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRace2DMap); // 807ebee0
  ~CtrlRace2DMap() override {} // 807ebe84
  void initSelf() override; // 807eaac0
  void onUpdate() override; // 807eab3c
  const char* getTypeName() const override; // 807ea270

  void load(const char* variant); // 807ea27c
  //! Where a position on the course is on the screen
  EGG::Vector3f getScreenPosition(const EGG::Vector3f& position); // 807eab4c

  nw4r::lyt::TexMap* mTexMap; // 0x198
  CtrlRace2DMapCharacter* mCharacters; // 0x19c
  CtrlRace2DMapBossObj* mBossObjs; // 0x1a0

  static CtrlRace2DMap* spInstance;
};
static_assert(sizeof(CtrlRace2DMap) == 0x1a4);

//! Something on the map. Used as is for the start line.
class CtrlRace2DMapObject : public CtrlRaceBase {
public:
  NW4R_UT_RTTI_DECL(CtrlRace2DMapObject); // 807ebe78
  ~CtrlRace2DMapObject() override {} // 807ea930
  void initSelf() override; // 807eac2c
  void onUpdate() override; // 807eac88
  const char* getTypeName() const override; // 807eac1c
  //! Moves the icon to a course position and turns it by a course rotation.
  virtual void calculatePosition(const EGG::Vector3f& position,
                                 const EGG::Vector3f& rotation,
                                 const EGG::Vector3f& offset); // 0x50 807eacfc
  virtual void setMapPosition(const EGG::Vector3f& position) {
    mMapPosition = position;
  } // 0x54 807eaa88
  virtual void setMapRotation(const EGG::Vector3f& rotation) {
    mMapRotation = rotation;
  } // 0x58 807eaaa4
  virtual const char* getPaneName() const { return "race_null"; } // 0x5c 807eac7c

  nw4r::lyt::Pane* mIconPane; // 0x198
  EGG::Vector3f mMapPosition; // 0x19c
  EGG::Vector3f mMapRotation; // 0x1a8
};
static_assert(sizeof(CtrlRace2DMapObject) == 0x1b4);

//! The icon of a player.
class CtrlRace2DMapCharacter : public CtrlRace2DMapObject {
public:
  CtrlRace2DMapCharacter() {} // 807ea898
  NW4R_UT_RTTI_DECL(CtrlRace2DMapCharacter); // 807ebe6c
  ~CtrlRace2DMapCharacter() override {} // 807ea98c
  void initSelf() override; // 807eaecc
  void onUpdate() override; // 807eb250
  const char* getTypeName() const override; // 807eadf0
  void calculatePosition(const EGG::Vector3f& position,
                         const EGG::Vector3f& rotation,
                         const EGG::Vector3f& offset) override; // 807eb3cc
  const char* getPaneName() const override {
    return "map_icon_0_n";
  } // 807ebe60
  virtual void load(s32 playerId); // 0x60 807eae00

  System::RaceConfig::Player& getPlayer() const {
    return System::RaceConfig::spInstance->mRaceScenario.mPlayers[mPlayerId];
  }

  u8 mPlayerId; // 0x1b4
  nw4r::lyt::Pane* mIcon; // 0x1b8
  nw4r::lyt::Pane* mShadow; // 0x1bc
  nw4r::lyt::Pane* mTeamShadow; // 0x1c0
  nw4r::lyt::Pane* mLight; // 0x1c4 shows where a local player is heading
  Kart::KartObject* mKartObject; // 0x1c8
};
static_assert(sizeof(CtrlRace2DMapCharacter) == 0x1cc);

//! The icon of a big course object, such as the chain chomp.
class CtrlRace2DMapBossObj : public CtrlRace2DMapObject {
public:
  CtrlRace2DMapBossObj() {}
  NW4R_UT_RTTI_DECL(CtrlRace2DMapBossObj); // 807ebe54
  ~CtrlRace2DMapBossObj() override {} // 807eaa28
  void initSelf() override; // 807eba60
  void onUpdate() override; // 807ebd50
  const char* getTypeName() const override; // 807eb9f8
  const char* getPaneName() const override {
    return "map_icon_0_n";
  } // 807ebe48
  virtual void load(Object* object); // 0x60 807eba08

  nw4r::lyt::Pane* mIcon; // 0x1b4
  Object* mObject; // 0x1b8
};
static_assert(sizeof(CtrlRace2DMapBossObj) == 0x1bc);

} // namespace UI
