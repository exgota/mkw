#pragma once

#include <rk_types.h>

// SELECT packet handler; struct layout and method names informed by Pulsar
// (MIT license, Copyright (c) 2023 MelgMKW, GameSource/MarioKartWii/RKNet/SELECT.hpp).

namespace Net {

enum OnlineMode {
  ONLINEMODE_PUBLIC_VS = 1,
  ONLINEMODE_PUBLIC_BATTLE = 2,
  ONLINEMODE_PRIVATE_VS = 3,
  ONLINEMODE_PRIVATE_BATTLE = 4,
};

struct SELECTPlayerData {
  u16 m_prevRaceRank;
  u16 m_sumPoints;
  s8 m_character;
  s8 m_kart;
  s8 m_courseVote;
  u8 m_starRank;
};
static_assert(sizeof(SELECTPlayerData) == 0x8);

struct SELECTPacket {
  u64 m_timeSender;
  u64 m_timeReceived;
  SELECTPlayerData m_playersData[2];
  u32 m_selectId;
  u32 m_battleTypeAndTeams;
  u8 m_playerIdToAidMapping[12];
  s8 m_winningCourse;
  u8 m_phase;
  u8 m_winningVoterAid;
  u8 m_engineClass;
};
static_assert(sizeof(SELECTPacket) == 0x38);

class SELECTHandler {
public:
  static void createInstance(OnlineMode mode);
  static void destroyInstance();

  void initPackets();
  void nop();
  void update();

  u8 getWinningVoter() const;
  s32 getWinningCourse() const;
  u32 getSelectId() const;
  u8 getEngineClass() const;
  u32 getBattleType() const;
  const u8* getPlayerIdToAidMapping() const;
  s32 getCharacterId(u8 aid, u32 hudSlotId) const;
  s32 getKartId(u8 aid, u32 hudSlotId) const;
  s32 getCourseVote(u8 aid, u32 hudSlotId) const;
  const SELECTPlayerData* getPlayerData(u8 aid, u32 hudSlotId) const;
  u8 getStarRank(u8 aid, u32 hudSlotId) const;
  u32 getTeam(u32 aid, u32 hudSlotId) const;

  bool hasAllSELECTPackets() const;
  bool isPrepared() const;
  void setPlayerData(s32 character, s32 kart, s32 courseVote, u32 hudSlotId,
                     u8 starRank);

  static SELECTHandler* getInstance() { return spInstance; }

private:
  SELECTHandler(OnlineMode mode);
  ~SELECTHandler();

  void resetSendPacket();
  void resetReceivedPackets();
  void resetPacket(SELECTPacket& packet);
  void resetPlayerData(SELECTPlayerData* playersData);
  void handleReceivedPacketTimes(u8 aid);
  bool hasBattleTypeAndTeams() const;
  bool isTrackDecided() const;
  bool everyoneHasAccurateRaceSettings() const;
  bool everyoneHasVoted() const;
  bool everyoneHasAccurateAidPidMap() const;
  void clearRH1ReceivedBuffers();
  void prepareAndExportSELECTandUSER();
  void importNewPackets();
  void preparePacket(u8 destAid, u64 now);
  void processNewPacketVoting();
  void decideBattleTypeAndTeams();
  void generateOwnSelectId();
  void decideEngineClass();
  void decideTrack();
  void allocatePlayerIdsToAids();
  bool hasMatchingPlayerIdToAid(const u8* lhs, const u8* rhs) const;
  void decidePublicTeams(u32& teams);
  void decidePrivateTeams(u32& teams);

  OnlineMode m_mode;
  SELECTPacket m_sendPacket;
  SELECTPacket m_recvPackets[12];
  u8 m_lastSentToAid;
  u64 m_lastSentTime;
  u64 m_lastRecvTimes[12];
  u64 m_delaysFromPredictedRecvTimes[12];
  u32 m_delayCounts[12];
  u32 m_hasNewSELECT;
  u32 m_hasNewRH1;
  u32 m_aidsWithAccurateRaceSettings;
  u32 m_aidsWithAccurateAidPidMap;
  u32 m_aidsThatHaveVoted;
  u32 _3f4;

  static SELECTHandler* spInstance;
};
static_assert(sizeof(SELECTHandler) == 0x3f8);

} // namespace Net
