// The list of thirty friends of the current licence, and the two jobs that keep it up to date:
// sending the friend codes to the server and reading friend messages from the Wii message board.
// Class layouts adapted from Pulsar (MIT)
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef short s16;
typedef int s32;

enum { FRIEND_COUNT = 30, LAST_FRIEND = FRIEND_COUNT - 1 };

struct RawMii {
    u8 data[0x4c];
};

struct FriendData {
    void* vtable;   // 0x00
    u8 pad04[4];
    u64 friendCode; // 0x08
    u64 console;    // 0x10
    u16 flags;      // 0x18, 1 used, 2 not confirmed yet
    u8 pad1a[4];
    u16 raceRating;   // 0x1e
    u16 battleRating; // 0x20
    RawMii mii;     // 0x22
    u8 pad6e[2];
    u32 country;    // 0x70
    u16 longitude;  // 0x74
    u16 latitude;   // 0x76
    u8 pad78[0x150];
}; // 0x1c8

struct FriendListEntry {
    u64 friendCode;  // 0x000
    FriendData data; // 0x008
    s32 status;      // 0x1d0
};                   // 0x1d8

struct FriendList;

// a job that runs in the background until it is done or stopped
struct FriendJob {
    virtual void start();
    virtual void calc();
    virtual void stop();
    virtual void finish();
    FriendList* list; // 0x04
    u8 active;        // 0x08
};

struct FriendCodesSender {
    void* vtable;                // 0x00
    FriendList* list;            // 0x04
    u8 active;                   // 0x08
    u64 friendCodes[FRIEND_COUNT]; // 0x10
}; // 0x100

struct FriendReceiver {
    void* vtable;      // 0x00
    FriendList* list;  // 0x04
    u8 active;         // 0x08
    u8 pad09[7];
    RawMii mii;        // 0x10
    u8 pad5c[4];
    u64 console;       // 0x60
    u32 country;       // 0x68
    u16 longitude;     // 0x6c
    u16 latitude;      // 0x6e
    u8 region;         // 0x70
    u8 pad71[7];
    u8 changed;        // 0x78
    u8 pad79[3];
    s32 index;         // 0x7c
}; // 0x80

struct FriendList {
    FriendListEntry entries[FRIEND_COUNT]; // 0x0000
    FriendCodesSender sender;              // 0x3750
    FriendReceiver receiver;               // 0x3850
};

struct License {
    u8 pad0000[0x59d0];
    u8 friends[FRIEND_COUNT][0x1c0]; // 0x59d0
    u8 dwcData[0x168];               // 0x8e50
    u8 pad8fb8[0x3e1];
    u8 friendsChanged;               // 0x9399
    u8 pad939a[0x56];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};

struct SectionMgr {
    u8 pad00[0x90];
    void* saveGhostManager; // 0x90
};

struct FriendStatus {
    u8 pad0[3];
    u8 playerCount; // 0x3
    u8 pad4[8];
};

struct NetManager {
    u8 pad0000[0x25f0];
    FriendStatus friends[FRIEND_COUNT]; // 0x25f0
    u8 friendCodesSent;                 // 0x2758
};

// what every player in the room sends about themselves
struct NetUser {
    u64 console;      // 0x00
    u64 friendCode;   // 0x08
    u32 country;      // 0x10
    u16 longitude;    // 0x14
    u16 latitude;     // 0x16
    u16 raceRating;   // 0x18
    u16 battleRating; // 0x1a
    u8 region;        // 0x1c
    u8 pad1d[0xa3];
}; // 0xc0

struct UserHandler {
    u8 pad000[0x168];
    NetUser users[11]; // 0x168
    u8 pad9a8[0x20];
    u8 miis[0x18];     // 0x9c8
    u32 received;      // 0x9e0, one bit per player
};

