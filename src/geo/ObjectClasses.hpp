#pragma once

#include "geo/ObjExternKcl.hpp"
#include "geo/ObjVolcanoPiece.hpp"
#include "geo/ObjPsea.hpp"
#include "geo/ObjStickLift.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/course/ObjHeyho2.hpp"
#include "geo/course/ObjItembox.hpp"
#include "geo/course/ObjMiiStatue.hpp"
#include "geo/course/ObjPylon01.hpp"
#include "geo/course/ObjScreen.hpp"
#include "geo/course/ObjVeniceNami.hpp"

// Every course object class that MapObjManager::createObject can build.
// Only the constructor and the size are given here. When a class gets its own header,
// remove its line and include that header instead.

#define DECLARE_OBJECT(name, size)                      \
  class name : public ObjectCollidable {                \
  public:                                               \
    explicit name(const System::MapdataGeoObj& gobj);   \
    u8 _b0[size - 0xb0];                                \
  }

// Some constructors have a second argument that createObject always leaves at zero
#define DECLARE_OBJECT_ARG(name, size)                          \
  class name : public ObjectCollidable {                        \
  public:                                                       \
    explicit name(const System::MapdataGeoObj& gobj, u32 unused = 0);  \
    u8 _b0[size - 0xb0];                                        \
  }

