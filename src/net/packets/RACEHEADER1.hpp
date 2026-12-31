#pragma once

#include "system/ResourceManager.hpp"

#include <rk_types.h>

// RACEHEADER1 packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/RH1.hpp).

namespace Net {

struct RACEHEADER1Packet {
  u32 m_timer;
  u32 m_selectId;
  u32 m_teams;
  u16 m_lagFrames;
  u16 m_kartAndChar[2];
  s16 m_countdownTime;
  u8 m_starRank[2];
  u8 m_courseId;
  u8 m_unk17;
  u8 m_playerIdToAidMapping[12];
  u8 m_engineClass;
  u8 _25[3];
};
static_assert(sizeof(RACEHEADER1Packet) == 0x28);

struct RACEHEADER1Data {
  u32 m_timer;
  s32 m_kartIds[2];
  s32 m_charIds[2];
  System::CourseId m_courseId;
  u32 m_teams;
  u32 m_selectId;
  u8 m_playerIdToAidMapping[12];
  u8 m_engineClass;
  u8 m_starRank[2];
  u8 _2f;
};
static_assert(sizeof(RACEHEADER1Data) == 0x30);

class RACEHEADER1Handler {
public:
  static void createInstance();
  static void destroyInstance();

  void setPrepared();
  //! The matching does not start again when all others leave.
  void endMatching() { m_unk1 = true; }
  void reset();
  void update();
  void resetAid(u8 aid);

  bool courseValid();
  s32 getKartId(u8 aid, u32 hudSlotId) const;
  s32 getCharId(u8 aid, u32 hudSlotId) const;
  u32 getTeam(u8 aid, u8 hudSlotId) const;
  u8 getStarRank(u8 aid, u8 hudSlotId) const;
  s32 getCourseId() const;
  u32 getBattleType() const;
  u32 getPlayerCount() const;
  u32 getSelectId() const;
  s32 getEngineClass() const;
  const u8* getPlayerIdToAidMapping() const;

  static RACEHEADER1Handler* getInstance() { return spInstance; }

private:
  RACEHEADER1Handler();
  ~RACEHEADER1Handler();

  inline bool courseValidImpl();
  inline s32 getCourseIdImpl() const;
  inline const u8* getPlayerIdToAidMappingImpl() const;

  void resetAllData();
  void resetData(u8 aid);
  void exportPackets();
  void importNewPackets();
  bool hasAllValidRH1() const;
  void exportDefaultPacket1(u8 aid);
  void exportDefaultPacket2(u8 aid);

  bool m_prepared;
  bool m_unk1;
  u32 m_hasNewRH1;
  u32 m_hasNewValidRH1;
  u32 m_unkC;
  u8 m_lastSentAid;
  u64 m_lastSendTime;
  RACEHEADER1Data m_RH1Datas[12];

  static RACEHEADER1Handler* spInstance;
};
static_assert(sizeof(RACEHEADER1Handler) == 0x260);

} // namespace Net
