#pragma once

// DWC friend-list & user-data manager.

#include <rk_types.h>
#include <rvl/os/osMutex.h>
#include "net/NetManager.hpp"

namespace Net {

struct DwcFriendEntry {
  u8 data[0xc];
};
static_assert(sizeof(DwcFriendEntry) == 0xc);

struct FriendManager {
  Mutex m_mutex;
  u8 m_userData[0x40];
  u8 m_userDataCopy[0x40];
  DwcFriendEntry m_friendList[30];
  DwcFriendEntry m_friendListCopy[30];
  u32 m_unk36c[30];
  u64* m_pendingFriendKeys;

  FriendManager();
  ~FriendManager() {}
  s32 findEmptyFriendSlot() const;
};
static_assert(sizeof(FriendManager) == 0x3e8);

} // namespace Net

extern "C" {
extern Net::FriendManager* lbl_1_bss_4A30;

//! Returns the friend code of the current licence.
u64 FriendMgr_createFriendCode(const Net::FriendManager* self);
//! Returns whether the friend code is one that can exist.
bool FriendMgr_checkFriendCode(const Net::FriendManager* self, const u64* friendKey);
//! Returns the licence that has this friend code, or -1.
s32 FriendMgr_getFriendCodeLicenseIdx(const Net::FriendManager* self, const u64* friendKey);
}