extern "C" {
extern void* spInstance__Q26System10MiiManager;
extern u8* lbl_1_bss_4A30;
extern void* ptr_Nwc24Manager__6System;
extern u8* spInstance__Q23Net10NetManager;
extern UserHandler* spInstance__Q23Net11USERHandler;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern u8 __vt__Q26System6Friend[];
extern void* lbl_1_data_5D30[6] __attribute__((aligned(8)));
extern void* lbl_1_data_5D48[12];

void __construct_array(void*, void (*)(), void (*)(), u32, u32);
void __destroy_arr(void*, void (*)(), u32, u32);
void* memset(void*, int, u32);
void* memcpy(void*, const void*, u32);
void OSSleepTicks(u64);

void load__Q26System6FriendFRCQ26System9RawFriend(FriendData*, const void*);
void store__Q26System6FriendCFPQ26System9RawFriend(const FriendData*, void*);
void init__Q26System6FriendFUcPCUx(FriendData*, u8, const u64*);
void setPlayer__Q26System6FriendFRCQ26System6RawMiiUlUsUsUxUc(FriendData*, const RawMii*, u32, u16, u16, u64, u8);
void readPacket__Q26System10MiiManagerFP12RFLStoreDataPCvUsUl(void*, RawMii*, void*, s32, s32);
s32 isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(void*);
u32 getFriendJoinableStatus__Q23Net10NetManagerCFUl(void*, u32);
void FriendMgr_setCodesForUnusedIdxs(void*, const u64*);
s32 FriendMgr_isAvailable(void*);
s32 FriendMgr_isBuddyFriend(void*, s32);
s32 ServerMgr_getServerState(void*);
s32 ServerMgr_getState(void*);
s32 ServerMgr_getError(void*);
void ServerMgr_update(void*);
void fn_1_15B064(void*);
void fn_1_163F20(void*, const FriendListEntry*, RawMii*, s32);
void showMemoryError__Q22UI14RKSYSRequesterFv(void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);

FriendListEntry* FriendListEntry_construct(FriendListEntry* self);
FriendListEntry* FriendListEntry_destroy(FriendListEntry* self, int flag);
void FriendList_updateStatuses(FriendList* self);
}

static inline License* getCurrentLicense() {
    SaveDataManager* save = spInstance__Q26System15SaveDataManager;
    s16 index = save->currentLicense;
    if (index >= 0) return &save->licenses[(u8)index];
    return 0;
}

// 0 empty, 1 waiting for the other player, 2 friends
static inline s32 getFriendType(u16 flags) {
    if ((flags & 1) == 0) return 0;
    s32 type = 2;
    if ((flags & 2) != 0) type = 1;
    return type;
}

static inline u16 clampRating(u16 rating) {
    if (rating > 9999) rating = 9999;
    if (rating < 1) rating = 1;
    return rating;
}

extern "C" {

/* __ct__Q22UI10FriendListFv: FriendList::FriendList */
FriendList* __ct__Q22UI10FriendListFv(FriendList* self) {
    __construct_array(self->entries, (void (*)())FriendListEntry_construct, (void (*)())FriendListEntry_destroy, sizeof(FriendListEntry), FRIEND_COUNT);
    self->sender.list = self;
    self->sender.active = 0;
    self->sender.vtable = lbl_1_data_5D48;
    self->receiver.list = self;
    self->receiver.active = 0;
    self->receiver.vtable = lbl_1_data_5D30;
    return self;
}

/* fn_1_C1B44: FriendJob::~FriendJob */
FriendJob* fn_1_C1B44(FriendJob* self, int flag) {
    if (self != 0 && flag > 0) ::operator delete(self);
    return self;
}

/* FriendListEntry_construct: FriendListEntry::FriendListEntry */
FriendListEntry* FriendListEntry_construct(FriendListEntry* self) {
    self->data.vtable = __vt__Q26System6Friend;
    memset(&self->data.friendCode, 0, 0x1c0);
    return self;
}

/* FriendListEntry_destroy: FriendListEntry::~FriendListEntry */
FriendListEntry* FriendListEntry_destroy(FriendListEntry* self, int flag) {
    if (self != 0 && flag > 0) ::operator delete(self);
    return self;
}

/* fn_1_C1C0C: FriendCodesSender::~FriendCodesSender */
FriendCodesSender* fn_1_C1C0C(FriendCodesSender* self, int flag) {
    if (self != 0 && flag > 0) ::operator delete(self);
    return self;
}

/* fn_1_C1C4C: FriendReceiver::~FriendReceiver */
FriendReceiver* fn_1_C1C4C(FriendReceiver* self, int flag) {
    if (self != 0 && flag > 0) ::operator delete(self);
    return self;
}

/* __dt__Q22UI10FriendListFv: FriendList::~FriendList */
FriendList* __dt__Q22UI10FriendListFv(FriendList* self, int flag) {
    if (self != 0) {
        __destroy_arr(self->entries, (void (*)())FriendListEntry_destroy, sizeof(FriendListEntry), FRIEND_COUNT);
        if (flag > 0) ::operator delete(self);
    }
    return self;
}

/* init__Q22UI10FriendListFv: reads the friends from the save file */
void init__Q22UI10FriendListFv(FriendList* self) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        FriendListEntry* entry = &self->entries[i];
        load__Q26System6FriendFRCQ26System9RawFriend(&entry->data, getCurrentLicense()->friends[(u16)i]);
        if ((entry->data.flags & 1) != 0) {
            memcpy(&entry->friendCode, &entry->data.friendCode, sizeof(u64));
            if (getFriendType(entry->data.flags) == 2 && FriendMgr_isBuddyFriend(lbl_1_bss_4A30, i) != 0) {
                entry->status = 1;
            } else {
                entry->status = 0;
            }
        } else {
            entry->friendCode = 0;
            entry->status = -1;
        }
    }
}