DECLARE_OBJECT(ObjFlamePole, 0x1cc); // 8067E6F4
DECLARE_OBJECT(ObjSandcone, 0x1a8); // 80686F84
DECLARE_OBJECT(ObjGndSphere, 0xfc); // 80687E24
DECLARE_OBJECT(ObjGndTrapezoid, 0xe4); // 806882A0
DECLARE_OBJECT(ObjGndWave1, 0xfc); // 8068B984
DECLARE_OBJECT(ObjGndWave2, 0x104); // 8068BDCC
DECLARE_OBJECT(ObjGndWave3, 0x118); // 8068C234
DECLARE_OBJECT(ObjGndWave4, 0xfc); // 8068C9D8
DECLARE_OBJECT(ObjBasabasa, 0xd4); // 806B70D0
DECLARE_OBJECT(ObjCarA, 0x138); // 806B7710
DECLARE_OBJECT(ObjChoropu, 0x184); // 806B96A0
DECLARE_OBJECT(ObjCow, 0xc0); // 806BEB54
DECLARE_OBJECT_ARG(ObjCruiser, 0xb8); // 806BF4C8
DECLARE_OBJECT_ARG(ObjDemoEf, 0xb4); // 806BF7FC
DECLARE_OBJECT_ARG(ObjKamifubuki, 0xb8); // 806BF958
DECLARE_OBJECT(ObjDonkyCannon, 0xf0); // 806BFB14
DECLARE_OBJECT_ARG(ObjLeafEffect, 0xc4); // 806C085C
// 806C0F30
class ObjFireSnake : public ObjectCollidable {
public:
  explicit ObjFireSnake(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
  u8 _b0[0x54c - 0xb0];
};
DECLARE_OBJECT(ObjFireSnakeV, 0x55c); // 806C2B70
DECLARE_OBJECT(ObjFlag, 0xb8); // 806C35A8
DECLARE_OBJECT(ObjFlagBlend, 0xb4); // 806C3944
DECLARE_OBJECT(ObjFlamePoleV, 0x114); // 806C3AA4
DECLARE_OBJECT_ARG(ObjFlash, 0xbc); // 806C48A8
class ObjHwanwan : public ObjectCollidable {
public:
  explicit ObjHwanwan(const System::MapdataGeoObj& gobj, u32 linkCount = 0, const char* debugName = nullptr);
  u8 _b0[0xd4 - 0xb0];
};
DECLARE_OBJECT(ObjHanachan, 0x13c); // 806C8A5C
DECLARE_OBJECT(ObjBossHanachan, 0x240); // 806CCE90
DECLARE_OBJECT(ObjHeyho, 0x17c); // 806CE828
DECLARE_OBJECT(ObjHeyhoBallGBA, 0x134); // 806D02C4
DECLARE_OBJECT(ObjHeyhoShipGBA, 0xf4); // 806D18FC
DECLARE_OBJECT_ARG(ObjEnvKarehaUp, 0xb8); // 806D5C74
namespace Objects {
DECLARE_OBJECT(HighwayCar, 0x234); // 806D5EE4
} // namespace Objects
typedef Objects::HighwayCar ObjHighwayCar;
DECLARE_OBJECT_ARG(ObjKoopaFigure64, 0xd4); // 806DA914
namespace Objects {
DECLARE_OBJECT(Kuribo, 0x14c); // 806DB184
} // namespace Objects
typedef Objects::Kuribo ObjKuribo;
DECLARE_OBJECT(ObjBalloon, 0xd4); // 806DD2D8
class ObjOilSFC : public ObjectCollidable {
public:
  explicit ObjOilSFC(const System::MapdataGeoObj& gobj, const char* debugName = nullptr);
};
DECLARE_OBJECT(ObjSound, 0xb8); // 806DDCB0
DECLARE_OBJECT(ObjSunDS, 0x100); // 806DDDD8
DECLARE_OBJECT_ARG(ObjTaimatsu, 0xb8); // 806DE7FC
DECLARE_OBJECT(ObjTruckChimSmk, 0xd0); // 806DEB40
DECLARE_OBJECT_ARG(ObjTruckChimSmkW, 0xc8); // 806DF7D0
DECLARE_OBJECT(ObjTruckWagon, 0xcc); // 806E206C
DECLARE_OBJECT(ObjVolcanoBall, 0xd8); // 806E3458
DECLARE_OBJECT_ARG(ObjVolsmk, 0xbc); // 806E3A8C
DECLARE_OBJECT(ObjWanwan, 0x550); // 806E4224
DECLARE_OBJECT(ObjPoihana, 0x374); // 8074816C
DECLARE_OBJECT(ObjAlarm, 0xb8); // 807519C8
DECLARE_OBJECT(ObjBGteresaSFC, 0x10c); // 80751C2C
DECLARE_OBJECT(ObjBTeresa, 0xc0); // 80753B34
DECLARE_OBJECT(ObjBegomanSpike, 0x1d8); // 80754104
DECLARE_OBJECT(ObjBegomanManager, 0xe8); // 80757E90
DECLARE_OBJECT(ObjSanboBig, 0x15c); // 80758BDC
DECLARE_OBJECT(ObjBoble, 0x124); // 8075DB3C
DECLARE_OBJECT(ObjDemoJugemu, 0xbc); // 8075E78C
DECLARE_OBJECT(ObjDossunc, 0xb8); // 8075EAFC
DECLARE_OBJECT(ObjDossun, 0x150); // 80764510
DECLARE_OBJECT(ObjEpropeller, 0x170); // 80764CC8
DECLARE_OBJECT(ObjDKship64, 0xd4); // 80765C94
DECLARE_OBJECT(ObjKarehayama, 0xc8); // 80766F4C
DECLARE_OBJECT(ObjFireBar, 0xe4); // 807678F4
DECLARE_OBJECT(ObjFireRing, 0xe8); // 80767FF4
DECLARE_OBJECT(ObjHanabi, 0xb8); // 807689EC
DECLARE_OBJECT(ObjVeniceGondola, 0xc8); // 80768D20
DECLARE_OBJECT(ObjHoneBall, 0xd8); // 8076B554
DECLARE_OBJECT(ObjWItembox, 0xc8); // 8076C85C
DECLARE_OBJECT(ObjWItemboxline, 0xdc); // 8076D044
DECLARE_OBJECT(ObjDKrockGC, 0x110); // 8076F2E0
DECLARE_OBJECT(ObjKoopaBall, 0x130); // 80770384
DECLARE_OBJECT(ObjKoopaFigure, 0xbc); // 80771FB0
DECLARE_OBJECT(ObjMiiSign, 0xb4); // 80772704
DECLARE_OBJECT(ObjRhMiiKanban, 0xb4); // 80772C7C
DECLARE_OBJECT(ObjShMiiObj, 0xb4); // 807730D4
DECLARE_OBJECT(ObjMiiposter, 0xb4); // 807736C8
DECLARE_OBJECT(ObjMiiKanban, 0xb4); // 80773930
DECLARE_OBJECT(ObjMonte, 0xdc); // 80773C5C
DECLARE_OBJECT(ObjPakkunF, 0xe8); // 807743A4
DECLARE_OBJECT(ObjPenguinS, 0xec); // 80775E60
DECLARE_OBJECT(ObjPenguinM, 0xd8); // 8077708C
DECLARE_OBJECT(ObjPenguinL, 0xd8); // 80777130
DECLARE_OBJECT(ObjPress, 0xf4); // 80777564
DECLARE_OBJECT(ObjPuchiPakkun, 0xd0); // 807787F0
DECLARE_OBJECT(ObjRParasol, 0xd8); // 8077902C
DECLARE_OBJECT(ObjSanbo, 0x108); // 80779F3C
DECLARE_OBJECT(ObjSeagull, 0xc4); // 8077BD80
DECLARE_OBJECT(ObjSinItembox, 0xe4); // 8077CEC8
DECLARE_OBJECT(ObjInseki, 0xe8); // 8077D27C
DECLARE_OBJECT(ObjSteam, 0xc0); // 8077D4E4
DECLARE_OBJECT(ObjFall, 0xbc); // 8077D9D8
DECLARE_OBJECT(ObjWWoodbox, 0xc8); // 8077DF24
DECLARE_OBJECT(ObjWoodbox, 0xc8); // 8077E5E4
DECLARE_OBJECT(ObjAirblock, 0xd4); // 807F9388
DECLARE_OBJECT(ObjAurora, 0x154); // 807FAB58
DECLARE_OBJECT(ObjBeltEasy, 0xb4); // 807FC578
DECLARE_OBJECT(ObjBeltCrossing, 0xb4); // 807FC764
DECLARE_OBJECT(ObjBeltCurveA, 0xf8); // 807FC90C
DECLARE_OBJECT(ObjBulldozer, 0x1ac); // 807FD938
DECLARE_OBJECT(ObjCrane, 0x13c); // 807FE658
DECLARE_OBJECT(ObjPillar, 0x190); // 807FED80
DECLARE_OBJECT_ARG(ObjEscalator, 0x18c); // 807FFB20
DECLARE_OBJECT(ObjEscalatorGroup, 0xd0); // 8080178C
DECLARE_OBJECT(ObjBblock, 0x17c); // 80803D40
DECLARE_OBJECT(ObjTuribashi, 0x150); // 80805A4C
DECLARE_OBJECT(ObjKinokoUd, 0x15c); // 80807950
DECLARE_OBJECT(ObjKinokoBend, 0x168); // 80807B7C
DECLARE_OBJECT(ObjAmi, 0x11c); // 80807ED0
DECLARE_OBJECT(ObjTownBridge, 0x168); // 80809448
DECLARE_OBJECT(ObjQuicksand, 0x118); // 8080DED0
DECLARE_OBJECT(ObjRmRing1, 0x158); // 80811E48
DECLARE_OBJECT(ObjTwistedWay, 0x10c); // 80813BD4
DECLARE_OBJECT(ObjHasi, 0x154); // 808166D0
DECLARE_OBJECT(ObjSaku, 0x110); // 80817924
DECLARE_OBJECT(ObjVolcanoRock1, 0x170); // 8081A198
DECLARE_OBJECT(ObjCasinoRoulette, 0x9b8); // 8086AC20
namespace Objects {
DECLARE_OBJECT(WLwallGC, 0x170); // 8086BC1C
} // namespace Objects
typedef Objects::WLwallGC ObjWLwallGC;
DECLARE_OBJECT(ObjStarGate, 0x124); // 8086C68C
DECLARE_OBJECT(ObjCrab, 0x180); // 8088344C
DECLARE_OBJECT(ObjCruiserR, 0xec); // 80886574
DECLARE_OBJECT(ObjMoray, 0xb4); // 80887A58
DECLARE_OBJECT(ObjPukupuku, 0xe8); // 80889744
DECLARE_OBJECT(ObjTwanwan, 0x1a8); // 8088A3B0

/// The ghost blocks of SNES Ghost Valley 2
class ObjObakeblock : public GeoObj::ObjDrivable {
public:
  explicit ObjObakeblock(const System::MapdataGeoObj& gobj); // 8080B0D8
  void addBlock(const System::MapdataGeoObj& gobj);          // 8080B244
  virtual void loadCollision();
  virtual void updateCollision();
  virtual void updateCurrentCollisionScale(); // 0xb4
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  u8 _b0[0xf264 - sizeof(GeoObj::ObjDrivable)];
};

// Objects without a GOBJ entry that control others of their course
#define DECLARE_MANAGER(name, size)        \
  class name : public ObjectCollidable {   \
  public:                                  \
    name();                                \
    u8 _b0[size - 0xb0];                   \
  }

DECLARE_MANAGER(HeyHoShipManager, 0xcc); // 806D2368
namespace Objects {
DECLARE_MANAGER(HighwayManager, 0x12c); // 806D2908
} // namespace Objects
typedef Objects::HighwayManager HighwayManager;
DECLARE_MANAGER(ObjSunDSManager, 0xc0); // 806DE624
class BegomanManager : public ObjectCollidable {
public:
  BegomanManager(); // 807578D8
};

#undef DECLARE_MANAGER
#undef DECLARE_OBJECT
#undef DECLARE_OBJECT_ARG
