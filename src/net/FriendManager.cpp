#include "net/FriendManager.hpp"
#include "net/NetManager.hpp"
#include "system/SaveDataManager.hpp"

#include <rk_types.h>
#include <rvl/os/os.h>
#include <string.h>

// DWC friend-list & user-data manager; SaveDataManager layout from mkw-decomp.

extern "C" {
s32 DWC_canChangeFriendList();
void DWC_deleteBuddyFriendData(void* friendData);
s32 DWC_isBuddyFriendData(const void* friendData);
s32 DWC_checkFriendKey(const void* userData, u64 friendKey);
s32 DWC_isValidFriendData(const void* friendData);
s32 DWC_checkUserData(const void* userData);
s32 DWC_checkDirtyFlag(const void* userData);
void DWC_createFriendKeyToken(void* friendData, u64 friendKey);
s32 DWC_isEqualFriendData(const void* lhs, const void* rhs);
void DWC_CreateUserData(void* userData);
void DWC_ClearDirtyFlag(void* userData);
u64 DWC_CreateFriendKey(const void* userData);

void NetManager_updateServersAsync(Net::NetManager* netMgr);
}

namespace Net {

static inline u64 getPendingKey(const u64* arr, u32 i) { return arr[i]; }

struct RawLicenseLayout {
  u32 m_magic;
  u8 _04[0x8cc0 - 0x04];
};
static_assert(sizeof(RawLicenseLayout) == 0x8cc0);

struct RawSaveLayout {
  u8 _00[0x08];
  RawLicenseLayout m_licenses[4];
};

struct LicenseLayout {
  u8 _00[0x8e50];
  DwcFriendEntry m_dwcFriendList[30];
  u8 m_dwcUserData[0x40];
  u8 _8ff8[0x93f0 - 0x8ff8];
};
static_assert(sizeof(LicenseLayout) == 0x93f0);

struct SaveDataManagerLayout {
  u8 _00[0x14];
  RawSaveLayout* m_raw;
  u8 _18[0x36 - 0x18];
  s16 m_currentLicenseId;
  LicenseLayout m_licenses[4];
};

struct LicenseSlot {
  u8 _00[0x8ff0];
  u8 m_dwcUserData[0x40];
  u8 _9030[0x93f0 - 0x9030];
};
static_assert(sizeof(LicenseSlot) == 0x93f0);

static inline const u8* getLicenseDwcUserData(SaveDataManagerLayout* saveMgr,
                                              u8 idx) {
  const LicenseLayout* lic = &saveMgr->m_licenses[idx];
  return lic->m_dwcUserData;
}

static inline SaveDataManagerLayout* getSaveMgr() {
  return reinterpret_cast<SaveDataManagerLayout*>(
      System::SaveDataManager::spInstance);
}

static inline u8* getActiveLicensePtr() {
  SaveDataManagerLayout* saveMgr = getSaveMgr();
  s16 idx = saveMgr->m_currentLicenseId;
  if (idx >= 0) {
    return reinterpret_cast<u8*>(&saveMgr->m_licenses[(u8)idx]);
  }
  return nullptr;
}

} // namespace Net

Net::FriendManager* lbl_1_bss_4A30;

extern "C" void FriendMgr_createInstance() {
  if (lbl_1_bss_4A30 == nullptr) {
    lbl_1_bss_4A30 = new Net::FriendManager();
  }
}

extern "C" void FriendMgr_destroyInstance() {
  if (lbl_1_bss_4A30 != nullptr) {
    delete lbl_1_bss_4A30;
    lbl_1_bss_4A30 = nullptr;
  }
}

extern "C" void FriendMgr_readDataFromRKSYS(Net::FriendManager* self) {
  memcpy(self->m_userData, Net::getActiveLicensePtr() + 0x8fb8,
         sizeof(self->m_userData));
  memcpy(self->m_userDataCopy, Net::getActiveLicensePtr() + 0x8fb8,
         sizeof(self->m_userDataCopy));
  memcpy(self->m_friendList, Net::getActiveLicensePtr() + 0x8e50,
         sizeof(self->m_friendList));
  memcpy(self->m_friendListCopy, Net::getActiveLicensePtr() + 0x8e50,
         sizeof(self->m_friendListCopy));
}

extern "C" void FriendMgr_update(Net::FriendManager* self) {
  using namespace Net;
  OSLockMutex(&self->m_mutex.mutex);
  if (self->m_pendingFriendKeys != nullptr && DWC_canChangeFriendList() != 0) {
    u64 key;
    bool changed = false;
    for (u32 i = 0; i < 30; i++) {
      key = getPendingKey(self->m_pendingFriendKeys, i);
      if (key != 0) {
        if (!DWC_isValidFriendData(&self->m_friendList[i])) {
          s32 slot = self->findEmptyFriendSlot();
          DWC_createFriendKeyToken(&self->m_friendList[slot], key);
          changed = true;
        }
      } else if (DWC_isValidFriendData(&self->m_friendList[i])) {
        DWC_deleteBuddyFriendData(&self->m_friendList[i]);
        NetManager::getInstance()->resetFriendData(i);
        changed = true;
      }
    }
    if (changed && NetManager::getInstance()->isConnectionStateIdleOrInMM()) {
      NetManager_updateServersAsync(NetManager::getInstance());
    }
    self->m_pendingFriendKeys = nullptr;
  }
  memcpy(self->m_userDataCopy, self->m_userData, sizeof(self->m_userDataCopy));
  memcpy(self->m_friendListCopy, self->m_friendList,
         sizeof(self->m_friendListCopy));
  OSUnlockMutex(&self->m_mutex.mutex);
}