/* saveToRKSYS__Q22UI10FriendListFv: writes the friends to the save file */
void saveToRKSYS__Q22UI10FriendListFv(FriendList* self) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        store__Q26System6FriendCFPQ26System9RawFriend(&self->entries[i].data, getCurrentLicense()->friends[(u16)i]);
    }
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
}

/* update__Q22UI10FriendListFv: FriendList::calc */
void update__Q22UI10FriendListFv(FriendList* self) {
    if (self->sender.active) ((FriendJob*)&self->sender)->calc();
    if (self->receiver.active) ((FriendJob*)&self->receiver)->calc();
}

/* isFull__Q22UI10FriendListCFv: whether every entry is in use */
bool isFull__Q22UI10FriendListCFv(FriendList* self) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode == 0) return false;
    }
    return true;
}

/* hasFriend__Q22UI10FriendListCFRCUx: whether this friend code is in the list */
bool hasFriend__Q22UI10FriendListCFRCUx(FriendList* self, const u64* friendCode) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode == *friendCode) return true;
    }
    return false;
}

/* FriendList_getFriendCount: the number of friends */
u32 FriendList_getFriendCount(FriendList* self) {
    u32 count = 0;
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode != 0) count++;
    }
    return count;
}

/* addFriend__Q22UI10FriendListFRCUx: adds a friend to the first free entry */
s32 addFriend__Q22UI10FriendListFRCUx(FriendList* self, const u64* friendCode) {
    s32 index = -1;
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode == 0) {
            index = i;
            break;
        }
    }
    self->entries[index].friendCode = *friendCode;
    init__Q26System6FriendFUcPCUx(&self->entries[index].data, (u8)index, friendCode);
    self->entries[index].status = 0;
    return index;
}

/* FriendList_removeFriend: removes a friend */
void FriendList_removeFriend(FriendList* self, u32 index) {
    if (index > LAST_FRIEND) return;
    if (self->entries[index].friendCode == 0) return;
    self->entries[index].friendCode = 0;
    memset(&self->entries[index].data.friendCode, 0, 0x1c0);
    self->entries[index].status = -1;
}

/* FriendList_getFriendIdx: the entry with this friend code, or -1 */
s32 FriendList_getFriendIdx(const FriendList* self, const u64* friendCode) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode == *friendCode) return i;
    }
    return -1;
}

/* FriendList_getFriendEntry: FriendList::getEntry */
FriendListEntry* FriendList_getFriendEntry(FriendList* self, u32 index) {
    if (index <= LAST_FRIEND) return &self->entries[index];
    return 0;
}

/* getFriend__Q22UI10FriendListCFUl: FriendList::getFriend */
FriendData* getFriend__Q22UI10FriendListCFUl(FriendList* self, u32 index) {
    if (index <= LAST_FRIEND) {
        if (self->entries[index].friendCode != 0) return &self->entries[index].data;
        return 0;
    }
    return 0;
}

