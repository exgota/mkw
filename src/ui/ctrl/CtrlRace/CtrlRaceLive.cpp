#include <ui/ctrl/CtrlRace/CtrlRaceLive.hpp>

#include <net/NetManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>

namespace UI {

static inline s32 getRoomPlayerCount() {
  Net::NetManager* netManager = Net::NetManager::spInstance;
  return netManager->m_matchMakingInfos[netManager->m_currMMInfo].m_playerCount;
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceLive, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceLiveMessage, LayoutUIControl);

const char* CtrlRaceLive::getTypeName() const { return "CtrlRaceLive"; }

void CtrlRaceLive::load() {
  ControlLoader loader(this);
  loader.load("game_image", "Live", "Live", nullptr);
  setMessage(0x539);
}

void CtrlRaceLive::initSelf() { CtrlRaceBase::initSelf(); }

void CtrlRaceLive::onUpdate() {}

const char* CtrlRaceLiveMessage::getTypeName() const {
  return "CtrlRaceLiveMessage";
}

void CtrlRaceLiveMessage::load() {
  ControlLoader loader(this);
  loader.load("game_image", "LiveMessage", "LiveMessage", nullptr);
}

void CtrlRaceLiveMessage::initSelf() {
  switch (getSectionId()) {
  case SECTION_P1_WIFI_VS_LIVEVIEW:
  case SECTION_P2_WIFI_VS_LIVEVIEW:
    mMessageId = 0x53a;
    break;
  case SECTION_P1_WIFI_BT_LIVEVIEW:
  case SECTION_P2_WIFI_BT_LIVEVIEW:
    mMessageId = 0x53b;
    break;
  }
  mPlayerCount = getRoomPlayerCount();
  Text::Info info;
  info.mIntToPass[0] = mPlayerCount;
  setMessage(mMessageId, &info);
  CtrlRaceBase::initSelf();
}

void CtrlRaceLiveMessage::onUpdate() {
  Text::Info info;
  s32 playerCount = getRoomPlayerCount();
  info.mIntToPass[0] = playerCount;
  if (playerCount < 2) {
    playerCount = 2;
  } else if (playerCount > 12) {
    playerCount = 12;
  }
  info.mIntToPass[0] = playerCount;
  if (playerCount != mPlayerCount) {
    setMessage(mMessageId, &info);
    mPlayerCount = info.mIntToPass[0];
  }
}

} // namespace UI