extern "C" void FriendMgr_createAccUserData(Net::FriendManager* self) {
  DWC_CreateUserData(self->m_userData);
}

extern "C" bool FriendMgr_checkAccUserData(const Net::FriendManager* self) {
  return DWC_checkUserData(self->m_userData) != 0;
}

extern "C" bool FriendMgr_isAccUserDataDirt(const Net::FriendManager* self) {
  return DWC_checkDirtyFlag(self->m_userDataCopy) != 0;
}

extern "C" void FriendMgr_clearAccUserDataDirtyFlag(Net::FriendManager* self) {
  DWC_ClearDirtyFlag(self->m_userDataCopy);
}

extern "C" u64 FriendMgr_createFriendCode(const Net::FriendManager* self) {
  (void)self;
  Net::SaveDataManagerLayout* saveMgr = Net::getSaveMgr();
  return DWC_CreateFriendKey(
      Net::getLicenseDwcUserData(saveMgr, (u8)saveMgr->m_currentLicenseId));
}

extern "C" void FriendMgr_setCodesForUnusedIdxs(Net::FriendManager* self, u64* friendKeys) {
  using namespace Net;
  if (friendKeys == nullptr) {
    self->m_pendingFriendKeys = nullptr;
    return;
  }
  self->m_pendingFriendKeys = friendKeys;
  if (!NetManager::getInstance()->isTaskThreadIdle()) {
    return;
  }
  u64 key;
  for (u32 i = 0; i < 30; i++) {
    key = getPendingKey(self->m_pendingFriendKeys, i);
    if (key != 0) {
      if (!DWC_isValidFriendData(&self->m_friendList[i])) {
        s32 slot = self->findEmptyFriendSlot();
        DWC_createFriendKeyToken(&self->m_friendList[slot], key);
      }
    } else if (DWC_isValidFriendData(&self->m_friendList[i])) {
      DWC_deleteBuddyFriendData(&self->m_friendList[i]);
    }
  }
  self->m_pendingFriendKeys = nullptr;
}

extern "C" bool FriendMgr_isAvailable(const Net::FriendManager* self) {
  return self->m_pendingFriendKeys == nullptr;
}

extern "C" bool FriendMgr_isBuddyFriend(const Net::FriendManager* self, u32 idx) {
  return DWC_isBuddyFriendData(&self->m_friendListCopy[idx]) != 0;
}

extern "C" bool FriendMgr_isValidFriend(const Net::FriendManager* self,
                            const void* friendData) {
  (void)self;
  return DWC_isValidFriendData(friendData) != 0;
}

extern "C" bool FriendMgr_checkFriendCode(const Net::FriendManager* self,
                            const u64* friendKey) {
  return DWC_checkFriendKey(self->m_userDataCopy, *friendKey) != 0;
}

extern "C" s32 FriendMgr_getFriendIdx(const Net::FriendManager* self,
                           const u64* friendKey) {
  Net::DwcFriendEntry tmp;
  DWC_createFriendKeyToken(&tmp, *friendKey);
  const Net::DwcFriendEntry* entry = self->m_friendListCopy;
  for (u32 i = 0; i < 30; i++, entry++) {
    if (DWC_isEqualFriendData(&tmp, entry) != 0) {
      return i;
    }
  }
  return -1;
}

extern "C" s32 FriendMgr_getFriendCodeLicenseIdx(const Net::FriendManager* self,
                           const u64* friendKey) {
  (void)self;
  for (u32 i = 0; i < 4; i++) {
    if (System::SaveDataManager::spInstance->hasLicense(i)) {
      u64 licKey = DWC_CreateFriendKey(
          Net::getLicenseDwcUserData(Net::getSaveMgr(), (u8)i));
      if (*friendKey == licKey) {
        return i;
      }
    }
  }
  return -1;
}

extern "C" u64 FriendMgr_getLicenseFriendCode(const Net::FriendManager* self, u32 licenseIdx) {
  (void)self;
  Net::SaveDataManagerLayout* saveMgr = Net::getSaveMgr();
  return DWC_CreateFriendKey(
      Net::getLicenseDwcUserData(saveMgr, (u8)licenseIdx));
}

namespace Net {

s32 FriendManager::findEmptyFriendSlot() const {
  for (u32 i = 0; i < 30; i++) {
    if (!DWC_isValidFriendData(&m_friendList[i])) {
      return i;
    }
  }
  return -1;
}

FriendManager::FriendManager() {
  m_pendingFriendKeys = nullptr;
  memset(m_userData, 0, sizeof(m_userData));
  memset(m_userDataCopy, 0, sizeof(m_userDataCopy));
  memset(m_friendList, 0, sizeof(m_friendList));
  memset(m_friendListCopy, 0, sizeof(m_friendListCopy));
  for (u32 i = 0; i < 30; i++) {
    m_unk36c[i] = 0;
  }
}

} // namespace Net
