#include "net/NetManager.hpp"
#include "net/packets/RACEHEADER1.hpp"
#include "net/packets/ROOM.hpp"

#include <rk_types.h>

// Friend-room lifecycle manager wrapping RACEHEADER1Handler & ROOMHandler.

namespace Net {

class FriendRoomManager {
public:
  FriendRoomManager();
  ~FriendRoomManager();
};

} // namespace Net

extern "C" Net::FriendRoomManager* lbl_1_bss_4A08;
Net::FriendRoomManager* lbl_1_bss_4A08;

extern "C" void fn_1_14AFA0() {
  if (lbl_1_bss_4A08 == nullptr) {
    lbl_1_bss_4A08 = new Net::FriendRoomManager();
  }
}

extern "C" void fn_1_14B004() {
  if (lbl_1_bss_4A08 != nullptr) {
    delete lbl_1_bss_4A08;
    lbl_1_bss_4A08 = nullptr;
  }
}

extern "C" void fn_1_14B058() {
  Net::RACEHEADER1Handler::getInstance()->update();
  Net::ROOMHandler::getInstance()->update();
  Net::NetManager::getInstance()->m_shouldUpdateFriendStatus = true;
}

namespace Net {

FriendRoomManager::FriendRoomManager() {
  RACEHEADER1Handler::createInstance();
  ROOMHandler::createInstance();
  NetManager::getInstance()->resetPlayerIdToAidMap();
}

FriendRoomManager::~FriendRoomManager() {
  RACEHEADER1Handler::destroyInstance();
  ROOMHandler::destroyInstance();
}

} // namespace Net