/* FriendList_getFriendStatus: FriendList::getStatus */
s32 FriendList_getFriendStatus(FriendList* self, u32 index) {
    if (index <= LAST_FRIEND) {
        if (self->entries[index].friendCode != 0) return self->entries[index].status;
        return -1;
    }
    return -1;
}

/* FriendList_isFriendStatusLessThan25: whether the friend is online */
bool FriendList_isFriendStatusLessThan25(FriendList* self, u32 index) {
    if (index <= LAST_FRIEND) {
        FriendListEntry* entry = &self->entries[index];
        if (entry->friendCode != 0) {
            if (entry->status < 1 || entry->status > 26) return false;
            return true;
        }
    }
    return false;
}

/* isUpdating__Q22UI10FriendListFv: whether one of the jobs is running */
u8 isUpdating__Q22UI10FriendListFv(FriendList* self) {
    if (self->sender.active) return 1;
    return self->receiver.active;
}

static inline void startJob(FriendJob* job) {
    if (job->active) return;
    job->active = 1;
    job->start();
}

static inline void stopJob(FriendJob* job) {
    if (job->active) {
        job->stop();
        job->active = 0;
    }
}

static inline void finishJob(FriendJob* job) {
    if (job->active) {
        job->finish();
        job->active = 0;
    }
}

/* sendFriendCodes__Q22UI10FriendListFv: starts sending the friend codes */
void sendFriendCodes__Q22UI10FriendListFv(FriendList* self) {
    startJob((FriendJob*)&self->sender);
}

/* stopSendingFriendCodes__Q22UI10FriendListFv: stops sending the friend codes */
void stopSendingFriendCodes__Q22UI10FriendListFv(FriendList* self) {
    stopJob((FriendJob*)&self->sender);
}

/* fn_1_C2628: starts reading friend messages */
void fn_1_C2628(FriendList* self) {
    startJob((FriendJob*)&self->receiver);
}

/* fn_1_C2650: stops reading friend messages */
void fn_1_C2650(FriendList* self) {
    stopJob((FriendJob*)&self->receiver);
}

/* FriendList_updateStatuses: FriendList::UpdateStatuses */
void FriendList_updateStatuses(FriendList* self) {
    FriendListEntry* f = self->entries;
    for (s32 i = 0; i < FRIEND_COUNT; f++, i++) {
        if (f->friendCode == 0) {
            f->status = -1;
            continue;
        }
        if (getFriendType(f->data.flags) != 2 || FriendMgr_isBuddyFriend(lbl_1_bss_4A30, i) == 0) {
            f->status = 0;
            continue;
        }
        if (isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(spInstance__Q23Net10NetManager) == 0) {
            f->status = 1;
            continue;
        }
        switch (getFriendJoinableStatus__Q23Net10NetManagerCFUl(spInstance__Q23Net10NetManager, i)) {
        case 1: f->status = 1; break;
        case 2: f->status = 2; break;
        case 3: f->status = 3; break;
        case 5: f->status = 0x15; break;
        case 6: f->status = 0x17; break;
        case 7: f->status = 0x19; break;
        case 8: f->status = 0x16; break;
        case 9: f->status = 0x18; break;
        case 10: f->status = 0x1a; break;
        case 11:
            switch (((NetManager*)spInstance__Q23Net10NetManager)->friends[(u32)i].playerCount) {
            case 0: f->status = 5; break;
            case 1: f->status = 6; break;
            case 2: f->status = 7; break;
            case 3: f->status = 8; break;
            default: f->status = 2; break;
            }
            break;
        case 4: f->status = 4; break;
        case 12:
            switch (((NetManager*)spInstance__Q23Net10NetManager)->friends[(u32)i].playerCount) {
            case 0: f->status = 9; break;
            case 1: f->status = 10; break;
            case 2: f->status = 11; break;
            default: f->status = 12; break;
            }
            break;
        case 13:
            switch (((NetManager*)spInstance__Q23Net10NetManager)->friends[(u32)i].playerCount) {
            case 0: f->status = 13; break;
            case 1: f->status = 14; break;
            case 2: f->status = 15; break;
            case 3: f->status = 16; break;
            default: f->status = 2; break;
            }
            break;
        case 14:
            switch (((NetManager*)spInstance__Q23Net10NetManager)->friends[(u32)i].playerCount) {
            case 0: f->status = 17; break;
            case 1: f->status = 18; break;
            case 2: f->status = 19; break;
            default: f->status = 20; break;
            }
            break;
        case 0:
        default:
            f->status = 2;
            break;
        }
    }
}

