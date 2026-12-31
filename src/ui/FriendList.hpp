#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/FriendList.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <system/Friend.hpp>
#include <ui/UITypes.hpp>


namespace UI {

class FriendList;

enum FriendListStatus {
    FRIENDLIST_STATUS_NONE = -1, //dcd, not added back etc...
    FRIENDLIST_STATUS_ROOM_HOST = 3,
    FRIENDLIST_STATUS_ROOM_NONHOST = 4,
    FRIENDLIST_STATUS_PUBLIC_VS_WW = 15,
    FRIENDLIST_STATUS_PUBLIC_VS_REGIONAL = 16,

};

class FriendCodesController {
public:
    virtual void update(); //805d31fc vtable 808b8918 copies from FriendList and then calls SetCodes
    virtual void trySaveMgrToRKSYS(); //805d32b8 checks bool at 0x8 and if FriendMgr is ready
    virtual void resetMgrKeys(); //0x10 805d3450 calls RKNet::FriendMgr::SetKeysForUnusedIdxs with keys == nullptr
    virtual void saveMgrToRKSYS(); //0x14 805d331c
    FriendList* mFriendList;
    bool mHasNewData; //0x8
    u8 unk_0x9[0x10 - 0x9];
    u64 mFriendCodes[30]; //0x10
}; //0x100
static_assert(sizeof(FriendCodesController) == 0x100);

class FriendReceiver { //receives data (mii) of a friend that was added (until it has been received, the friend is a ? on the friendlist)
public:

    virtual void trySaveToRKSYS(); //805d3460 vtable 808b8900
    virtual void tryReceiveData(); //0xc 805d34d4 checks bool at 0x8 and if ServerMgr is ready
    virtual void vf_0x10(); //0x10 805d376c
    virtual void saveToRKSYS(); //0x14 805d36bc

    FriendList* mFriendList;
    bool mHasNewData; //0x8
    u8 unk_0x9[0x10 - 0x9];
    RFL::StoreData mRawMii; //0x10
    u8 unk_0x5c[4];
    //args of Friend::SetData
    u32 mR9; //0x60
    u32 mR10; //0x64
    u32 mR5; //0x68
    u16 mR6; //0x6c
    u16 mR7; //0x6e
    u8 mR11; //0x70
    u8 unk_0x71[0x7c - 0x71];
    u32 mFriendIdx; //0x7c
}; //0x80
static_assert(sizeof(FriendReceiver) == 0x80);

class FriendListEntry {
public:
    FriendListEntry(); //805d1f38
    ~FriendListEntry(); //805d1f80
    u64 mFriendCode;
    Friend mFriendInfo; //0x8
    u32 mFriendStatus; //0x1d0 bitfield 1 is friend, 2 = hosting a room, other values unknown (is in a WW etc...?)
    u8 unk_0x1d4[4];
}; //0x1d8
static_assert(sizeof(FriendListEntry) == 0x1d8);

class FriendList {
public:
    FriendList(); //805d1e84
    ~FriendList(); //805d2040
    void init(); //805d20a4
    void update(); //805d2264

    bool hasFriend(const u64& friendCode) const; //805d23d8
    bool isFull() const; //805d22c8
    int getFriendCount() const; //805d24c0
    u32 addFriend(const u64& friendCode); //805d255c returns idx of new friend
    void removeFriend(u32 idx); //805d2700
    u32 getFriendIdx(const u64& friendCode); //805d2778
    const FriendListEntry* getFriendEntry(u32 idx) const; //805d2874
    Friend* getFriend(u32 idx) const; //805d2890
    u32 getFriendStatus(u32 idx) const; //805d28c8 returns -1 if not friend, 0 if slot open, friendStatus otherwise
    bool isFriendStatusLessThan25(u32 idx) const; //805d2900

    void saveToRKSYS(); //805d21b4
    bool isUpdating(); //805d294c whether the codes are being sent or a friend is being received
    void stopSendingFriendCodes(); //805d2990
    void sendFriendCodes(); //805d2968 gives the codes to the friend manager of the network
    void updateStatuses(); //805d2a50
    s32 updateFriendData(u32 aid); //805d2d44 copies what a console has sent about its player, returns the index of the friend or -1

    FriendListEntry mEntries[30];
    FriendCodesController mCodesController;
    FriendReceiver mReceiver;
}; //0x38d0
static_assert(sizeof(FriendList) == 0x38d0);

} // namespace UI