static inline s32 findFriend(const FriendList* self, u64 friendCode) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (self->entries[i].friendCode == friendCode) return i;
    }
    return -1;
}

static inline const NetUser* getUser(u32 aid) {
    return &spInstance__Q23Net11USERHandler->users[aid];
}

/* updateFriendData__Q22UI10FriendListFUl: FriendList::UpdateFriendData */
s32 updateFriendData__Q22UI10FriendListFUl(FriendList* self, u32 aid) {
    if (isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(spInstance__Q23Net10NetManager) == 0) {
        return -1;
    }
    u8* net = spInstance__Q23Net10NetManager;
    u32 bit = 1u << aid;
    u8* room = net + *(s32*)(net + 0x291c) * 0x58;
    if ((bit & *(u32*)(room + 0x48)) == 0) {
        return -1;
    }
    if (aid == *(u8*)(room + 0x59)) {
        return -1;
    }
    UserHandler* handler = spInstance__Q23Net11USERHandler;
    if ((bit & handler->received) == 0) {
        return -1;
    }
    s32 idx = findFriend(self, handler->users[aid].friendCode);
    if (idx < 0) {
        return -1;
    }
    FriendData* data = getFriend__Q22UI10FriendListCFUl(self, idx);
    RawMii mii;
    readPacket__Q26System10MiiManagerFP12RFLStoreDataPCvUsUl(spInstance__Q26System10MiiManager, &mii, handler->miis, aid, 0);
    if (FriendList_isFriendStatusLessThan25(self, idx)) {
        data->mii = mii;
        data->country = spInstance__Q23Net11USERHandler->users[aid].country;
        data->longitude = spInstance__Q23Net11USERHandler->users[aid].longitude;
        data->latitude = spInstance__Q23Net11USERHandler->users[aid].latitude;
        u64 console = spInstance__Q23Net11USERHandler->users[aid].console;
        if (console != 0) {
            data->console = console;
        }
    } else {
        NetUser* user = &spInstance__Q23Net11USERHandler->users[aid];
        setPlayer__Q26System6FriendFRCQ26System6RawMiiUlUsUsUxUc(data, &mii, user->country, user->longitude, user->latitude, user->console, user->region);
    }
    u16 raceRating = spInstance__Q23Net11USERHandler->users[aid].raceRating;
    data->raceRating = clampRating(raceRating);
    u16 battleRating = spInstance__Q23Net11USERHandler->users[aid].battleRating;
    data->battleRating = clampRating(battleRating);
    saveToRKSYS__Q22UI10FriendListFv(self);
    return idx;
}

/* fn_1_C2D54: the jobs do nothing by default */
void fn_1_C2D54(FriendJob* self) {
}

/* fn_1_C2D58: FriendJob::begin */
void fn_1_C2D58(FriendJob* self) {
    startJob(self);
}

/* fn_1_C2D80: FriendJob::start */
void fn_1_C2D80(FriendJob* self) {
}

/* fn_1_C2D84: FriendJob::update */
void fn_1_C2D84(FriendJob* self) {
    if (self->active) self->calc();
}

/* fn_1_C2DA4: FriendJob::calc */
void fn_1_C2DA4(FriendJob* self) {
}

/* fn_1_C2DA8: FriendJob::end */
void fn_1_C2DA8(FriendJob* self) {
    stopJob(self);
}

/* fn_1_C2DF4: FriendJob::stop */
void fn_1_C2DF4(FriendJob* self) {
}

/* fn_1_C2DF8: FriendJob::complete */
void fn_1_C2DF8(FriendJob* self) {
    finishJob(self);
}

/* fn_1_C2E44: FriendJob::finish */
void fn_1_C2E44(FriendJob* self) {
}

/* FriendCodesController_update: FriendCodesSender::start */
void FriendCodesController_update(FriendCodesSender* self) {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        self->friendCodes[i] = self->list->entries[i].friendCode;
    }
    FriendMgr_setCodesForUnusedIdxs(lbl_1_bss_4A30, self->friendCodes);
}

/* FriendCodesController_trySaveMgrToRKSYS: FriendCodesSender::calc */
void FriendCodesController_trySaveMgrToRKSYS(FriendCodesSender* self) {
    if (FriendMgr_isAvailable(lbl_1_bss_4A30) != 0) finishJob((FriendJob*)self);
}

/* FriendCodesController_saveMgrToRKSYS: FriendCodesSender::finish */
void FriendCodesController_saveMgrToRKSYS(FriendCodesSender* self) {
    if (spInstance__Q23Net10NetManager[0x2754] == 0) return;
    memcpy(getCurrentLicense()->dwcData, lbl_1_bss_4A30 + 0x204, 0x168);
    spInstance__Q23Net10NetManager[0x2754] = 0;
    saveToRKSYS__Q22UI10FriendListFv(self->list);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
}

/* FriendCodesController_resetMgrKeys: FriendCodesSender::stop */
void FriendCodesController_resetMgrKeys(FriendCodesSender* self) {
    FriendMgr_setCodesForUnusedIdxs(lbl_1_bss_4A30, 0);
}

/* FriendReceiver_trySaveToRKSYS: FriendReceiver::start */
void FriendReceiver_trySaveToRKSYS(FriendReceiver* self) {
    if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) != 0) finishJob((FriendJob*)self);
    self->index = -1;
    self->changed = 0;
}

/* FriendReceiver_tryReceiveData: FriendReceiver::calc, reads one message after the other */
void FriendReceiver_tryReceiveData(FriendReceiver* self) {
    if (self->index >= 0) {
        if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) return;
        s32 result = ServerMgr_getState(ptr_Nwc24Manager__6System);
        if (result == 1 || result == 6) {
            if (ServerMgr_getState(ptr_Nwc24Manager__6System) == 6 && ServerMgr_getError(ptr_Nwc24Manager__6System) == 7) {
                showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            }
            setPlayer__Q26System6FriendFRCQ26System6RawMiiUlUsUsUxUc(&self->list->entries[self->index].data, &self->mii, self->country, self->longitude,
                self->latitude, self->console, self->region);
            getCurrentLicense()->friendsChanged = 1;
            self->changed = 1;
        }
    }
    for (s32 i = self->index + 1; i < FRIEND_COUNT; i++) {
        if (getFriendType(self->list->entries[i].data.flags) == 1 && FriendMgr_isBuddyFriend(lbl_1_bss_4A30, i) != 0) {
            fn_1_163F20(ptr_Nwc24Manager__6System, &self->list->entries[i], &self->mii, 1);
            self->index = i;
            return;
        }
    }
    finishJob((FriendJob*)self);
}

/* FriendReceiver_saveToRKSYS: FriendReceiver::finish */
void FriendReceiver_saveToRKSYS(FriendReceiver* self) {
    if (self->changed) saveToRKSYS__Q22UI10FriendListFv(self->list);
    FriendList_updateStatuses(self->list);
}

/* FriendReceiver_vf_0x10: FriendReceiver::stop */
void FriendReceiver_vf_0x10(FriendReceiver* self) {
    if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) {
        fn_1_15B064(ptr_Nwc24Manager__6System);
        while (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) {
            ServerMgr_update(ptr_Nwc24Manager__6System);
            // ten milliseconds
            OSSleepTicks((long long)((*(u32*)0x800000f8 >> 2) / 1000) * 10);
        }
    }
}

void* lbl_1_data_5D30[6] = {
    0, 0, (void*)FriendReceiver_trySaveToRKSYS, (void*)FriendReceiver_tryReceiveData, (void*)FriendReceiver_vf_0x10, (void*)FriendReceiver_saveToRKSYS
};

void* lbl_1_data_5D48[12] = {
    0, 0, (void*)FriendCodesController_update, (void*)FriendCodesController_trySaveMgrToRKSYS, (void*)FriendCodesController_resetMgrKeys, (void*)FriendCodesController_saveMgrToRKSYS,
    // the base class
    0, 0, (void*)fn_1_C2D80, (void*)fn_1_C2DA4, (void*)fn_1_C2DF4, (void*)fn_1_C2E44
};

}
