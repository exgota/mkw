// The manager for the WiiConnect24 and web features: ghost rankings, competitions, messages, friend ghosts and records.
// The last two functions of the original file, fn_1_1665DC (stores a new competition record) and fn_1_166E18, are not here yet.
#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>

namespace EGG {
class Heap;
struct TaskThread;
}

struct MiiData { u8 data[0x4C]; };
namespace System {
struct RawGhostFile {
    u32 data[0x2800 / 4];
    bool isValid() const;
    static bool decompress(const RawGhostFile& in, RawGhostFile& out);
};

class Time {
public:
    Time() : isValid(false) {
        minutes = 0;
        seconds = 0;
        milliseconds = 0;
    }
    Time(u16 minutes, u8 seconds, u16 milliseconds, bool isValid) { set(minutes, seconds, milliseconds, isValid); }
    virtual ~Time() { u8 i; }
    virtual void unused(); // not defined here, so that the function table stays in the file of the class

    void set(u16 newMinutes, u8 newSeconds, u16 newMilliseconds, bool valid) {
        minutes = newMinutes;
        seconds = newSeconds;
        milliseconds = newMilliseconds;
        isValid = valid;
    }
    int toMilliseconds() const { return (minutes * 60 + seconds) * 1000 + milliseconds; }

    u16 minutes;
    u8 seconds;
    u16 milliseconds;
    bool isValid;
};

struct GhostFile {
    bool isValid;
    u8 pad01[0x17];
    MiiData mii;
    u8 lapCount;
    u8 pad65[3];
    Time lapTimes[5];
    Time time;
    u32 character;
    u32 vehicle;
    int course;
    u32 controller;
    u8 padC0[4];
    int type;
    u8 padC8[4];
    u32 location;
    u8 padD0[4];
    const void* inputs;
    GhostFile(const RawGhostFile& file);
    MiiData* getMii() { return &mii; }
    bool setType(int newType) {
        bool isComplete = isValid && inputs != 0;
        if (isComplete) type = newType;
        return isComplete;
    }
    void writeHeaderUncompressed(RawGhostFile& file) const;
};
}
using System::Time;
static inline bool isSlowerThan(const Time& time, const Time& other) {
    if (!other.isValid) return false;
    if (!time.isValid) return true;
    if (other.minutes < time.minutes) return true;
    if (other.minutes == time.minutes) {
        if (other.seconds < time.seconds) return true;
        if (other.seconds == time.seconds) {
            if (other.milliseconds < time.milliseconds) return true;
        }
    }
    return false;
}

namespace Util {
struct Random {
    u8 data[0x18];
    Random();
    ~Random();
    u32 nextU32(u32 range);
};
}

struct MiiId { u8 data[8]; };

// --- The save data ---
struct FriendProfile {
    u32 unk0;
    u32 id;
    u32 unk8;
};
struct FriendRecords {
    u8 pad0000[8];
    u8 friends[30][0x1C0];
    FriendProfile profiles[30];
    const void* getFriend(u16 index) const { return friends[index]; }
    const FriendProfile* getProfiles() const { return profiles; }
    void* getFriend(u16 index) { return friends[index]; }
};
namespace System {
class License {
public:
    struct LeaderboardEntry {
        MiiData mii;
        Time time;
        u32 character;
        u32 vehicle;
        u32 controller;
        LeaderboardEntry() : time(0, 0, 0, false) {}
    };
    struct Unk5920 {
        Unk5920() : time(0, 0, 0, false) {}
        Time time;
        u32 character;
        u32 vehicle;
        u32 controller;
        int competition;
    };
    struct Unk9188 {
        Unk9188() : time(0, 0, 0, false) {}
        Time time;
        int competition;
        u32 controller;
    };

    u8 pad0000[0x16];
    MiiId mii;
    u8 pad001E[0x5902];
    Unk5920 competitionRecords[6];
    FriendRecords friendRecords;
    u8 profile[0x1C];
    int profileId;
    u8 pad8FD8[0x20];
    u8 unlockFlags[0x14];
    u32 newGhosts; // for each course: not sent yet
    u32 newTimes;
    u8 pad9014[4];
    u16 versusRating;
    u8 pad901A[6];
    u16 battleRating;
    u8 pad9022[0x166];
    Unk9188 competitionBests[10];
    u8 pad9250[0x78];
    u16 competitionCount;
    u8 pad92CA[0xCE];
    bool hasNewCompetitionRecord; // not sent yet
    bool recordsChanged; // the friends have to get them again
    MiiData sentMii;
    u8 pad93E6[0xA];

    const void* getFriend(u16 index) const { return friendRecords.friends[index]; }
    const MiiId* getMii() const { return &mii; }
    FriendProfile* getProfiles() { return friendRecords.profiles; }
    FriendRecords* getFriendRecords() { return &friendRecords; }
    Unk5920* getCompetitionRecord(u8 index) { return &competitionRecords[index]; }
    const Unk9188& getCompetitionBest(u16 index) const { return competitionBests[index]; }
    void setCompetitionBest(const Unk9188& best, u16 index) { competitionBests[index] = best; }
    void setCompetitionCount(u32 count) { competitionCount = count < 0xFFFF ? count : 0xFFFF; }
    u16 getCompetitionCount() const { return competitionCount >= 0xFFFF ? 0xFFFF : competitionCount; }
};
}
typedef System::License License;
typedef License::LeaderboardEntry LicenseRecord; // the best result of a license on one course
typedef License::Unk5920 CompetitionRecord;
typedef License::Unk9188 CompetitionBest;

struct RawLicense {
    u8 pad0000[8];
    u32 magic;
    u8 pad000C[0x8CB4];
};

// A place in the ranking of a competition, as the server sends it
struct RankingEntry {
    int rank;
    int time;
    int bestTime;
    MiiData mii;
    u8 controller;
    u8 character;
    u8 vehicle;
    u8 location;
    u8 message[0x64];
    int limit; // the slowest time in the ranking
    u8 flags; // 0xFF: final
    u8 padC5[3];
    u64 padC8[3];
};
struct RankingPair {
    RankingEntry worldwide;
    RankingEntry regional;
};
#pragma pack(push, 4)
struct SavedRankings {
    u32 magic;
    u32 settings;
    struct Slot {
        int competition;
        RankingPair pair;
        u8 pad1C4[0x1C0];
    } slots[10];
    u8 pad2330[0x14A8];

    RankingPair* get(u8 index) { return slots[index].competition >= 0 ? &slots[index].pair : 0; }
};
#pragma pack(pop)
struct SavedDate {
    u16 year : 7;
    u16 month : 4;
    u16 day : 5;
};
struct SaveFile {
    u8 pad00000[0x23308];
    SavedRankings rankings;
    int specialGhosts[10];
    SavedDate date;

    int& getSpecialGhost(u8 index) { return specialGhosts[index]; }
};
struct SaveDataManager {
    u8 pad00000[0x14];
    RawLicense* rawLicenses;
    System::RawGhostFile* ghost;
    u8 pad0001C[0x1A];
    s16 currentLicense;
    License licenses[4];
    u8 pad24FF8[4];
    SaveFile* file;
    u8 pad25000[2];
    bool sendsRecords;

    const System::RawGhostFile* getGhost() const { return ghost->isValid() ? ghost : 0; }
    License* getLicense(u8 index) { return &licenses[index]; }
    License* getCurrentLicense() { return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0; }
    License* getActiveLicense() { return currentLicense >= 0 ? getLicense(currentLicense) : 0; }
    License* findCurrentLicense() {
        if (currentLicense >= 0) return getLicense(currentLicense);
        return 0;
    }
};
enum { LICENSE_COUNT = 4, FRIEND_COUNT = 30, COURSE_COUNT = 32, LICENSE_MAGIC = 0x524B5044 }; // "RKPD"

// The data of one friend, unpacked from the save data. A record has 0x1C0 bytes.
extern "C" void* memset(void* destination, int value, u32 size);
namespace System {
class Friend {
public:
    virtual ~Friend() {}
    virtual void unused(); // keep vtable in Friend.cpp

    u32 pad04;
    MiiId key;
    u64 wiiNumber;
    u16 flags; // 1: used, 2: not confirmed yet
    u8 pad01A[4];
    u16 versusRating;
    u16 battleRating;
    MiiData mii;
    u8 profileIndex;
    s8 region; // the last letter of the game code
    u32 location;
    u16 unk74;
    u16 unk76;
    u8 pad078[0x150];

    Friend() {
        memset(&key, 0, 0x1C0);
    }
    int load(const void* saved);
    bool isUsed() const { return (flags & 1) != 0; }
    // 0: empty, 1: waits for the answer of the friend, 2: confirmed
    int getState() const {
        if (!isUsed()) return 0;
        if (flags & 2) return 1;
        return 2;
    }
    u64 getWiiNumber() const { return wiiNumber; }
};
} // namespace System
typedef System::Friend FriendRecord;
extern "C" {
int load__Q26System6FriendFRCQ26System9RawFriend(FriendRecord* self, const void* saved); // 0: the slot is empty
}
inline int System::Friend::load(const void* saved) {
    return load__Q26System6FriendFRCQ26System9RawFriend(this, saved);
}

// --- Lists that are sent between the parts of the game ---
struct RawRankingData {
    MiiData mii;
    u8 controller;
    u8 character;
    u8 vehicle;
    u8 location;
};
struct RawRankingEntry {
    int time;
    RawRankingData data;
};
struct RawRanking {
    int count;
    RawRankingEntry entries[10];
    const RawRankingData* getData(int i) const { return &entries[i].data; }
};
struct RankingData {
    MiiData mii;
    u32 controller;
    u32 character;
    u32 vehicle;
    u8 location;
};
struct Ranking {
    int count;
    struct Entry {
        Time time;
        RankingData data;
    } entries[10];
};
// A ranking entry of a competition for the menus
struct CompetitionRanking {
    int rank;
    float difference; // in seconds, to the best time
    Time time;
    Time bestTime;
    MiiData mii;
    u32 controller;
    u32 character;
    u32 vehicle;
    u8 location;
    u8 pad79[3];
    u8 message[0x64];
};
struct SpecialGhosts {
    int count;
    struct Ghost {
        u32 country;
        Time time;
        int id;
        MiiData mii;
        u32 controller;
        u32 character;
        u32 vehicle;
        u8 location;
    } ghosts[10];
};
struct WiiFriend {
    u64 wiiNumber;
    u64 mii;
    wchar_t name[10];
    u16 terminator;
    u16 pad;
};
struct WiiFriendList {
    u32 count;
    u32 pad04;
    WiiFriend friends[100];
};
struct Competition {
    bool isValid;
    const void* data;
    int id;
    int status;
    const wchar_t* title;
    int titleLength;
    bool isNew;
    Competition() : isValid(false), data(0) {}
};
struct MessageList {
    u32 count;
    u32 ids[1];
    u32 getId(u32 index) const { return ids[index]; }
};
struct Attachment {
    const void* data;
    u32 size;
};
struct RatingPair { u16 first, second; };
struct RatingTable { RatingPair pairs[5]; };

// The records that a friend sends to another friend
#pragma pack(push, 4)
struct FriendRecordsMessage {
    struct CourseRecord {
        Time time;
        u32 character;
        u32 vehicle;
        u32 controller;
    } courses[COURSE_COUNT];
    struct CompetitionResult {
        int competition;
        Time time;
        u32 controller;
    } competitions[10];
    MiiData mii;
    u8 pad414[4];
    u64 friendKey;
    u32 location;
    u16 unk424;
    u16 unk426;
    u16 versusRating;
    u16 battleRating;
    u8 pad42C[4];
};
#pragma pack(pop)

// The file with the news and the competition that is downloaded every day
struct DistributedFile {
    u8 pad0000[4];
    u32 serverTime[2]; // one number of 64 bits
    u8 pad000C[0x18];
    u8 rankingFlags;
    u8 competitionStatus;
    u16 competitionCourse;
    int competition;
    u8 pad002C[0xC];
    const char* worldwideUrls[10];
    const char* regionalUrls[10];
    u8 pad0088[0xD8];
    RatingTable ratings[2];
    u8 pad0188[0xD8];
    wchar_t title[0x40];
    wchar_t text[0x280];
    u8 pad07E0[0x20];
    RankingPair courseRankings[COURSE_COUNT];
    RankingPair competitionRanking;
};

// --- WiiConnect24 ---
enum { NWC24_OK = 0, NWC24_BUSY = -7, NWC24_MESSAGE_RKSYS = 1, NWC24_MESSAGE_BOARD = 2, NWC24_BOX_SEND = 2, NWC24_BOX_RECEIVE = 1 };
enum { NWC24_BINARY = 0x30000, NWC24_ARCHIVE = 0x30001, NWC24_PICTURE = 0x20001, NWC24_TEXT = 0x10010 };
enum NetworkError {
    NETWORK_OK = 0,
    NETWORK_GENERAL = 1,
    NETWORK_MESSAGE_BOX = 3,
    NETWORK_DISK_FULL = 7,
    NETWORK_BUSY = 8,
    NETWORK_TOO_MANY_GHOSTS = 9
};
struct NWC24MsgObj {
    u64 data[0x100 / 8];
};
struct NWC24FriendInfo {
    u32 type;
    u32 status;
    wchar_t name[12];
    u64 mii;
    u8 pad28[0x18];
    u64 wiiNumber;
    u8 pad48[0xF8];
};
struct DWCFriendInfo {
    u64 wiiNumber;
    u32 profileId;
    u32 gameCode;
    u8 pad10[0x10];
};
struct DlTask {
    u64 data[0x200 / 8];
};
struct DlTaskConfig {
    int securityType;
    int type;
    const char* url;
    const char* file;
    const void* encryptionKey;
    u32 fileSystemSize;
    u16 interval;
    u16 retryMargin;
    u16 serverInterval;
    s16 count;
    s16 subTask;
    s16 countryCode;
    void operator=(const DlTaskConfig& other) {
        securityType = other.securityType;
        type = other.type;
        url = other.url;
        file = other.file;
        encryptionKey = other.encryptionKey;
        fileSystemSize = other.fileSystemSize;
        interval = other.interval;
        retryMargin = other.retryMargin;
        serverInterval = other.serverInterval;
        count = other.count;
        subTask = other.subTask;
        countryCode = other.countryCode;
    }
};
enum DlResult { DL_OK = 0, DL_NOT_FOUND = 1, DL_BUFFER_TOO_SMALL = 2, DL_FILE_ERROR = 3, DL_TASK_ERROR = 4 };
struct Nwc24DlManager;
extern "C" void Nwc24DlManager_construct(Nwc24DlManager* self);
struct Nwc24DlManager {
    int error;
    Nwc24DlManager() { Nwc24DlManager_construct(this); }
};
struct ScriptManager { int error; };
struct ScriptFiles {
    const void* script;
    u32 scriptSize;
    void* storage;
    u32 storageSize;
};
struct ArcEntry {
    const char* name;
    const void* data;
    u32 size;
};
struct ArchivePaths {
    const char* thumbnail;
    const char* letter;
};
struct CalendarTime {
    int second, minute, hour, day, month, year, weekDay, yearDay, millisecond, microsecond;
};
// Opens and closes the library, which only one program can use at a time
struct Nwc24HandlerBase {
    u32 workMemory;
    int error;
    int nwc24Error;
    u8 pad0C[8];
    u32 openCount;
};
struct Nwc24Handler : Nwc24HandlerBase {
    virtual ~Nwc24Handler();
    virtual int open();
    virtual int close();
};

struct StorageRequest;
enum { STORAGE_RUNNING = 2, STORAGE_OK = 1, STORAGE_ERROR = 2, STORAGE_SERVICE_ERROR = 3, STORAGE_LOGIN_ERROR = 4, STORAGE_CONNECTION_ERROR = 5 };

// --- What the manager works on, one kind at a time ---
enum RequestType {
    REQUEST_NONE = 0,
    REQUEST_START = 1,
    REQUEST_DOWNLOAD = 2,
    REQUEST_RANKING = 3,
    REQUEST_GHOST_DATA = 4,
    REQUEST_GHOST = 5,
    REQUEST_RIVAL_GHOST = 6,
    REQUEST_SPECIAL_GHOST = 7,
    REQUEST_PLAYER_INFO = 8,
    REQUEST_FRIEND_INFO = 9,
    REQUEST_SEND_CHALLENGE = 10,
    REQUEST_READ_MESSAGES = 11,
    REQUEST_READ_CHALLENGE = 12,
    REQUEST_SEND_RECORDS = 13,
    REQUEST_DELETE_MESSAGES = 14,
    REQUEST_ADD_FRIENDS = 15,
    REQUEST_REMOVE_FRIEND = 16,
    REQUEST_ADD_FRIEND = 17,
    REQUEST_STOP_MESSAGES = 18,
    REQUEST_STOP_DOWNLOADS = 19,
    REQUEST_SEND_INVITATION = 20,
    REQUEST_SEND_LETTER = 21,
    REQUEST_COMPETITION_RANKING = 22,
    REQUEST_REPLY = 23,
    REQUEST_START_MESSAGES = 24
};
enum RequestResult {
    RESULT_NONE = 0,
    RESULT_OK = 1,
    RESULT_NOT_STARTED = 2,
    RESULT_DATA_ERROR = 3,
    RESULT_CONNECTION_ERROR = 4,
    RESULT_LOGIN_ERROR = 5,
    RESULT_NETWORK_ERROR = 6,
    RESULT_FILE_ERROR = 7
};
enum { STATE_IDLE = 0, STATE_RUNNING = 1, FILE_NONE = 0, FILE_WAITING = 1, FILE_READY = 2 };
enum { COMPETITION_OPEN = 1, COMPETITION_CLOSED = 2, COMPETITION_NONE = 3 };

#pragma pack(push, 4)
struct FriendKeys {
    MiiId sender;
    u64 receiver;
};
#pragma pack(pop)
struct RankingRequest {
    Ranking* out;
    RawRanking raw;
    int mode;
    int course;
};
struct GhostRequest {
    int type;
    void* ghost;
    int size;
    int id;
    u8 data[0x2800];
};
struct GhostDataRequest {
    void* out;
    int size;
    u8 data[0x2A00];
};
#pragma pack(push, 1)
struct FriendInfo {
    MiiData mii;
    u64 wiiNumber;
    u32 gameCode;
    u32 location;
    u16 versusRating;
    u16 battleRating;
};
#pragma pack(pop)
struct PlayerData {
    MiiData mii;
    u64 wiiNumber;
    u32 location;
    u16 versusRating;
    u16 battleRating;
    u8 region;
};
struct FriendInfoRequest {
    FriendInfo info;
    PlayerData* out;
    u8 addsFriend;
    u32 profileId;
};
struct CompetitionRankingRequest {
    RankingPair pair;
    int competition;
    int step;
    bool* isDone;
};
struct GhostMessage {
    u8 hash[0x14];
    u8 ghost[0x2800];
};
struct ChallengeRequest {
    u64 wiiNumber;
    struct Header {
        u8 hash[0x14];
        MiiId friendKey;
    } header;
    GhostMessage message;
};
#pragma pack(push, 4)
struct ReadMessagesRequest {
    bool* hasNew;
    bool onlySearches;
    System::RawGhostFile* ghost;
    struct Message {
        u8 hash[0x14];
        union {
            u8 ghost[0x2800];
            u64 receiver;
        };
    } message;
    bool* found; // for each license
};
struct SendRecordsRequest {
    MessageList* received;
    bool* wasSent;
    u8 hash[0x14];
    union {
#ifdef __MWERKS__
        FriendRecordsMessage records;
#else
        u8 recordsBuf[sizeof(FriendRecordsMessage)];
#endif
        FriendKeys keys;
    };
};
#pragma pack(pop)
struct LetterRequest {
    u64 wiiNumber;
    const wchar_t* text;
    int letter;
    int kind;
    int mii;
    Attachment attachment;
    struct LetterBuffer* buffer;
};
struct ReplyRequest {
    u64 wiiNumber;
    const wchar_t* text;
    struct LetterBuffer* buffer;
    int mii;
    u8 hash[0x14];
    FriendKeys keys;
};
enum PlayerInfoStep {
    PLAYER_INFO_SEND_MII = 0,
    PLAYER_INFO_FIND_GHOST = 1,
    PLAYER_INFO_LOAD_GHOST = 2,
    PLAYER_INFO_SEND_GHOST = 3,
    PLAYER_INFO_COLLECT_TIMES = 4,
    PLAYER_INFO_SEND_TIMES = 5,
    PLAYER_INFO_CHECK_COMPETITION = 6,
    PLAYER_INFO_SEND_COMPETITION_TIME = 7,
    PLAYER_INFO_WAIT_FOR_COMPETITION_TIME = 8,
    PLAYER_INFO_LOAD_COMPETITION_GHOST = 9,
    PLAYER_INFO_SEND_COMPETITION_GHOST = 10
};
#pragma pack(push, 1)
struct PlayerTimes {
    int count;
    int courses[COURSE_COUNT];
    int times[COURSE_COUNT];
    RawRankingData players[COURSE_COUNT];
};
struct PlayerInfoRequest {
    int step;
    bool* wasSent;
    int course;
    bool sendsTimes; // the ghosts are sent
    PlayerTimes times;
    FriendInfo info;
    System::RawGhostFile ghost;
};
#pragma pack(pop)
// The memory for making a letter
struct LetterBuffer {
    u8 letter[0xE000];
    u8 thumbnail[0xE000];
    u8 archive[0x10258];
    u32 archiveSize;
    u8 pad2C25C[4];
    u8 button[0x80];
};

struct Nwc24Manager {
    EGG::TDisposer<Nwc24Manager> mDisposer;
    int state;
    int result;
    int requestError;
    int nwc24Error;
    bool isOpen;
    Nwc24DlManager downloadManager;
    bool isCancelled;
    EGG::TaskThread* taskThread;
    DistributedFile distributedFile;
    SpecialGhosts* getSpecialGhosts() { return &specialGhosts; }
    wchar_t* textAt(int i) { return &distributedFile.text[i]; }
    u8* fileBuffer;
    int fileState;
    int downloadError;
    u32 pad41FC;
    union {
        RankingRequest ranking;
        GhostRequest ghost;
        GhostDataRequest ghostData;
        FriendInfoRequest friendInfo;
        CompetitionRankingRequest competitionRanking;
        ChallengeRequest challenge;
        ReadMessagesRequest readMessages;
        LetterRequest letter;
        ReplyRequest reply;
        PlayerInfoRequest playerInfo;
        MessageList* messagesToDelete;
        MiiId friendKey;
        u8 deletesAll;
        void* buffer;
        u8 requestData[0x3378];
    };
    int request;
    int networkError;
    u64 wiiNumber;
    void* competitionData;
    Nwc24Handler* handler;
    SpecialGhosts specialGhosts;
    u32 newRecords[4]; // for each license the courses where a friend has a better time
    u32 pad7A04;
    WiiFriendList wiiFriends;
    bool isFileOutdated;
    int sentGhosts;
    int sentInvitations;
    struct SentMii {
        int profileId;
        MiiData mii;
    } sentMiis[4];
    int sentLetters;
    int firstCompetition;
    RawRankingEntry ownGhosts[COURSE_COUNT][2]; // regional, worldwide

    Nwc24Manager(EGG::Heap* heap);
    ~Nwc24Manager();
    static inline void destroyInstance();
};

extern "C" {
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern void* spInstance__Q26System15ResourceManager;
extern struct SystemManager* sInstance__Q26System13SystemManager;
extern void* spInstance__Q23Net10NetManager;
extern EGG::Heap* sCurrentHeap__Q23EGG4Heap;
StorageRequest* lbl_1_bss_4A60;
Nwc24Manager* ptr_Nwc24Manager__6System;
extern struct FriendManager* lbl_1_bss_4A30;
extern struct SectionManager* sInstance__Q22UI10SectionMgr;

void* __nw__FUlPQ23EGG4Heapi(u32 size, EGG::Heap* heap, int alignment);
void* __nwa__FUlPQ23EGG4Heapi(u32 size, EGG::Heap* heap, int alignment);
void* memcpy(void* destination, const void* source, u32 size);
int memcmp(const void* a, const void* b, u32 size);
u32 strlen(const char* string);
u32 wcslen(const wchar_t* string);
wchar_t* wcsncpy(wchar_t* destination, const wchar_t* source, u32 size);
int snprintf(char* out, u32 size, const char* format, ...);
int sscanf(const char* string, const char* format, ...);

EGG::TaskThread* create__Q23EGG10TaskThreadFiiUlPQ23EGG4Heap(int messages, int priority, u32 stackSize, EGG::Heap* heap);
void destroy__Q23EGG10TaskThreadFv(EGG::TaskThread* self);
bool isTaskExist__Q23EGG10TaskThreadCFv(const EGG::TaskThread* self);
bool request__Q23EGG10TaskThreadFPFPv_vPvPv(EGG::TaskThread* self, void (*function)(Nwc24Manager*), void* argument, void* unk);
void* loadToMainRAM__Q23EGG9DvdRipperFPCcPUcPQ23EGG4HeapQ33EGG9DvdRipper15EAllocDirectionUlPUlPUl(const char* path, void* out, EGG::Heap* heap, int direction, u32 offset, u32* unk, u32* size);
void* getFile__Q26System15ResourceManagerFlPCcPUl(void* self, int archive, const char* name, u32* size);

s64 OSGetTime();
void OSTicksToCalendarTime(s64 ticks, CalendarTime* out);
s64 OSCalendarTimeToTicks(const CalendarTime* time);
int NETGetUniversalCalendar(CalendarTime* out);
void* OSGetCurrentThread();
u8 SCGetLanguage();
void* FUN_801d2724(); // SHA-1 as the hash function
void NETHMACInit(void* self, void* hash, const void* key, u32 keySize);
void NETHMACUpdate(void* self, const void* data, u32 size);
void FUN_801d2d18(void* self, void* out);
u32 DARCHGetArcSize(const ArcEntry* files, int count);
int DARCHCreate(void* out, u32 size, const ArcEntry* files, int count);

int RFLSearchOfficialData(const MiiId* id, u16* index);
int RFLGetStoreData(MiiData* out, int source, u16 index);
int RFLGetLastReason();
int RFL_searchDefaultData(const MiiId* id, u16* index);  // searches the Miis of the Wii itself
int RFL_checkValidRaw(const MiiData* mii);           // is it valid?
int fn_800CB3E0(int parts, u32* out, const MiiData* a, const MiiData* b); // compares them
int RFLCommitNWC24Msg(NWC24MsgObj* message, u16 mii); // commits a message with a Mii as its sender

int NWC24GetMyUserId(u64* out);
int FUN_801dd044(int mode); // opens the message library
int NWC24GetErrorCode();
int NWC24SuspendScheduler();
int NWC24ResumeScheduler();
int NWC24CheckMsgBoxSpace(int unk, int box, u32 size);
int NWC24InitMsgObj(NWC24MsgObj* message, int type);
int NWC24SetMsgToId(NWC24MsgObj* message, u64 wiiNumber);
int NWC24SetMsgSubject(NWC24MsgObj* message, const char* subject, u32 size);
int NWC24SetMsgText(NWC24MsgObj* message, const wchar_t* text, u32 size, u32 type, int encoding);
int NWC24SetMsgAttached(NWC24MsgObj* message, const void* data, u32 size, u32 type);
int NWC24SetMsgTag(NWC24MsgObj* message, u16 tag);
int NWC24SetMsgDWCId(NWC24MsgObj* message, u32 profileId);
int NWC24SetMsgLedPatternRaw(NWC24MsgObj* message, u16 pattern);
int NWC24SetMsgMBNoReply(NWC24MsgObj* message, bool noReply);
int NWC24CommitMsg(NWC24MsgObj* message);
int NWC24DeleteMsg(int box, u32 id);
int NWC24GetMsgId(const NWC24MsgObj* message, u32* id);
int FUN_801e51c8(); // starts a search for messages
int NWC24SearchMsgs(NWC24MsgObj* out, u32 count, u32* found, u32* remaining);
int NWC24GetMsgObj(NWC24MsgObj* out, int box, u32 id);
int NWC24GetMsgDate(const NWC24MsgObj* message, CalendarTime* out);
int NWC24GetMsgAppId(const NWC24MsgObj* message, u32* gameCode);
int NWC24GetMsgType(const NWC24MsgObj* message, int* type);
int NWC24GetMsgTag(const NWC24MsgObj* message, u16* tag);
int NWC24GetMsgDWCId(const NWC24MsgObj* message, u32* profileId);
int NWC24GetMsgNumAttached(const NWC24MsgObj* message, u32* count);
int NWC24GetMsgAttachedSize(const NWC24MsgObj* message, int index, u32* size);
int NWC24ReadMsgAttached(const NWC24MsgObj* message, int index, void* out, u32 size);
int NWC24DeleteDlTasksForOptOut(u32 country, int unk);
int NWC24InitCHJumpObj(void* out, u32 size);
int NWC24SetCHJumpTitleId(void* out, u64 title);
int NWC24SetCHJumpBlockData(void* out, const char* data, u32 size, u32 unk);
int NWC24GetNumRegFriendInfos(u32* out);
int NWC24GetNumFriendInfos(u32* out);
int NWC24IsFriendInfoThere(u32 index);
int NWC24ReadFriendInfo(NWC24FriendInfo* out, u32 index);
int NWC24SearchDWCFriendInfo(const DWCFriendInfo* info, DWCFriendInfo* found);
int NWC24AddDWCFriendInfo(const DWCFriendInfo* info);
int NWC24DeleteDWCFriendInfo(const DWCFriendInfo* info);
int NWC24SetDlId(DlTask* task, u16* id);
int NWC24ExecDownloadTask(int flags, u16 id, u32 subTask);
int fn_80233184(void* handler);     // the error of the last call, as a NetworkError
int fn_8023318C(int nwc24Result);   // the same for a result
int KeepErrorSuspendSched(int networkError); // is it one that ends the use of WiiConnect24?
void* Nwc24Mgr_construct(void* self, EGG::Heap* heap);
int DWC_CheckHasProfile(const void* profile);
u64 DWC_CreateFriendKey(const void* profile);
int DWC_isBuddyFriendData(const FriendProfile* profile);
u32 DWC_getGsProfileId(const void* login, const void* profile);

u32 SystemManager_generateGameId(SystemManager* self, s8 region);
const char* SystemManager_getRegionCode(SystemManager* self);
int SaveManager_getLocation(SaveDataManager* self, u32* out);
void SaveDataManager_getLongitude(SaveDataManager* self, u16* out);
void SaveDataManager_getLatitude(SaveDataManager* self, u16* out);
int IsCupUnlocked(int cup, int engineClass, int mirror, int unk);
int getCupForCourseId(int course);
int get__Q26System11UnlockFlagsCFi(const u8* self, int flag);
void store__Q26System6FriendCFPQ26System9RawFriend(const FriendRecord* self, void* saved);
void init__Q26System6FriendFUcPCUx(FriendRecord* self, u8 slot, const MiiId* key);
void getCourseTime__Q26System6FriendCFPQ36System7License16LeaderboardEntryQ26System8CourseId(const FriendRecord* self, LicenseRecord* out, int course);
void setCourseTime__Q26System6FriendFRCQ36System7License16LeaderboardEntryQ26System8CourseId(FriendRecord* self, const LicenseRecord* record, int course);
int hasFriendCode__Q26System6FriendCFPCUx(const FriendRecord* self, const u64* key);
void setCompetitionTime__Q26System6FriendFUlRCQ26System4TimeUl(FriendRecord* self, int competition, const Time& time, u32 controller);
s16 findCompetition__Q26System13RawGlobalSaveCFl(SavedRankings* self, int competition); // -1: not found
bool setCompetitionData__Q26System13RawGlobalSaveFPCvlUl(SavedRankings* self, const RankingPair* pair, int competition, int unk);
LicenseRecord* getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(License* self, int kind, int course);
int compress__Q26System12RawGhostFileFRCQ26System12RawGhostFileRQ26System12RawGhostFile(const void* in, void* out);
u32 getSize__Q26System12RawGhostFileCFv(const void* self);
struct RKSystem* getStaticInstance__Q26System8RKSystemFv();
void fn_8020FCC4(void* thread);
void setDisconnectInfo__Q23Net10NetManagerFQ23Net14DisconnectTypel(void* self, int type, int error);
int isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(void* self);
void scheduleShutdown__Q23Net10NetManagerFv(void* self);

int fn_1_1682C4(const Nwc24DlManager* self); // its error
int fn_1_16838C(Nwc24DlManager* self, const DlTaskConfig& config, int id, u32* time, bool replaces);
int fn_1_16849C(Nwc24DlManager* self, void* out, int size, const char* name, int* fileSize);
int fn_1_168674(Nwc24DlManager* self, int id);
int fn_1_168AE0(Nwc24DlManager* self, u32 size);
int fn_1_168C18(Nwc24DlManager* self, DlTask* task, int id);
void fn_1_168CB8(ScriptManager* self);
int fn_1_168CC4(const ScriptManager* self); // its error
int fn_1_168CCC(ScriptManager* self, const ScriptFiles* files, bool replacesScript, bool replacesStorage);
int fn_1_168CD4(ScriptManager* self);
int fn_1_168FC8(NWC24MsgObj* message, u32 unk1, u32 unk2);

StorageRequest* fn_1_166E44(void* self);
void fn_1_166E68(StorageRequest* self); // resets it
int fn_1_166E74(const StorageRequest* self);  // state
int fn_1_166E7C(const StorageRequest* self);  // result
int fn_1_166E84(const StorageRequest* self);  // error
void fn_1_166E8C(StorageRequest* self); // updates it
void fn_1_167014(StorageRequest* self, const void* login, int region, int secure);
int fn_1_1672FC(StorageRequest* self, int course, int unk, int mode, RawRanking* out);
int fn_1_1673A4(StorageRequest* self, u8 course, int mode, void* out, int* size);
int fn_1_1674CC(StorageRequest* self, int id, void* out, int* size);
int fn_1_167558(StorageRequest* self, const char* url, void* out);
int fn_1_1675DC(StorageRequest* self, u8 course, int time, void* out, int* size);
int fn_1_1676D8(StorageRequest* self, u8 course, int time, void* out, int* size);
int fn_1_1677B0(StorageRequest* self, const FriendInfo* info);
u64 FriendMgr_createFriendCode(struct FriendManager* self); // the player's own friend key
int fn_1_167090(StorageRequest* self, int course, int time, const void* ghost, u32 size, const RawRankingData* player, bool isCompetition);
int fn_1_167840(StorageRequest* self, u32 profileId, void* out);
int FriendMgr_isBuddyFriend(struct FriendManager* self, u8 profileIndex);
void isCompetitionValid(void* out, const void* data);
void fn_1_704(const Competition* self, Time* out); // its time limit
int fn_1_167230(StorageRequest* self, const PlayerTimes* times, bool isCompetition);
int getSlotForCourseId(int course);
void requestGetDLdGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseIdb(void* self, int kind, int unk, int index, int count); // starts to load a ghost
int checkRequests__Q22UI14RKSYSRequesterFv(void* self);
}

struct SystemManager {
    u8 pad00[0x84];
    int region;
};
struct SectionManager {
    u8 pad00[0x90];
    void* saveGhostManager;
};
struct RKSystem {
    u8 pad00[0x28];
    struct {
        u8 pad00[8];
        void* thread;
    }* mainThread;
};
struct FriendManager {
    u8 pad000[0x5C];
    u8 login[0x1C];
    int profileId;
    u8 pad07C[0x188];
    FriendProfile profiles[30];
};

// --- The functions of the manager ---
struct GhostFileHeader {
    u8 pad00[2];
    u8 version;
    u8 pad03[0x21];
    int profileIds[4];
    u8 pad34[0xC];
    struct {
        int offset;
        u32 size;
    } ghosts[4];
};
#define THREAD_FUNCTION(name) void name(Nwc24Manager* self)
extern "C" {
Nwc24Manager* fn_1_1585A8();
void ServerMgr_destroyInstance();
Nwc24Manager* Nwc24Manager_initStaticInstance(EGG::Heap* heap);
void fn_1_159380(Nwc24Manager* self, const System::RawGhostFile& file);
void fn_1_1594A4(Nwc24Manager* self, int mode, int course, RawRanking* ranking);
void fn_1_159958(Nwc24Manager* self);
int fn_1_159940(const RawRankingEntry* a, const RawRankingEntry* b);
int fn_1_15A9E8(void* unused, System::RawGhostFile* buffer, const LicenseRecord* record, const MiiData* mii, int course);
bool fn_1_15C108(Nwc24Manager* self, const RankingPair* limits, const Time* time);
bool getCompetitionWrapper(Nwc24Manager* self, Competition* out);
const char* fn_1_161F70(int letter);
const char* fn_1_161F88(int letter);
void fn_1_15ABF8(Nwc24Manager* self);
void fn_1_15AF1C(Nwc24Manager* self, int id);
bool fn_1_15B498(const RankingEntry* entry);
int fn_1_15B90C(Nwc24Manager* self, int kind);
int fn_1_15BCB8(Nwc24Manager* self, int first);
bool fn_1_15BDD4(Nwc24Manager* self, int* competition, int checksFlags);
bool fn_1_15BF34(Nwc24Manager* self, int competition, u32* message);
const wchar_t* fn_1_15BFDC(Nwc24Manager* self, int competition);
bool fn_1_15C06C(Nwc24Manager* self, int competition, int* index);
void fn_1_15C2B8(CompetitionRanking* out, const RankingEntry* entry);
void fn_1_15C444(Time* self, int milliseconds);
void fn_1_15C4C0(void* unused, RankingData* out, const RawRankingData* data);
int fn_1_15C650(Nwc24Manager* self);
THREAD_FUNCTION(fn_1_15C818);
int fn_1_15CFA8(Nwc24Manager* self, u8* buffer);
bool fn_1_15D2B4(const wchar_t* text, int* out);
THREAD_FUNCTION(fn_1_15D440);
int fn_1_15D71C(Nwc24Manager* self, int isEmpty);
void fn_1_15D808(Nwc24Manager* self, u32* out, int isEmpty);
THREAD_FUNCTION(fn_1_15DC94);
int fn_1_15DDAC(Nwc24Manager* self, u64 wiiNumber, GhostMessage* message, ChallengeRequest::Header* header);
int fn_1_15DFA8(Nwc24Manager* self, u64 wiiNumber);
int fn_1_15E0FC(Nwc24Manager* self, SendRecordsRequest* request, u8 license);
int fn_1_15E2A0(Nwc24Manager* self, const u64* wiiNumbers, int count, const void* records, int license);
THREAD_FUNCTION(fn_1_15E55C);
void fn_1_15E878(void* argument);
THREAD_FUNCTION(fn_1_15EBB0);
THREAD_FUNCTION(fn_1_15EDB8);
int fn_1_15EF10(Nwc24Manager* self, u8 license);
void fn_1_15F1DC(void* argument);
THREAD_FUNCTION(fn_1_15F508);
int fn_1_15F694(Nwc24Manager* self, SendRecordsRequest* request);
int fn_1_15FA58(void* unused, const NWC24MsgObj* message, int* kind);
int fn_1_15FBF0(Nwc24Manager* self, const NWC24MsgObj* message, SendRecordsRequest* request);
int fn_1_15FE94(Nwc24Manager* self, const NWC24MsgObj* message, SendRecordsRequest* request);
int fn_1_1602F8(Nwc24Manager* self, const NWC24MsgObj* message, ReadMessagesRequest* request, int* license);
int fn_1_160854(Nwc24Manager* self, const NWC24MsgObj* message, ReadMessagesRequest* request);
int fn_1_160C4C(void* unused, const NWC24MsgObj* message, void* out, u32 size, int index);
bool fn_1_160E58(void* unused, License* license, int profileId, u32* index);
bool fn_1_162788(void* unused, const u8* hash, const void* data, u32 size);
int fn_1_158D54(void* unused, License* license, const MiiId* key, int onlyChecks);
int fn_1_15F814(Nwc24Manager* self, ReadMessagesRequest* request, int* count);
THREAD_FUNCTION(fn_1_16108C);
THREAD_FUNCTION(fn_1_161258);
THREAD_FUNCTION(fn_1_161494);
THREAD_FUNCTION(ServerMgr_publishMsgBoardAsync);
THREAD_FUNCTION(fn_1_16248C);
int ServerMgr_publishMsgBoard(Nwc24Manager* self, u64 wiiNumber, const wchar_t* text, LetterBuffer* buffer, int mii, const Attachment* picture, u8 noReply);
void ServerMgr_initCHJObj(Nwc24Manager* self, LetterBuffer* buffer, int letter, int kind);
int fn_1_1620EC(WiiFriendList* out);
void fn_1_16226C(void* friendData, const void* friendInfo);
int fn_1_16264C(Nwc24Manager* self, u64 wiiNumber, const void* reply);
bool fn_1_162D30(Nwc24Manager* self, const FriendInfo* info);
bool fn_1_162DBC(void* unused, int license, MiiData* out);
bool fn_1_162E64(void* unused, MiiData* out);
int fn_1_162F14(Nwc24Manager* self, FriendRecordsMessage* out, int license);
void fn_1_1631B4(Nwc24Manager* self, FriendRecordsMessage* records);
bool fn_1_1642A4(Nwc24Manager* self, int competition, int isWorldwide, RankingEntry* out);
bool fn_1_1643E0(License* license, u16* slot);
const FriendProfile* fn_1_164478(void* unused, const MiiId* key);
bool fn_1_1645A8(void* unused, const MiiId* key, FriendRecord* record);
bool fn_1_164684(void* unused, License* license, const MiiId* key, FriendRecord* record);
int fn_1_164730(Nwc24Manager* self);
int fn_1_1647AC(Nwc24Manager* self);
int fn_1_164818(Nwc24Manager* self, int mode);
int fn_1_164884(void* unused, int box, u32 size);
int fn_1_1648D4(Nwc24Manager* self, int mode);
int fn_1_164A1C(Nwc24Manager* self, u16 id);
int fn_1_164B54(Nwc24Manager* self, int task);
int fn_1_164CC8(int nwc24Result);
int fn_1_164CCC(int networkError);
int fn_1_164CD0(void* out, const GhostFileHeader* file, int size, int profileId);
int fn_1_164D3C(void* out, const GhostFileHeader* file, int size, int index);
int ServerMgr_createRKGFromRKG(void* out, const void* in, int type);
bool ServerMgr_checkGhostDataValidity(const System::GhostFile* ghost);
int fn_1_164F50();
const char* fn_1_164FD8();
const char* fn_1_1650A0();
void fn_1_165178(Nwc24Manager* self);
bool fn_1_165270(const u8* version, int type);
u16 fn_1_1652D8(const u8* version);
u16 fn_1_1652F0(int type);
int fn_1_16531C(void* unused, const NWC24MsgObj* message, int box);
void fn_1_165370(char* out, u32 size);
bool fn_1_165494(char* out, int size);
bool fn_1_165720(int course);
bool fn_1_1657CC(License* license, int course);
void fn_1_165A94(char* out, u32 size);
void fn_1_165BB8(SpecialGhosts* out, const u8* file);
u64 fn_1_165D1C(const License* license);
void fn_1_165D28(Nwc24Manager* self);
void fn_1_165D7C(Nwc24Manager* self);
u32 fn_1_165DD0(void* unused, int license);
u32 fn_1_165E1C();
bool fn_1_165E74(void* unused, u32 tag);
u32 fn_1_165E94();
bool fn_1_165F20(void* unused, const RankingPair* pair, int competition, u8 flags);
bool fn_1_166030(const RankingEntry& entry);
void fn_1_166088(Nwc24Manager* self);
int fn_1_166194(Nwc24Manager* self, const CompetitionRecord* record);
void fn_1_166300(Nwc24Manager* self, int index, LicenseRecord* out);
}
static inline void finishRequest(Nwc24Manager* self) {
    self->isCancelled = false;
    self->request = REQUEST_NONE;
    self->state = STATE_IDLE;
}
static inline void stopStorage(Nwc24Manager* self) {
    fn_1_166E68(lbl_1_bss_4A60);
    finishRequest(self);
}
static inline void startRequest(Nwc24Manager* self, int request) {
    self->result = RESULT_NONE;
    self->state = STATE_RUNNING;
    self->request = request;
    self->isCancelled = false;
    self->requestError = 0;
}
static inline void startThread(Nwc24Manager* self, int request, void (*function)(Nwc24Manager*)) {
    startRequest(self, request);
    request__Q23EGG10TaskThreadFPFPv_vPvPv(self->taskThread, function, self, 0);
}

static const char distributedFileName[] __attribute__((aligned(4))) = "distmap.bin";
static const DlTaskConfig distributedFileTask = {1, 3, 0, distributedFileName, 0, 0x16000, 360, 0, 1440, 100, -1, 1};
static const char ghostFileName[] __attribute__((aligned(4))) = "ghost.bin";
static const DlTaskConfig ghostFileTask = {1, 3, 0, ghostFileName, 0, 0x16000, 1440, 0, 1440, 100, 220, 1};
static const DlTaskConfig messageTask = {1, 2, 0, 0, 0, 0x16000, 1440, 0, 1440, 100, 220, 1};
static const char distributedFileUrlText[] __attribute__((aligned(4))) = "https://mariokartwii.race.gs.nintendowifi.net/raceservice/maindl_%s_%s.ashx";
static const char ghostFileUrlText[] __attribute__((aligned(4))) = "https://mariokartwii.sake.gs.nintendowifi.net/SakeFileServer/ghostdownload.aspx?gameid=1687&region=0";
static const char ghostFileParametersText[] __attribute__((aligned(4))) = "&p%d=%d&c%d=%d&t%d=%d";
static const char messageUrlText[] __attribute__((aligned(4))) = "https://mariokartwii.race.gs.nintendowifi.net/raceservice/messagedl_%s_%s.ashx";
extern "C" {
extern const char* lbl_1_data_E188;
extern const char* lbl_1_data_E18C;
extern const char* lbl_1_data_E190;
extern const char* lbl_1_data_E194;
}
const char* lbl_1_data_E188 = distributedFileUrlText;
const char* lbl_1_data_E18C = ghostFileUrlText;
const char* lbl_1_data_E190 = ghostFileParametersText;
const char* lbl_1_data_E194 = messageUrlText;
// The pictures of the letters: Japanese, and for the other regions
static const char thumb_jp_d[] __attribute__((aligned(4))) = "debug/thumb_jp_d.bin";
static const char letter_jp_d[] __attribute__((aligned(4))) = "debug/letter_jp_d.bin";
static const char thumb_jp_v[] __attribute__((aligned(4))) = "debug/thumb_jp_v.bin";
static const char letter_jp_v[] __attribute__((aligned(4))) = "debug/letter_jp_v.bin";
static const char thumb_jp_c[] __attribute__((aligned(4))) = "debug/thumb_jp_c.bin";
static const char letter_jp_c[] __attribute__((aligned(4))) = "debug/letter_jp_c.bin";
static const char thumb_jp_p[] __attribute__((aligned(4))) = "LetterForm/thumb_jp_p.bin";
static const char letter_jp_p[] __attribute__((aligned(4))) = "LetterForm/letter_jp_p.bin";
static const char thumb_jp_m[] __attribute__((aligned(4))) = "LetterForm/thumb_jp_m.bin";
static const char letter_jp_m[] __attribute__((aligned(4))) = "LetterForm/letter_jp_m.bin";
static const char thumb_nj_d[] __attribute__((aligned(4))) = "debug/thumb_nj_d.bin";
static const char letter_nj_d[] __attribute__((aligned(4))) = "debug/letter_nj_d.bin";
static const char thumb_nj_v[] __attribute__((aligned(4))) = "debug/thumb_nj_v.bin";
static const char letter_nj_v[] __attribute__((aligned(4))) = "debug/letter_nj_v.bin";
static const char thumb_nj_c[] __attribute__((aligned(4))) = "debug/thumb_nj_c.bin";
static const char letter_nj_c[] __attribute__((aligned(4))) = "debug/letter_nj_c.bin";
static const char thumb_nj_p[] __attribute__((aligned(4))) = "LetterForm/thumb_nj_p.bin";
static const char letter_nj_p[] __attribute__((aligned(4))) = "LetterForm/letter_nj_p.bin";
static const char thumb_nj_m[] __attribute__((aligned(4))) = "LetterForm/thumb_nj_m.bin";
static const char letter_nj_m[28] __attribute__((aligned(4))) = "LetterForm/letter_nj_m.bin";
ArchivePaths japaneseLetterFiles[5] = {{thumb_jp_d, letter_jp_d}, {thumb_jp_v, letter_jp_v}, {thumb_jp_c, letter_jp_c}, {thumb_jp_p, letter_jp_p}, {thumb_jp_m, letter_jp_m}};
extern "C" ArchivePaths lbl_1_data_E1C0[5];
ArchivePaths lbl_1_data_E1C0[5] = {{thumb_nj_d, letter_nj_d}, {thumb_nj_v, letter_nj_v}, {thumb_nj_c, letter_nj_c}, {thumb_nj_p, letter_nj_p}, {thumb_nj_m, letter_nj_m}};
// The key for the hashes of the messages. Its terminator is not part of it.
static const char messageKey[] = "\x8F\x91\x2F\x8E\x32\x41\x4D\x38\xA5\x0E\x45\xCD\x7C\xCF\x78\x1A\x07\xAF\xA1\x3B";
// Slow times for each course, for the ghosts of players who have no record yet
static const u32 defaultTimes[COURSE_COUNT] = {
    104531, 97910, 136087, 148545, 143134, 151419, 155013, 140712,
    89834, 116238, 135706, 178521, 184446, 187176, 151881, 183911,
    94529, 120523, 152162, 178953, 77022, 127231, 155759, 162867,
    99005, 66821, 135249, 169639, 196764, 178530, 180566, 105203,
};

// Is it a record of the current competition?
static inline bool isCurrentCompetition(Nwc24Manager* self, const CompetitionRecord* record) {
    bool isCurrent = false;
    if (record->competition == self->distributedFile.competition && record->time.isValid) isCurrent = true;
    return isCurrent;
}

static inline License* findCurrentLicense() { return spInstance__Q26System15SaveDataManager->findCurrentLicense(); }

static inline bool findFriend(void* unused, const MiiId* key, FriendRecord* record) {
    return fn_1_164684(unused, findCurrentLicense(), key, record);
}


void* operator new(u32 size, EGG::Heap* heap, int alignment);

inline void Nwc24Manager::destroyInstance() {
    if (ptr_Nwc24Manager__6System != 0) {
        Nwc24Manager* instance = ptr_Nwc24Manager__6System;
        ptr_Nwc24Manager__6System = 0;
        delete instance;
    }
}

template <>
EGG::TDisposer<Nwc24Manager>::~TDisposer() {
    Nwc24Manager::destroyInstance();
}

extern "C" {
Nwc24Manager* fn_1_1585A8() {
    if (ptr_Nwc24Manager__6System == 0) {
        ptr_Nwc24Manager__6System = new Nwc24Manager(sCurrentHeap__Q23EGG4Heap);
    }
    return ptr_Nwc24Manager__6System;
}

void ServerMgr_destroyInstance() {
    Nwc24Manager::destroyInstance();
}

Nwc24Manager* Nwc24Manager_initStaticInstance(EGG::Heap* heap) {
    if (ptr_Nwc24Manager__6System == 0) {
        ptr_Nwc24Manager__6System = new (heap, 4) Nwc24Manager(sCurrentHeap__Q23EGG4Heap);
    }
    return ptr_Nwc24Manager__6System;
}
}

Nwc24Manager::Nwc24Manager(EGG::Heap* heap) {
    state = STATE_IDLE;
    result = RESULT_NONE;
    nwc24Error = 0;
    requestError = 0;
    isOpen = false;
    fileBuffer = (u8*)__nwa__FUlPQ23EGG4Heapi(0xBC00, heap, 0x20);
    competitionData = __nwa__FUlPQ23EGG4Heapi(0x5000, heap, 0x20);
    downloadError = 0;
    request = REQUEST_NONE;
    void* storage = __nw__FUlPQ23EGG4Heapi(0xB0, heap, 4);
    if (storage) storage = fn_1_166E44(storage);
    lbl_1_bss_4A60 = (StorageRequest*)storage;
    networkError = NETWORK_OK;
    wiiNumber = 0;
    isCancelled = false;
    isFileOutdated = false;
    sentGhosts = 0;
    sentInvitations = 0;
    sentLetters = 0;
    firstCompetition = 1;
    fileState = FILE_NONE;
    memset(newRecords, 0, sizeof(newRecords));
    memset(&wiiFriends, 0, sizeof(wiiFriends));
    memset(sentMiis, 0, sizeof(sentMiis));
    memset(ownGhosts, 0, sizeof(ownGhosts));
    taskThread = create__Q23EGG10TaskThreadFiiUlPQ23EGG4Heap(1, 26, 0x4000, 0);
    Nwc24Handler* h = (Nwc24Handler*)::operator new(sizeof(Nwc24Handler));
    if (h) h = (Nwc24Handler*)Nwc24Mgr_construct(h, heap);
    handler = h;
}

Nwc24Manager::~Nwc24Manager() {
    destroy__Q23EGG10TaskThreadFv(taskThread);
    delete handler;
    ::operator delete[](fileBuffer);
    ::operator delete[](competitionData);
    ::operator delete(lbl_1_bss_4A60);
    lbl_1_bss_4A60 = 0;
}

extern "C" {

void fn_1_158ACC() { fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1); }

void fn_1_158B6C() { fn_1_166E68(lbl_1_bss_4A60); }

void fn_1_158B78(Nwc24Manager* self, int request) { startRequest(self, request); }

void fn_1_158B98(Nwc24Manager* self) { finishRequest(self); }

void fn_1_158BAC(Nwc24Manager* self) {
    fn_1_166E68(lbl_1_bss_4A60);
    finishRequest(self);
}

int ServerMgr_getServerState(const Nwc24Manager* self) { return self->state; }

int ServerMgr_getState(const Nwc24Manager* self) { return self->result; }

int fn_1_158C00(const Nwc24Manager* self) {
    if (self->nwc24Error == 0) return 109999;
    return -self->nwc24Error;
}

int fn_1_158C1C(const Nwc24Manager* self) { return -self->requestError; }

int ServerMgr_getError(const Nwc24Manager* self) { return self->networkError; }

static inline bool hasEmptyFriendSlot(License* license) {
    FriendRecord record;
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (!record.load(license->friendRecords.friends[(u16)i])) return true;
    }
    return false;
}

// Can the player invite Wii friends?
bool ServerMgr_countFriendsToInviteViaMsgBoard(Nwc24Manager* self) {
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    return self->sentInvitations < 3 && (int)self->wiiFriends.count > 0 && DWC_CheckHasProfile(license->profile) && hasEmptyFriendSlot(license);
}

int fn_1_158D44(const Nwc24Manager* self) { return self->fileState; }

WiiFriendList* fn_1_158D4C(Nwc24Manager* self) { return &self->wiiFriends; }

// Adds a friend to a license. 0: exists already, 1: added, 2: no free slot
int fn_1_158D54(void* unused, License* license, const MiiId* key, int onlyChecks) {
    FriendRecord record;
    if (fn_1_164684(unused, license, key, &record)) return 0;
    u16 slot;
    if (fn_1_1643E0(license, &slot)) {
        if (!onlyChecks) {
            init__Q26System6FriendFUcPCUx(&record, (u8)slot, key);
            store__Q26System6FriendCFPQ26System9RawFriend(&record, license->friendRecords.friends[slot]);
        }
        return 1;
    }
    return 2;
}

void ServerMgr_update(Nwc24Manager* self) {
    if (self->state != STATE_RUNNING) return;
    switch (self->request) {
    case REQUEST_NONE: break;
    case REQUEST_START:
    case REQUEST_DOWNLOAD:
    case REQUEST_SEND_CHALLENGE:
    case REQUEST_READ_MESSAGES:
    case REQUEST_READ_CHALLENGE:
    case REQUEST_SEND_RECORDS:
    case REQUEST_DELETE_MESSAGES:
    case REQUEST_ADD_FRIENDS:
    case REQUEST_REMOVE_FRIEND:
    case REQUEST_ADD_FRIEND:
    case REQUEST_STOP_MESSAGES:
    case REQUEST_STOP_DOWNLOADS:
    case REQUEST_SEND_INVITATION:
    case REQUEST_SEND_LETTER:
    case REQUEST_REPLY:
    case REQUEST_START_MESSAGES:
        if (!isTaskExist__Q23EGG10TaskThreadCFv(self->taskThread)) finishRequest(self);
        break;
    case REQUEST_PLAYER_INFO: fn_1_159958(self); break;
    case REQUEST_COMPETITION_RANKING: fn_1_15ABF8(self); break;
    case REQUEST_FRIEND_INFO: {
        fn_1_166E8C(lbl_1_bss_4A60);
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            FriendInfoRequest* request = &self->friendInfo;
            memcpy(&request->out->mii, &request->info.mii, sizeof(MiiData));
            request->out->wiiNumber = request->info.wiiNumber;
            request->out->location = request->info.location;
            request->out->versusRating = request->info.versusRating;
            request->out->battleRating = request->info.battleRating;
            request->out->region = (u8)request->info.gameCode;
            if (request->addsFriend && !KeepErrorSuspendSched(self->networkError)) {
                fn_1_166E68(lbl_1_bss_4A60);
                self->request = REQUEST_ADD_FRIEND;
                request__Q23EGG10TaskThreadFPFPv_vPvPv(self->taskThread, fn_1_15F508, self, 0);
                return;
            }
            self->result = RESULT_OK;
            fn_1_166E68(lbl_1_bss_4A60);
            finishRequest(self);
            return;
        }
        fn_1_165178(self);
        fn_1_166E68(lbl_1_bss_4A60);
        finishRequest(self);
        break;
    }
    case REQUEST_RANKING:
    case REQUEST_GHOST_DATA:
    case REQUEST_GHOST:
    case REQUEST_RIVAL_GHOST:
    case REQUEST_SPECIAL_GHOST:
        fn_1_166E8C(lbl_1_bss_4A60);
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            switch (self->request) {
            case REQUEST_RANKING: {
                RawRanking* ranking = &self->ranking.raw;
                bool isValid = true;
                for (int i = 0; i < ranking->count; i++) {
                    if (!RFL_checkValidRaw(&ranking->entries[i].data.mii)) isValid = false;
                }
                if (isValid) {
                    if (self->ranking.course < COURSE_COUNT) fn_1_1594A4(self, self->ranking.mode, self->ranking.course, ranking);
                    for (int i = 0; i < ranking->count; i++) {
                        int time = ranking->entries[i].time;
                        fn_1_15C444(&self->ranking.out->entries[i].time, time);
                        const RawRankingData* data = ranking->getData(i); fn_1_15C4C0(self, &self->ranking.out->entries[i].data, data);
                    }
                    self->ranking.out->count = ranking->count;
                    self->result = RESULT_OK;
                } else {
                    self->requestError = -10318;
                    self->result = RESULT_DATA_ERROR;
                }
                break;
            }
            case REQUEST_GHOST_DATA: {
                GhostDataRequest* request = &self->ghostData;
                if ((u32)request->size <= 0x200) {
                    self->result = RESULT_DATA_ERROR;
                    self->requestError = -10365;
                } else {
                    if (!fn_1_164D3C(request->out, (const GhostFileHeader*)request->data, request->size, 0)) {
                        self->result = RESULT_DATA_ERROR;
                        self->requestError = -10369;
                    } else {
                        self->result = RESULT_OK;
                    }
                }
                break;
            }
            case REQUEST_GHOST:
            case REQUEST_RIVAL_GHOST:
            case REQUEST_SPECIAL_GHOST:
                if (self->request == REQUEST_SPECIAL_GHOST && self->ghost.size == 0) {
                    self->result = RESULT_DATA_ERROR;
                    self->requestError = -10345;
                } else if (!ServerMgr_createRKGFromRKG(self->ghost.ghost, self->ghost.data, self->ghost.type)) {
                    int request = self->request;
                    self->result = RESULT_DATA_ERROR;
                    if (request == REQUEST_GHOST) self->requestError = -10339;
                    else if (request == REQUEST_RIVAL_GHOST) self->requestError = -10359;
                    else self->requestError = -10349;
                } else {
                    int request = self->request;
                    if (request == REQUEST_GHOST) fn_1_159380(self, *(const System::RawGhostFile*)self->ghost.ghost);
                    else if (request == REQUEST_SPECIAL_GHOST) fn_1_15AF1C(self, self->ghost.id);
                    self->result = RESULT_OK;
                }
                break;
            }
        } else {
            fn_1_165178(self);
        }
        fn_1_166E68(lbl_1_bss_4A60);
        finishRequest(self);
        break;
    default: break;
    }
}

// Remembers the player's own ghost that was sent, for the ranking
void fn_1_159380(Nwc24Manager* self, const System::RawGhostFile& file) {
    System::GhostFile ghost(file);
    int course;
    RawRankingData* data;
    if ((course = ghost.course) < 0 || course >= COURSE_COUNT) goto end;
    switch (ghost.type) {
    case 2:
        self->ownGhosts[course][0].time = (ghost.time.minutes * 60 + ghost.time.seconds) * 1000 + ghost.time.milliseconds;
        data = &self->ownGhosts[ghost.course][0].data;
        break;
    case 3:
        self->ownGhosts[course][1].time = (ghost.time.minutes * 60 + ghost.time.seconds) * 1000 + ghost.time.milliseconds;
        data = &self->ownGhosts[ghost.course][1].data;
        break;
    default: goto end;
    }
    memcpy(data, &ghost.mii, sizeof(MiiData));
    data->controller = ghost.controller;
    data->character = ghost.character;
    data->vehicle = ghost.vehicle;
    data->location = ghost.location >> 24;
end:
    return;
}
}

// A sorted list in which the server's ranking and the player's own times are merged
struct RankingList {
    struct Node {
        union {
            RawRankingEntry entry;
            Node* nextFree;
        };
        nw4r::ut::Node link;
    };
    struct Iterator {
        Node* node;
        Node* next;
        Iterator(Node* first) {
            node = first;
            if (first) next = (Node*)first->link.succ;
        }
        Iterator& operator++() {
            node = next;
            if (node) next = (Node*)next->link.succ;
            return *this;
        }
        bool operator!=(Iterator other) const { return node != other.node; }
    };

    Node* freeNodes;
    Node* allNodes;
    nw4r::ut::List list;
    u32 capacity;
    Node nodes[12];

    RankingList() {
        allNodes = 0;
        capacity = 0;
        u32* words = (u32*)nodes;
        freeNodes = nodes;
        for (int i = 0; i < 11; i++) words[i * 23] = (u32)&words[(i + 1) * 23];
        words[11 * 23] = 0;
        allNodes = nodes;
        nw4r::ut::List_Init(&list, 0x54);
        capacity = 12;
    }
    Node* allocate() {
        if (!freeNodes) return 0;
        Node* node = freeNodes;
        freeNodes = node->nextFree;
        return node;
    }
    void append(const RawRankingEntry& entry) {
        Node* node = allocate();
        node->entry = entry;
        nw4r::ut::List_Append(&list, node);
    }
    Node* find(const RawRankingEntry* entry) {
        Node* node = 0;
        while ((node = (Node*)nw4r::ut::List_GetNext(&list, node)) != 0) {
            if (memcmp(node, entry, sizeof(RawRankingEntry)) == 0) return node;
        }
        return 0;
    }
    Node* getNext(Node* node) { return (Node*)nw4r::ut::List_GetNext(&list, node); }
    Node* getPrevious(Node* node) { return (Node*)nw4r::ut::List_GetPrev(&list, node); }
    void appendNew(const RawRankingEntry* entry) { if (find(entry) == 0) append(*entry); }
    void sort() {
        Node* target;
        Node* next;
        Node* node = (Node*)nw4r::ut::List_GetNth(&list, 1);
        while (node != 0) {
            next = (Node*)nw4r::ut::List_GetNext(&list, node);
            Node* previous = (Node*)nw4r::ut::List_GetPrev(&list, node);
            Node* it = previous;
            if (previous->entry.time - node->entry.time > 0) {
                while ((previous = getPrevious(previous)) != 0) {
                    if (previous->entry.time - node->entry.time <= 0) break;
                }
                target = (Node*)nw4r::ut::List_GetNext(&list, previous);
                nw4r::ut::List_Remove(&list, node);
                nw4r::ut::List_Insert(&list, target, node);
            }
            node = next;
        }
    }
    Iterator begin() const { return Iterator((Node*)nw4r::ut::List_GetNext(&list, 0)); }
    Iterator end() const { return Iterator(0); }
};

extern "C" {
void fn_1_1594A4(Nwc24Manager* self, int mode, int course, RawRanking* ranking) {
    RankingList list;
    RawRankingEntry* entries = ranking->entries;
    for (int i = 0; i < ranking->count; i++) list.append(entries[i]);
    if (mode == 1) {
        if (self->ownGhosts[course][0].time != 0) list.appendNew(&self->ownGhosts[course][0]);
    }
    if (self->ownGhosts[course][1].time != 0) list.appendNew(&self->ownGhosts[course][1]);
    list.sort();
    ranking->count = 0;
    for (RankingList::Iterator it = list.begin(); it != list.end(); ++it) {
        ranking->entries[ranking->count] = it.node->entry;
        ranking->count++;
        if (ranking->count >= 10) break;
    }
}

void* fn_1_1598C0(void* self, int freeMemory) {
    if (self && freeMemory > 0) ::operator delete(self);
    return self;
}

void* fn_1_159900(void* self, int freeMemory) {
    if (self && freeMemory > 0) ::operator delete(self);
    return self;
}

int fn_1_159940(const RawRankingEntry* a, const RawRankingEntry* b) { return a->time - b->time; }

int fn_1_159950(const RawRankingEntry* a, const RawRankingEntry* b) { return memcmp(a, b, sizeof(RawRankingEntry)); }
}

extern "C" {
static inline bool isCourseSet(const u32& courses, int course) {
    int slot = getSlotForCourseId(course);
    if ((u16)slot <= 31) return (courses & (1 << (u8)slot)) != 0;
    return false;
}
static inline void clearCourse(u32& courses, int course) {
    int slot = getSlotForCourseId(course);
    if ((u16)slot <= 31) courses &= ~(1 << (u8)slot);
}
static inline void failRequest(Nwc24Manager* self) {
    fn_1_165178(self);
    stopStorage(self);
}
static inline void endRequest(Nwc24Manager* self) {
    self->result = RESULT_OK;
    stopStorage(self);
}
static inline bool isBetterThanLimit(const Time& limit, const Time& time) {
    bool isBetter = !limit.isValid;
    if (!isBetter) isBetter = limit.minutes >= 999;
    if (!isBetter) isBetter = isSlowerThan(limit, time);
    return isBetter;
}

// Sends the player's data in steps: the Mii, a ghost for each course where the player is good enough, all new times, and
// the record and the ghost of the competition
void fn_1_159958(Nwc24Manager* self) {
    fn_1_166E8C(lbl_1_bss_4A60);
    if (fn_1_166E74(lbl_1_bss_4A60) != STORAGE_RUNNING && (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_LOGIN_ERROR || fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_CONNECTION_ERROR || fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_SERVICE_ERROR)) {
        failRequest(self);
        return;
    }
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    switch (self->playerInfo.step) {
    case PLAYER_INFO_SEND_MII:
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            s16 index = spInstance__Q26System15SaveDataManager->currentLicense;
            self->sentMiis[index].profileId = lbl_1_bss_4A30->profileId;
            memcpy(&self->sentMiis[index].mii, &self->playerInfo.info.mii, sizeof(MiiData));
        }
        self->playerInfo.course = 0;
        self->playerInfo.step = PLAYER_INFO_FIND_GHOST;
        break;
    case PLAYER_INFO_FIND_GHOST: {
        for (int course = self->playerInfo.course; course < COURSE_COUNT; course++) {
            if (isCourseSet(license->newGhosts, course)) {
                const LicenseRecord* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 0, course);
                if (fn_1_15C108(self, &self->distributedFile.courseRankings[course], &record->time)) {
                    requestGetDLdGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseIdb(sInstance__Q22UI10SectionMgr->saveGhostManager, 0, 0, course, 1);
                    self->playerInfo.course = course;
                    self->playerInfo.step = PLAYER_INFO_LOAD_GHOST;
                    return;
                }
            }
        }
        self->playerInfo.sendsTimes = true;
        Util::Random random;
        int courses[COURSE_COUNT];
        int count = 0;
        for (int course = 0; course < COURSE_COUNT; course++) {
            if (isCourseSet(license->newGhosts, course)) {
                courses[count] = course;
                count++;
            }
        }
        if (count == 0) {
            self->playerInfo.step = PLAYER_INFO_COLLECT_TIMES;
        } else {
            int course = courses[random.nextU32(count)];
            self->playerInfo.course = course;
            requestGetDLdGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseIdb(sInstance__Q22UI10SectionMgr->saveGhostManager, 0, 0, course, 1);
            self->playerInfo.step = PLAYER_INFO_LOAD_GHOST;
        }
        break;
    }
    case PLAYER_INFO_LOAD_GHOST:
        if (checkRequests__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager)) return;
        if (spInstance__Q26System15SaveDataManager->getGhost()->isValid()) {
            int course = self->playerInfo.course;
            if (fn_1_15A9E8(self, &self->playerInfo.ghost, getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 0, course), &self->playerInfo.info.mii, course)) {
                self->playerInfo.step = PLAYER_INFO_SEND_GHOST;
            } else {
                failRequest(self);
            }
        } else {
            self->playerInfo.step = PLAYER_INFO_FIND_GHOST;
            self->playerInfo.course++;
        }
        break;
    case PLAYER_INFO_SEND_GHOST:
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            clearCourse(license->newGhosts, self->playerInfo.course);
            clearCourse(license->newTimes, self->playerInfo.course);
            *self->playerInfo.wasSent = true;
        }
        if (self->playerInfo.sendsTimes) {
            self->playerInfo.step = PLAYER_INFO_COLLECT_TIMES;
        } else {
            self->playerInfo.step = PLAYER_INFO_FIND_GHOST;
            self->playerInfo.course++;
        }
        break;
    case PLAYER_INFO_COLLECT_TIMES: {
        union {
            RawRankingData data;
            u64 words[10];
        } player;
        memcpy(&player.data.mii, &self->playerInfo.info.mii, sizeof(MiiData));
        player.data.location = fn_1_165E94() >> 24;
        PlayerTimes* times = &self->playerInfo.times;
        times->count = 0;
        for (int course = 0; course < COURSE_COUNT; course++) {
            if (isCourseSet(license->newTimes, course)) {
                const LicenseRecord* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 0, course);
                times->courses[times->count] = course;
                times->times[times->count] = record->time.toMilliseconds();
                player.data.controller = record->controller;
                player.data.character = record->character;
                player.data.vehicle = record->vehicle;
                times->players[times->count] = player.data;
                times->count++;
                if (times->count >= 16) break;
            }
        }
        if (times->count > 0) {
            if (fn_1_167230(lbl_1_bss_4A60, times, false)) self->playerInfo.step = PLAYER_INFO_SEND_TIMES;
            else failRequest(self);
        } else {
            self->playerInfo.step = PLAYER_INFO_CHECK_COMPETITION;
        }
        break;
    }
    case PLAYER_INFO_SEND_TIMES:
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            PlayerTimes* times = &self->playerInfo.times;
            for (int i = 0; i < times->count; i++) clearCourse(license->newTimes, times->courses[i]);
            *self->playerInfo.wasSent = true;
            self->playerInfo.step = PLAYER_INFO_COLLECT_TIMES;
        } else {
            self->playerInfo.step = PLAYER_INFO_CHECK_COMPETITION;
        }
        break;
    case PLAYER_INFO_CHECK_COMPETITION: {
        Competition competition;
        LicenseRecord record;
        bool isGood = false;
        fn_1_166300(self, 0, &record);
        if (record.time.isValid && license->hasNewCompetitionRecord && getCompetitionWrapper(self, &competition) && competition.status == COMPETITION_OPEN) {
            Time limit;
            fn_1_704(&competition, &limit);
            isGood = isBetterThanLimit(limit, record.time);
        }
        if (isGood) {
            if (fn_1_15C108(self, &self->distributedFile.competitionRanking, &record.time)) {
                requestGetDLdGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseIdb(sInstance__Q22UI10SectionMgr->saveGhostManager, 5, 0, 0, 1);
                self->playerInfo.step = PLAYER_INFO_LOAD_COMPETITION_GHOST;
            } else {
                self->playerInfo.step = PLAYER_INFO_SEND_COMPETITION_TIME;
            }
        } else {
            endRequest(self);
        }
        break;
    }
    case PLAYER_INFO_SEND_COMPETITION_TIME: {
        LicenseRecord record;
        fn_1_166300(self, 0, &record);
        PlayerTimes* times = &self->playerInfo.times;
        times->count = 1;
        times->courses[0] = self->distributedFile.competitionCourse;
        times->times[0] = record.time.toMilliseconds();
        times->players[0].controller = record.controller;
        times->players[0].character = record.character;
        times->players[0].vehicle = record.vehicle;
        times->players[0].location = fn_1_165E94() >> 24;
        fn_1_162E64(self, &times->players[0].mii);
        if (fn_1_167230(lbl_1_bss_4A60, times, true)) self->playerInfo.step = PLAYER_INFO_WAIT_FOR_COMPETITION_TIME;
        else failRequest(self);
        break;
    }
    case PLAYER_INFO_WAIT_FOR_COMPETITION_TIME:
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            license->hasNewCompetitionRecord = false;
            *self->playerInfo.wasSent = true;
        }
        endRequest(self);
        break;
    case PLAYER_INFO_LOAD_COMPETITION_GHOST:
        if (checkRequests__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager)) return;
        if (spInstance__Q26System15SaveDataManager->getGhost()->isValid()) {
            LicenseRecord record;
            fn_1_166300(self, 0, &record);
            if (fn_1_15A9E8(self, &self->playerInfo.ghost, &record, &self->playerInfo.info.mii, self->distributedFile.competitionCourse)) {
                self->playerInfo.step = PLAYER_INFO_SEND_COMPETITION_GHOST;
            } else {
                failRequest(self);
            }
        } else {
            endRequest(self);
        }
        break;
    case PLAYER_INFO_SEND_COMPETITION_GHOST:
        if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
        if (fn_1_166E7C(lbl_1_bss_4A60) == STORAGE_OK) {
            license->hasNewCompetitionRecord = false;
            *self->playerInfo.wasSent = true;
        }
        endRequest(self);
        break;
    }
}

// Sends the ghost that was just loaded, with the player's Mii and location
int fn_1_15A9E8(void* unused, System::RawGhostFile* buffer, const LicenseRecord* record, const MiiData* mii, int course) {
    union { RawRankingData data; u64 words[10]; } player;
    memcpy(&player.data.mii, mii, sizeof(MiiData));
    System::RawGhostFile file = *spInstance__Q26System15SaveDataManager->getGhost();
    {
        System::GhostFile ghost(file);
        fn_1_162E64(unused, &ghost.mii);
        ghost.location = fn_1_165E94();
        ghost.writeHeaderUncompressed(file);
        compress__Q26System12RawGhostFileFRCQ26System12RawGhostFileRQ26System12RawGhostFile(&file, buffer);
    }
    player.data.location = fn_1_165E94() >> 24;
    player.data.controller = record->controller;
    player.data.character = record->character;
    player.data.vehicle = record->vehicle;
    int time = record->time.toMilliseconds();
    return fn_1_167090(lbl_1_bss_4A60, course, time, buffer, getSize__Q26System12RawGhostFileCFv(buffer), &player.data, course >= COURSE_COUNT);
}
}

extern "C" {
// Reads the player's place in a competition: first the regional ranking, then the worldwide one, then the next competition
void fn_1_15ABF8(Nwc24Manager* self) {
    fn_1_166E8C(lbl_1_bss_4A60);
    if (fn_1_166E74(lbl_1_bss_4A60) != STORAGE_RUNNING && fn_1_166E7C(lbl_1_bss_4A60) != STORAGE_OK) {
        fn_1_165178(self);
        stopStorage(self);
        return;
    }
    CompetitionRankingRequest* request = &self->competitionRanking;
    if (fn_1_166E74(lbl_1_bss_4A60) == STORAGE_RUNNING) return;
    bool isValid;
    if (request->step == 0) isValid = fn_1_166030(request->pair.regional);
    else isValid = fn_1_166030(request->pair.worldwide);
    if (isValid) {
        if (request->step == 0) {
            if (fn_1_1642A4(self, request->competition, 1, &request->pair.worldwide)) request->step = 1;
            else stopStorage(self);
        } else {
            if (fn_1_165F20(self, &request->pair, request->competition, 0xFF)) {
                *request->isDone = true;
                if (fn_1_15BDD4(self, &request->competition, 1)) {
                    if (fn_1_1642A4(self, request->competition, 0, &request->pair.regional)) request->step = 0;
                    else stopStorage(self);
                } else {
                    self->result = RESULT_OK;
                    stopStorage(self);
                }
            } else {
                self->requestError = -10325;
                self->result = RESULT_DATA_ERROR;
                stopStorage(self);
            }
        }
    } else {
        self->requestError = -10329;
        self->result = RESULT_DATA_ERROR;
        stopStorage(self);
    }
}

static inline int larger(int a, int b) { return a < b ? b : a; }
static inline int zero() { return 0; }
static inline int subtract(int a, int b) { return a - b; }
static inline SaveFile*& getSaveFile(SaveDataManager* manager) { return manager->file; }

// Marks a special ghost as downloaded, in place of one that is not offered any more
void fn_1_15AF1C(Nwc24Manager* self, int id) {
    SaveFile*& file = getSaveFile(spInstance__Q26System15SaveDataManager);
    bool isKnown = false;
    int i = zero();
    for (; i < 10; i++) {
        if (id == file->getSpecialGhost(i)) {
            isKnown = true;
            break;
        }
    }
    if (!isKnown) {
        for (int slot = 0; slot < 10; slot++) {
            bool isOffered = false;
            for (int j = 0; j < self->specialGhosts.count; j++) {
                if (self->specialGhosts.ghosts[j].id == file->getSpecialGhost(slot)) {
                    isOffered = true;
                    break;
                }
            }
            if (!isOffered) {
                file->getSpecialGhost(slot) = id;
                return;
            }
        }
    }
}

// Cancels the current request, if that is possible
int fn_1_15B064(Nwc24Manager* self) {
    if (self->state == STATE_RUNNING) {
        switch (self->request) {
        case REQUEST_SEND_RECORDS:
        case REQUEST_DELETE_MESSAGES:
        case REQUEST_ADD_FRIENDS:
        case REQUEST_ADD_FRIEND:
            self->isCancelled = true;
            return 1;
        case REQUEST_PLAYER_INFO:
        case REQUEST_FRIEND_INFO:
            self->result = RESULT_NONE;
            stopStorage(self);
            return 1;
        default: return 0;
        }
    }
    return 0;
}

int ServerMgr_getRKG(Nwc24Manager* self, void* out, int license) {
    if ((int)((GhostFileHeader*)self->fileBuffer)->version != 1) return 0;
    SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
    if (manager->rawLicenses[license].magic == LICENSE_MAGIC) {
        License* data = &manager->licenses[license];
        if (DWC_CheckHasProfile(data->profile)) {
            return fn_1_164CD0(out, (GhostFileHeader*)self->fileBuffer, 0x16000, data->profileId);
        }
        return 0;
    }
    return 0;
}

int fn_1_15B23C(Nwc24Manager* self, int course, int kind, CompetitionRanking* out) {
    if (self->fileState == FILE_READY) {
        const RankingEntry* entry;
        if (kind == 0) entry = &self->distributedFile.courseRankings[course].regional;
        else entry = &self->distributedFile.courseRankings[course].worldwide;
        bool isValid = false;
        bool isInRanking = false;
        bool hasRank = false;
        bool hasTimes = false;
        if (!(entry->time == 0 || entry->bestTime == 0)) hasTimes = true;
        if (hasTimes) {
            if (entry->rank >= 0) hasRank = true;
        }
        if (hasRank) {
            if (entry->rank <= 100) isInRanking = true;
        }
        if (isInRanking) {
            if (RFL_checkValidRaw(&entry->mii) != 0) isValid = true;
        }
        if (isValid) {
            fn_1_15C2B8(out, entry);
            return 1;
        }
        return 0;
    }
    return 0;
}

bool fn_1_15B498(const RankingEntry* entry) {
    return entry->time != 0 && entry->bestTime != 0 && entry->rank >= 0 && entry->rank <= 100 && RFL_checkValidRaw(&entry->mii) != 0;
}

int fn_1_15B504(Nwc24Manager* self, int competition, int kind, CompetitionRanking* out, bool* isFinal) {
    if (self->fileState == FILE_READY) {
        SaveFile*& file = spInstance__Q26System15SaveDataManager->file;
        s16 slot = findCompetition__Q26System13RawGlobalSaveCFl(&file->rankings, competition);
        if (slot == -1) return 0;
        RankingPair* pair = file->rankings.get((u8)slot);
        switch (kind) {
        case 0:
            fn_1_15C2B8(out, &pair->regional);
            if (isFinal) *isFinal = pair->regional.flags == 0xFF;
            break;
        case 1:
            fn_1_15C2B8(out, &pair->worldwide);
            if (isFinal) *isFinal = pair->worldwide.flags == 0xFF;
            break;
        }
        int lowest = fn_1_15B90C(self, kind);
        if (lowest != 0) {
            int rank = (out->rank * 100) / lowest;
            out->rank = rank;
            if (rank < 0 || 100 < rank) out->rank = 100;
        } else {
            out->rank = 100;
        }
        return 1;
    }
    return 0;
}

static inline int findLowestRank(Nwc24Manager* self, int kind, int lowest, SaveFile*& file) {
    int i;
    for (i = 0; i < 10; i++) {
        int competition = self->distributedFile.competition - i;
        if (competition <= 0) break;
        s16 slot = findCompetition__Q26System13RawGlobalSaveCFl(&file->rankings, competition);
        if (slot == -1) break;
        RankingPair* pair = file->rankings.get((u8)slot);
        switch (kind) {
        case 0:
            if (lowest < pair->regional.rank) lowest = pair->regional.rank;
            break;
        case 1:
            if (lowest < pair->worldwide.rank) lowest = pair->worldwide.rank;
            break;
        }
    }
    return lowest;
}

#pragma auto_inline off
int fn_1_15B90C(Nwc24Manager* self, int kind) {
    if (self->fileState == FILE_READY) return findLowestRank(self, kind, 0, spInstance__Q26System15SaveDataManager->file);
    return 0;
}
#pragma auto_inline reset

bool fn_1_15BA00(Nwc24Manager* self) {
    int competition[2];
    return fn_1_15BDD4(self, competition, 1);
}

int fn_1_15BA28(Nwc24Manager* self, int* first) {
    if (self->fileState == FILE_READY) {
        bool isMissing = findCompetition__Q26System13RawGlobalSaveCFl(&spInstance__Q26System15SaveDataManager->file->rankings, self->distributedFile.competition) == -1;
        int competition;
        if (fn_1_15BDD4(self, &competition, 0)) {
            if (competition < self->distributedFile.competition) {
                *first = fn_1_15BCB8(self, larger(competition + 1, self->firstCompetition));
                return *first < self->distributedFile.competition || !isMissing;
            }
            return 0;
        } else {
            *first = fn_1_15BCB8(self, larger(self->distributedFile.competition - 9, self->firstCompetition));
            return *first < self->distributedFile.competition || !isMissing;
        }
    }
    return 0;
}

// The first competition since "first" that all later ones up to the current have a title for
int fn_1_15BCB8(Nwc24Manager* self, int first) {
    if (self->distributedFile.competition <= self->firstCompetition) return self->firstCompetition;
    for (int i = self->distributedFile.competition - 1; i >= first; i--) {
        u32 message;
        if (!fn_1_15BF34(self, i, &message) || fn_1_15BFDC(self, i) == 0) return i + 1;
    }
    return first;
}

bool ServerMgr_checkNWC24Available(const Nwc24Manager* self) { return self->isFileOutdated; }

// Finds a competition for which the ranking is missing or not final
bool fn_1_15BDD4(Nwc24Manager* self, int* competition, int checksFlags) {
    if (self->fileState == FILE_READY) {
        SaveFile*& file = spInstance__Q26System15SaveDataManager->file;
        for (int i = 0; i < 10; i++) {
            if (fn_1_15C650(self) != COMPETITION_NONE && i == 0) continue;
            int id = subtract(self->distributedFile.competition, i);
            if (id < self->firstCompetition) break;
            s16 slot = findCompetition__Q26System13RawGlobalSaveCFl(&file->rankings, id);
            if (slot == -1) {
                *competition = id;
                return 1;
            }
            if (checksFlags) {
                RankingPair* pair = file->rankings.get((u8)slot);
                if (pair->regional.flags != 0xFF || pair->worldwide.flags != 0xFF) {
                    *competition = id;
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}

#pragma auto_inline off
bool fn_1_15BF34(Nwc24Manager* self, int competition, u32* message) {
    u32 number = 0;
    u32 index;
    *message = 0;
    if (self->fileState == FILE_READY && fn_1_15C06C(self, competition, (int*)&index)) {
        if (fn_1_15D2B4(&self->distributedFile.text[index], (int*)&number)) {
            if (number <= 66) {
                *message = number;
                return true;
            }
            return false;
        }
        return false;
    }
    return false;
}

#pragma auto_inline reset

const wchar_t* fn_1_15BFDC(Nwc24Manager* self, int competition) {
    int index;
    if (self->fileState == FILE_READY && fn_1_15C06C(self, competition, &index)) {
        for (int i = 0; i < 0x3F; i++) {
            if (self->distributedFile.text[index + i] == L' ') return &self->distributedFile.text[index + i + 1];
        }
    }
    return 0;
}

bool fn_1_15C06C(Nwc24Manager* self, int competition, int* index) {
    *index = 0;
    int current = self->distributedFile.competition;
    while (*index < 0x27C) {
        u32 i = *index;
        if (self->distributedFile.text[i] == 0) {
            if (self->distributedFile.text[i + 1] == 0) {
                if (self->distributedFile.text[i + 2] == L'\r' && self->distributedFile.text[i + 3] == L'\n') return false;
                *index += 2;
                current--;
            }
        }
        if (current == competition) return true;
        if (current < competition) return false;
        *index += 1;
    }
    return false;
}

// Is a time good enough for the rankings?
bool fn_1_15C108(Nwc24Manager* self, const RankingPair* limits, const Time* time) {
    if (self->fileState == FILE_READY) {
        u32 total = (time->minutes * 60 + time->seconds) * 1000 + time->milliseconds;
        if (limits->regional.limit == 0 || limits->worldwide.limit == 0) return true;
        return limits->regional.limit > total || limits->worldwide.limit > total;
    }
    return true;
}

bool ServerMgr_hasCourseNewFriendRecord(Nwc24Manager* self, int course) {
    bool isNew = false;
    s16 license = spInstance__Q26System15SaveDataManager->currentLicense;
    if ((1 << course) & self->newRecords[license]) {
        if (fn_1_165720(course)) isNew = true;
    }
    return isNew;
}

bool fn_1_15C264(Nwc24Manager* self, u64* ticks) {
    if (self->fileState == FILE_READY) {
        u64 ticksPerSecond = *(volatile u32*)0x800000F8;
        ticksPerSecond >>= 2;
        u64 seconds = *(u64*)self->distributedFile.serverTime;
        *ticks = ticksPerSecond * seconds;
        return true;
    }
    return false;
}

void fn_1_15C2B8(CompetitionRanking* out, const RankingEntry* entry) {
    out->rank = entry->rank;
    out->difference = (float)(entry->time - entry->bestTime) / 50.0f;
    fn_1_15C444(&out->time, entry->time);
    fn_1_15C444(&out->bestTime, entry->bestTime);
    memcpy(&out->mii, &entry->mii, 0x64);
    out->controller = entry->controller;
    out->character = entry->character;
    out->vehicle = entry->vehicle;
    out->location = entry->location;
    memcpy(out->message, entry->message, 0x64);
}

void fn_1_15C444(Time* self, int milliseconds) {
    self->isValid = true;
    self->minutes = (u16)(milliseconds / 60000);
    self->seconds = (u8)((milliseconds % 60000) / 1000);
    self->milliseconds = (u16)(milliseconds % 1000);
}

void fn_1_15C4C0(void* unused, RankingData* out, const RawRankingData* data) {
    memcpy(out, data, sizeof(MiiData));
    out->controller = data->controller;
    out->character = data->character;
    out->vehicle = data->vehicle;
    out->location = data->location;
}

bool getCompetitionWrapper(Nwc24Manager* self, Competition* out) {
    if (self->fileState == FILE_READY) {
        out->status = fn_1_15C650(self);
        out->id = self->distributedFile.competition;
        if (out->status != COMPETITION_NONE) {
            out->isNew = findCompetition__Q26System13RawGlobalSaveCFl(&spInstance__Q26System15SaveDataManager->file->rankings, out->id) == -1;
        } else {
            out->isNew = true;
        }
        if (out->status == COMPETITION_NONE) {
            out->title = 0;
            out->titleLength = 0;
            return true;
        } else {
            isCompetitionValid(out, self->competitionData);
            out->title = self->distributedFile.title;
            out->titleLength = wcslen(self->distributedFile.title);
            return out->titleLength <= 0x3F;
        }
    }
    return false;
}

int fn_1_15C650(Nwc24Manager* self) {
    if (self->fileState == FILE_READY && self->firstCompetition <= self->distributedFile.competition) {
        switch (self->distributedFile.competitionStatus) {
        case 1: return COMPETITION_OPEN;
        case 2: return COMPETITION_CLOSED;
        }
    }
    return COMPETITION_NONE;
}

void fn_1_15C6A0(Nwc24Manager* self, void* out) { isCompetitionValid(out, self->competitionData); }

// The text that explains the current competition
const wchar_t* fn_1_15C6B0(Nwc24Manager* self, u32* length) {
    if (self->fileState == FILE_READY) {
        for (int i = 0; i < 0x27C; i++) {
            if (self->distributedFile.text[i] == 0 && self->distributedFile.text[i + 1] == 0 && self->distributedFile.text[i + 2] == L'\r' && self->distributedFile.text[i + 3] == L'\n') {
                u32 size = wcslen(&self->distributedFile.text[i + 4]);
                *length = size;
                if (size <= 0x27F) return self->textAt(i + 4);
                return 0;
            }
        }
    }
    return 0;
}

SpecialGhosts* ServerMgr_getSpecialGhostInfo(Nwc24Manager* self) {
    if (self->fileState == FILE_READY) return &self->specialGhosts;
    return 0;
}

bool fn_1_15C798(Nwc24Manager* self) {
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    startThread(self, REQUEST_START, fn_1_15C818);
    return true;
}
}

extern "C" {
// Prepares everything when the game's menu starts: updates the download tasks and reads the file of the day
void fn_1_15C818(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
        goto end;
    }
    NWC24GetMyUserId(&self->wiiNumber);
    error = fn_1_1620EC(&self->wiiFriends);
    if (error != 0 && KeepErrorSuspendSched(error)) {
        self->networkError = error;
        self->result = RESULT_OK;
        goto end;
    }
    if (!spInstance__Q26System15SaveDataManager->sendsRecords) {
        self->result = RESULT_OK;
        goto end;
    }
    self->fileState = FILE_WAITING;
    error = fn_1_164818(self, 2);
    if (error != 0) {
        if (KeepErrorSuspendSched(error)) self->networkError = error;
        self->result = RESULT_OK;
        goto end;
    }
    if (fn_1_15CFA8(self, self->fileBuffer) == DL_FILE_ERROR) {
        self->result = RESULT_FILE_ERROR;
        self->downloadError = fn_1_1682C4(&self->downloadManager);
        goto end;
    }
    memset(self->fileBuffer, 0, 0xBC00);
    if (fn_1_16849C(&self->downloadManager, self->fileBuffer, 0xBC00, ghostFileTask.file, 0) == DL_FILE_ERROR) {
        self->result = RESULT_FILE_ERROR;
        self->downloadError = fn_1_1682C4(&self->downloadManager);
        goto end;
    }
    {
        char url[0xEC];
        fn_1_165370(url, 0xEB);
        DlTaskConfig config;
        config = distributedFileTask;
        (const char* volatile&)config.url = url;
        if (fn_1_16838C(&self->downloadManager, config, 2, 0, false) == DL_OK) {
            CalendarTime now;
            if (self->fileState == FILE_READY && NETGetUniversalCalendar(&now)) {
                s64 seconds = OSCalendarTimeToTicks(&now) / (*(u32*)0x800000F8 >> 2);
                self->isFileOutdated = seconds - *(s64*)self->distributedFile.serverTime > 108000;
            } else {
                self->isFileOutdated = true;
            }
        } else {
            self->isFileOutdated = false;
            error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
            if (KeepErrorSuspendSched(error)) {
                self->networkError = error;
                self->result = RESULT_OK;
                goto end;
            }
        }
        if (fn_1_165494(url, 0xEB)) {
            const DlTaskConfig& ghostTask = ghostFileTask;
            config = ghostTask;
            (const char* volatile&)config.url = url;
            if (fn_1_16838C(&self->downloadManager, config, 1, 0, false) != DL_OK) {
                error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
                if (KeepErrorSuspendSched(error)) {
                    self->networkError = error;
                    self->result = RESULT_OK;
                    goto end;
                }
            }
        }
        if (spInstance__Q26System15SaveDataManager->file->rankings.settings & 8) {
            DlTask task;
            int found = fn_1_168C18(&self->downloadManager, &task, 3);
            if (found == DL_OK) {
                fn_1_165A94(url, 0xEB);
                config = messageTask;
                config.url = url;
                if (fn_1_16838C(&self->downloadManager, config, 3, 0, false) != DL_OK) {
                    error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
                    if (KeepErrorSuspendSched(error)) {
                        self->networkError = error;
                        self->result = RESULT_OK;
                        goto end;
                    }
                }
            } else if (found == DL_NOT_FOUND) {
                spInstance__Q26System15SaveDataManager->file->rankings.settings &= ~8;
            } else {
                error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
                if (KeepErrorSuspendSched(error)) {
                    self->networkError = error;
                    self->result = RESULT_OK;
                    goto end;
                }
            }
        } else if (fn_1_168674(&self->downloadManager, 3) != DL_OK) {
            error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
            if (KeepErrorSuspendSched(error)) {
                self->networkError = error;
                self->result = RESULT_OK;
                goto end;
            }
        }
    }
    self->result = RESULT_OK;
end:
    fn_1_1647AC(self);
    fn_1_165D7C(self);
}

// Reads the downloaded file and takes the news, the rankings and the competition from it
int fn_1_15CFA8(Nwc24Manager* self, u8* buffer) {
    memset(buffer, 0, 0xBC00);
    int result = fn_1_16849C(&self->downloadManager, buffer, 0xBC00, distributedFileTask.file, 0);
    if (result == DL_OK && fn_1_165270(buffer, 2)) {
        self->fileState = FILE_READY;
        memcpy(&self->distributedFile, buffer, 0x41C0);
        fn_1_165BB8(&self->specialGhosts, buffer);
        u32 offset = *(u32*)(buffer + 0x7E8);
        if (offset != 0) {
            u32 size = *(u32*)(buffer + 0x7EC);
            if (size != 0 && size <= 0x5000 && offset + size < 0xBC00) memcpy(self->competitionData, buffer + offset, size);
        }
        if (self->distributedFile.competitionStatus == 1 || self->distributedFile.competitionStatus == 2) {
            fn_1_165F20(self, &self->distributedFile.competitionRanking, self->distributedFile.competition, self->distributedFile.rankingFlags);
            fn_1_166088(self);
            int first = 1;
            if (fn_1_15D2B4(self->distributedFile.text, &first)) {
                if (first >= 1) self->firstCompetition = first;
                else self->firstCompetition = 1;
            } else {
                self->firstCompetition = 1;
            }
        }
    }
    return result;
}

// Reads the number at the start of a text
bool fn_1_15D2B4(const wchar_t* text, int* out) {
    char digits[12];
    int number = 0;
    memset(digits, 0, sizeof(digits));
    for (int i = 0; i < 10; i++) {
        u16 character = text[i];
        if (character == 0 || (u32)character == L' ') {
            digits[i] = ' ';
            if (sscanf(digits, "%d", &number) != -1) {
                *out = number;
                return 1;
            }
            return 0;
        }
        digits[i] = (char)character;
    }
    return 0;
}

bool fn_1_15D380(Nwc24Manager* self, void* buffer) {
    self->isFileOutdated = false;
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->buffer = buffer;
    startThread(self, REQUEST_DOWNLOAD, fn_1_15D440);
    return true;
}

void fn_1_15D440(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        error = fn_1_164818(self, 2);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            error = fn_1_164B54(self, 2);
            if (error != 0) {
                self->networkError = error;
                self->result = RESULT_NETWORK_ERROR;
            } else {
                switch (fn_1_15CFA8(self, (u8*)self->buffer)) {
                case DL_NOT_FOUND:
                    self->networkError = NETWORK_GENERAL;
                    self->result = RESULT_NETWORK_ERROR;
                    break;
                case DL_FILE_ERROR:
                    self->downloadError = fn_1_1682C4(&self->downloadManager);
                    self->result = RESULT_FILE_ERROR;
                    break;
                default: self->result = RESULT_OK; break;
                }
            }
        }
    }
    fn_1_1647AC(self);
}

// Installs the script that looks for messages while the Wii is in standby
int fn_1_15D71C(Nwc24Manager* self, int isEmpty) {
    ScriptManager manager;
    ScriptFiles files;
    u8 script[0x200] __attribute__((aligned(32)));
    u8 storage[0x200] __attribute__((aligned(32)));
    u32 size;
    fn_1_168CB8(&manager);
    void* file = getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, 2, "mailCs/mail.kwb", &size);
    if (file) {
        memcpy(script, file, size);
        fn_1_15D808(self, (u32*)storage, isEmpty);
        files.script = script;
        files.scriptSize = size;
        files.storage = storage;
        files.storageSize = 0x200;
        int result = fn_1_168CCC(&manager, &files, false, true);
        if (result == 3) self->downloadError = fn_1_168CC4(&manager);
        return result;
    }
    return 0;
}

static inline bool isFriendConfirmed(const FriendRecords& records, const FriendRecord& record) {
    const FriendProfile* profiles = records.profiles;
    int state;
    if (!(record.flags & 1)) state = 0;
    else {
        state = 2;
        if (record.flags & 2) state = 1;
    }
    return state == 2 && DWC_isBuddyFriendData(&profiles[record.profileIndex]) != 0;
}

// The storage of the script: the profile ids of all friends
void fn_1_15D808(Nwc24Manager* self, u32* out, int isEmpty) {
    FriendRecord record;
    memset(out, 0, 0x200);
    if (isEmpty) out[0] = 0;
    else out[0] = 1;
    out[1] = 0;
    License* license;
    FriendProfile* profiles;
    FriendRecords* records;
    for (u32 i = 0; i < LICENSE_COUNT; i++) {
        SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
        if (manager->rawLicenses[(u8)i].magic != LICENSE_MAGIC) continue;
        license = &manager->licenses[(u8)i];
        profiles = license->friendRecords.profiles;
        records = &license->friendRecords;
        for (int j = 0; j < FRIEND_COUNT; j++) {
            if (record.load(license->friendRecords.friends[(u16)j])) {
                if (isFriendConfirmed(*records, record)) {
                    u32 id = profiles[record.profileIndex].id;
                    out[out[1] + 2] = id;
                    out[1]++;
                }
            }
        }
    }
}

bool fn_1_15D994(Nwc24Manager* self, const char* path) {
    u32 size;
    void* file = loadToMainRAM__Q23EGG9DvdRipperFPCcPUcPQ23EGG4HeapQ33EGG9DvdRipper15EAllocDirectionUlPUlPUl(path, self->competitionData, 0, 1, 0, 0, &size);
    return file != 0;
}

struct HashContext { u64 data[0xC8 / 8]; };

// Sends a ghost to a friend as a challenge
bool fn_1_15D9E0(Nwc24Manager* self, const MiiId* friendKey, const void* ghost) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    if (self->sentGhosts >= 5) {
        self->nwc24Error = 0;
        self->networkError = NETWORK_TOO_MANY_GHOSTS;
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    if (!((const System::RawGhostFile*)ghost)->isValid()) {
        self->nwc24Error = 0;
        self->networkError = NETWORK_GENERAL;
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    MiiId* key = &self->challenge.header.friendKey;
    u8* compressed = self->challenge.message.ghost;
    *key = *friendKey;
    HashContext keyHash;
    NETHMACInit(&keyHash, FUN_801d2724(), messageKey, sizeof(messageKey) - 1);
    NETHMACUpdate(&keyHash, key, sizeof(MiiId));
    FUN_801d2d18(&keyHash, self->challenge.header.hash);
    if (!compress__Q26System12RawGhostFileFRCQ26System12RawGhostFileRQ26System12RawGhostFile(ghost, compressed)) {
        self->nwc24Error = 0;
        self->networkError = NETWORK_GENERAL;
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    u32 size = getSize__Q26System12RawGhostFileCFv(compressed);
    HashContext ghostHash;
    NETHMACInit(&ghostHash, FUN_801d2724(), messageKey, sizeof(messageKey) - 1);
    NETHMACUpdate(&ghostHash, compressed, size);
    FUN_801d2d18(&ghostHash, self->challenge.message.hash);
    FriendRecord record;
    fn_1_164684(self, findCurrentLicense(), friendKey, &record);
    self->challenge.wiiNumber = record.wiiNumber;
    startThread(self, REQUEST_SEND_CHALLENGE, fn_1_15DC94);
    return true;
}

void fn_1_15DC94(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        error = fn_1_15DDAC(self, self->challenge.wiiNumber, &self->challenge.message, &self->challenge.header);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            self->result = RESULT_OK;
            self->sentGhosts++;
        }
    }
    fn_1_1647AC(self);
}

int fn_1_15DDAC(Nwc24Manager* self, u64 wiiNumber, GhostMessage* message, ChallengeRequest::Header* header) {
    const char* subject = "challenge";
    u8* ghost = message->ghost;
    int error = fn_1_164818(self, 1);
    if (error != 0) return error;
    error = fn_1_164884(self, NWC24_BOX_SEND, getSize__Q26System12RawGhostFileCFv(ghost) + 0x30);
    if (error != 0) return error;
    NWC24MsgObj mail;
    error = NWC24InitMsgObj(&mail, NWC24_MESSAGE_RKSYS);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgToId(&mail, wiiNumber);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgSubject(&mail, subject, strlen(subject));
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgAttached(&mail, header, 0x1C, NWC24_BINARY);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgAttached(&mail, message, getSize__Q26System12RawGhostFileCFv(ghost) + 0x14, NWC24_BINARY);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgDWCId(&mail, lbl_1_bss_4A30->profileId);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24CommitMsg(&mail);
    if (error != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        return fn_1_164CC8(error);
    }
    int sent = fn_1_15DFA8(self, wiiNumber);
    int result = 0;
    if (sent != 0) result = sent;
    return result;
}

// Tells the friend's Wii to fetch the challenge
int fn_1_15DFA8(Nwc24Manager* self, u64 wiiNumber) {
    const char* subject = "challenge_s";
    u32 profileId = lbl_1_bss_4A30->profileId;
    NWC24MsgObj mail;
    int error = NWC24InitMsgObj(&mail, NWC24_MESSAGE_RKSYS);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgToId(&mail, wiiNumber);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgSubject(&mail, subject, strlen(subject));
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgAttached(&mail, &profileId, sizeof(profileId), NWC24_BINARY);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgDWCId(&mail, profileId);
    if (error != 0) return fn_1_164CC8(error);
    error = fn_1_168FC8(&mail, 0, 0);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24CommitMsg(&mail);
    if (error != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        return fn_1_164CC8(error);
    }
    return 0;
}

static inline int getFriendState(const FriendRecord& record) {
    if (!record.isUsed()) return 0;
    int state = 2;
    if (record.flags & 2) state = 1;
    return state;
}

// Sends the records of a license to all its friends, eight at a time
int fn_1_15E0FC(Nwc24Manager* self, SendRecordsRequest* request, u8 license) {
#ifdef __MWERKS__
    FriendRecordsMessage* records = &request->records;
#else
    FriendRecordsMessage* records = reinterpret_cast<FriendRecordsMessage*>(request->recordsBuf);
#endif
    if (!fn_1_162F14(self, records, license)) return 0;
    HashContext hash;
    NETHMACInit(&hash, FUN_801d2724(), messageKey, sizeof(messageKey) - 1);
    NETHMACUpdate(&hash, records, sizeof(FriendRecordsMessage));
    FUN_801d2d18(&hash, request->hash);
    FriendRecord record;
    u64 wiiNumbers[8];
    int count = 0;
    SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (record.load(manager->getLicense(license)->getFriend(i)) && getFriendState(record) == 2) {
            if (record.wiiNumber != 0) {
                wiiNumbers[count++] = record.wiiNumber;
                if (count >= 8) {
                    int error = fn_1_15E2A0(self, wiiNumbers, 8, request->hash, license);
                    count = 0;
                    if (error != 0) return error;
                }
            }
        }
    }
    if (count > 0) {
        int error = fn_1_15E2A0(self, wiiNumbers, count, request->hash, license);
        if (error != 0) return error;
    }
    return 0;
}

int fn_1_15E2A0(Nwc24Manager* self, const u64* wiiNumbers, int count, const void* records, int license) {
    NWC24MsgObj mail;
    const char* subject = "records";
    int error = fn_1_164818(self, 1);
    if (error != 0) return error;
    error = NWC24InitMsgObj(&mail, NWC24_MESSAGE_RKSYS);
    if (error != 0) return fn_1_164CC8(error);
    for (int i = 0; i < count; i++) {
        error = NWC24SetMsgToId(&mail, wiiNumbers[i]);
        if (error != 0) return fn_1_164CC8(error);
    }
    error = NWC24SetMsgSubject(&mail, subject, strlen(subject));
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgAttached(&mail, records, 0x444, NWC24_BINARY);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgTag(&mail, fn_1_165DD0(self, license));
    if (error != 0) return fn_1_164CC8(error);
    const License* data = &spInstance__Q26System15SaveDataManager->licenses[license];
    error = NWC24SetMsgDWCId(&mail, data->profileId);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24CommitMsg(&mail);
    if (error != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        return fn_1_164CC8(error);
    }
    return 0;
}

bool fn_1_15E490(Nwc24Manager* self, bool* hasNew, System::RawGhostFile* ghost) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->readMessages.hasNew = hasNew;
    *hasNew = false;
    self->readMessages.onlySearches = false;
    self->readMessages.ghost = ghost;
    self->readMessages.found = 0;
    startThread(self, REQUEST_READ_MESSAGES, fn_1_15E55C);
    return true;
}

void fn_1_15E55C(Nwc24Manager* self) {
    ReadMessagesRequest* request = &self->readMessages;
    int count = 0;
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        error = fn_1_15F814(self, request, &count);
        bool onlySearches = request->onlySearches;
        bool isEmpty = ((onlySearches != 0 && count == 0) ? true : false) || ((onlySearches == 0 && count <= 1) ? true : false);
        fn_1_15D71C(self, isEmpty);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            self->result = RESULT_OK;
        }
    }
    fn_1_1647AC(self);
}

bool fn_1_15E6CC(Nwc24Manager* self, bool* found) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->readMessages.hasNew = 0;
    self->readMessages.onlySearches = true;
    self->readMessages.ghost = 0;
    self->readMessages.found = found;
    memset(found, 0, 4);
    startThread(self, REQUEST_READ_CHALLENGE, fn_1_15E55C);
    return true;
}

bool fn_1_15E7A8(Nwc24Manager* self, MessageList* received, bool* wasSent) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    memset(received, 0, 0x194);
    ((SendRecordsRequest*)self->requestData)->received = received;
    ((SendRecordsRequest*)self->requestData)->wasSent = wasSent;
    startThread(self, REQUEST_SEND_RECORDS, (void (*)(Nwc24Manager*))fn_1_15E878);
    return true;
}

// Sends the records if they or the player's Mii changed, then reads those of the friends
static inline bool findMii(const MiiId* id, MiiData* out) {
    u16 index;
    if (RFLSearchOfficialData(id, &index)) {
        RFLGetStoreData(out, 0, index);
        return 1;
    }
    if (RFL_searchDefaultData(id, &index)) {
        RFLGetStoreData(out, 6, index);
        return 1;
    }
    return 0;
}
void fn_1_15E878(void* argument) {
    Nwc24Manager* self = (Nwc24Manager*)argument;
    SendRecordsRequest* request = (SendRecordsRequest*)self->requestData;
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        for (u32 i = 0; i < LICENSE_COUNT; i++) {
            SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
            if (manager->rawLicenses[(u8)i].magic == LICENSE_MAGIC) {
                License* license = &manager->licenses[(u8)i];
                u32 differences;
                MiiData mii;
                if (findMii(license->getMii(), &mii)) {
                    int comparison = fn_800CB3E0(0x79B, &differences, &mii, &license->sentMii);
                    if (license->recordsChanged || comparison == 1 || comparison == 3) {
                        int sendError = fn_1_15E0FC(self, request, (u8)i);
                        if (sendError == 0) {
                            license->recordsChanged = false;
                            license->sentMii = mii;
                            *request->wasSent = true;
                        } else if (KeepErrorSuspendSched(sendError)) {
                            self->networkError = sendError;
                            self->result = RESULT_NETWORK_ERROR;
                            goto end;
                        }
                    }
                }
            }
        }
        if (self->isCancelled) {
            self->result = RESULT_OK;
        } else {
            int readError = fn_1_15F694(self, request);
            if (KeepErrorSuspendSched(readError)) {
                self->networkError = readError;
                self->result = RESULT_NETWORK_ERROR;
            } else {
                self->result = RESULT_OK;
            }
        }
    }
end:
    fn_1_1647AC(self);
}

bool fn_1_15EB00(Nwc24Manager* self, MessageList* messages) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->messagesToDelete = messages;
    startThread(self, REQUEST_DELETE_MESSAGES, (void (*)(Nwc24Manager*))fn_1_15EBB0);
    return true;
}

void fn_1_15EBB0(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        for (u32 i = 0; i < self->messagesToDelete->count; i++) {
            error = NWC24DeleteMsg(1, self->messagesToDelete->getId(i));
            if (error != 0) {
                error = fn_1_164CC8(error);
                if (KeepErrorSuspendSched(error)) {
                    self->networkError = error;
                    self->result = RESULT_NETWORK_ERROR;
                    goto end;
                }
            }
            if (self->isCancelled) {
                self->result = RESULT_OK;
                goto end;
            }
        }
        self->result = RESULT_OK;
    }
end:
    fn_1_1647AC(self);
}

bool fn_1_15ED18(Nwc24Manager* self) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    startThread(self, REQUEST_ADD_FRIENDS, fn_1_15EDB8);
    return true;
}

void fn_1_15EDB8(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        for (u32 i = 0; i < LICENSE_COUNT; i++) {
            if (spInstance__Q26System15SaveDataManager->rawLicenses[(u8)i].magic == LICENSE_MAGIC) {
                error = fn_1_15EF10(self, (u8)i);
                if (KeepErrorSuspendSched(error)) {
                    self->networkError = error;
                    self->result = RESULT_NETWORK_ERROR;
                    goto end;
                }
            }
            if (self->isCancelled) {
                self->result = RESULT_OK;
                goto end;
            }
        }
        self->result = RESULT_OK;
    }
end:
    fn_1_1647AC(self);
}

static inline bool hasProfile(const License* license, const FriendRecord& record) {
    const FriendRecords* records = &license->friendRecords;
    const FriendProfile* profiles = records->profiles;
    return record.getState() == 2 && DWC_isBuddyFriendData(&profiles[record.profileIndex]) != 0;
}

static inline int registerFriend(const DWCFriendInfo* info) {
    DWCFriendInfo found __attribute__((aligned(32)));
    int error = NWC24SearchDWCFriendInfo(info, &found);
    if (error != 0) {
        error = fn_1_164CC8(error);
        if (KeepErrorSuspendSched(error)) return error;
        error = NWC24AddDWCFriendInfo(info);
        if (error == 0) {
            (void)0; // a message of the debug version
        } else {
            error = fn_1_164CC8(error);
            return error;
        }
    }
    return 0;
}

// Registers the friends of a license with WiiConnect24, so that they can send messages
int fn_1_15EF10(Nwc24Manager* self, u8 license) {
    DWCFriendInfo info __attribute__((aligned(32)));
    License* data = &spInstance__Q26System15SaveDataManager->licenses[license];
    FriendRecord record;
    const FriendRecords* records = &spInstance__Q26System15SaveDataManager->licenses[license].friendRecords;
    const FriendProfile* profiles = records->profiles;
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (record.load(data->friendRecords.friends[(u16)i])) {
            if (hasProfile(data, record)) {
                info.profileId = profiles[record.profileIndex].id;
                info.wiiNumber = record.getWiiNumber();
                s8 region = record.region;
                    info.gameCode = SystemManager_generateGameId(sInstance__Q26System13SystemManager, region);
                if (info.wiiNumber != 0) {
                    int error = registerFriend(&info);
                    if (KeepErrorSuspendSched(error)) return error;
                }
            }
        }
        if (self->isCancelled) return 0;
    }
    return 0;
}

bool fn_1_15F0F8(Nwc24Manager* self, const MiiId* friendKey) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->friendKey = *friendKey;
    startThread(self, REQUEST_REMOVE_FRIEND, (void (*)(Nwc24Manager*))fn_1_15F1DC);
    return true;
}

void fn_1_15F1DC(void* argument) {
    Nwc24Manager* self = (Nwc24Manager*)argument;
    MiiId* key = &self->friendKey;
    FriendRecord record;
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        const FriendProfile* profile = fn_1_164478(self, key);
        if (profile) {
            if (fn_1_1645A8(self, key, &record)) {
                if (record.getState() == 2) {
                    DWCFriendInfo info __attribute__((aligned(32)));
                    info.profileId = profile->id;
                    info.wiiNumber = record.getWiiNumber();
                    s8 region = record.region;
                    info.gameCode = SystemManager_generateGameId(sInstance__Q26System13SystemManager, region);
                    error = NWC24DeleteDWCFriendInfo(&info);
                    if (error != 0) {
                        self->networkError = fn_1_164CC8(error);
                        self->result = RESULT_NETWORK_ERROR;
                        goto end;
                    }
                }
            }
        }
        self->result = RESULT_OK;
    }
end:
    fn_1_1647AC(self);
}
}

extern "C" {
// Registers a new friend with WiiConnect24
void fn_1_15F508(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        DWCFriendInfo info __attribute__((aligned(32)));
            info.profileId = self->friendInfo.profileId;
        info.wiiNumber = self->friendInfo.info.wiiNumber;
        info.gameCode = SystemManager_generateGameId(sInstance__Q26System13SystemManager, (s8)(u8)self->friendInfo.info.gameCode);
        error = registerFriend(&info);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            self->result = RESULT_OK;
        }
    }
    fn_1_1647AC(self);
}

enum { MESSAGE_FOREIGN = 0, MESSAGE_UNKNOWN = 1, MESSAGE_CHALLENGE = 2, MESSAGE_CHALLENGE_SIGNAL = 3, MESSAGE_RECORDS = 4, MESSAGE_REPLY = 5 };

// Reads the records and the replies to invitations that friends have sent
int fn_1_15F694(Nwc24Manager* self, SendRecordsRequest* request) {
    NWC24MsgObj message;
    u32 remaining;
    u32 found;
    int kind;
    int error = FUN_801e51c8();
    if (error != 0) return fn_1_164CC8(error);
    remaining = 0;
    do {
        found = 0;
        error = NWC24SearchMsgs(&message, 1, &found, &remaining);
        if (error != 0) {
            error = fn_1_164CC8(error);
            if (KeepErrorSuspendSched(error)) return error;
        }
        if (found == 1) {
            error = fn_1_15FA58(self, &message, &kind);
            if (error == 0) {
                if (kind == MESSAGE_RECORDS) {
                    error = fn_1_15FBF0(self, &message, request);
                    if (error != 0 && KeepErrorSuspendSched(error)) return error;
                } else if (kind == MESSAGE_REPLY) {
                    error = fn_1_15FE94(self, &message, request);
                    if (error != 0 && KeepErrorSuspendSched(error)) return error;
                }
            } else if (KeepErrorSuspendSched(error)) {
                return error;
            }
        }
        if (self->isCancelled || request->received->count >= 100) return 0;
    } while (remaining != 0);
    return 0;
}

// Counts the challenges and reads the oldest one
int fn_1_15F814(Nwc24Manager* self, ReadMessagesRequest* request, int* count) {
    NWC24MsgObj message;
    u32 remaining;
    u32 oldest;
    u32 found;
    int kind;
    int license;
    s64 oldestTime;
    int error = FUN_801e51c8();
    if (error != 0) return fn_1_164CC8(error);
    remaining = 0;
    *count = 0;
    do {
        found = 0;
        error = NWC24SearchMsgs(&message, 1, &found, &remaining);
        if (error != 0) {
            error = fn_1_164CC8(error);
            if (KeepErrorSuspendSched(error)) return error;
        }
        if (found == 1) {
            error = fn_1_15FA58(self, &message, &kind);
            if (error == 0) {
                if (kind == MESSAGE_CHALLENGE) {
                    if (request->onlySearches) {
                        error = fn_1_1602F8(self, &message, request, &license);
                        if (error == 0) {
                            request->found[license] = true;
                            (*count)++;
                        } else if (KeepErrorSuspendSched(error)) {
                            return error;
                        }
                    } else {
                        error = fn_1_1602F8(self, &message, request, 0);
                        if (error == 0) {
                            CalendarTime date __attribute__((aligned(8)));
                            NWC24GetMsgDate(&message, &date);
                            s64 time = OSCalendarTimeToTicks(&date);
                            if (*count > 0) {
                                if (time < oldestTime) {
                                    oldestTime = time;
                                    NWC24GetMsgId(&message, &oldest);
                                }
                            } else {
                                oldestTime = time;
                                NWC24GetMsgId(&message, &oldest);
                            }
                            (*count)++;
                        } else if (KeepErrorSuspendSched(error)) {
                            return error;
                        }
                    }
                }
            } else if (KeepErrorSuspendSched(error)) {
                return error;
            }
        }
    } while (remaining != 0);
    if (!request->onlySearches && *count > 0) {
        error = NWC24GetMsgObj(&message, 1, oldest);
        if (error == 0) {
            error = fn_1_160854(self, &message, request);
            if (error != 0) return error;
        } else {
            return fn_1_164CC8(error);
        }
    }
    return 0;
}

// Finds out what a message is about, from its tag and the number of its attachments
int fn_1_15FA58(void* unused, const NWC24MsgObj* message, int* kind) {
    int type;
    u32 senderCode;
    u32 attachments;
    u16 tag;
    u32 gameCode = SystemManager_generateGameId(sInstance__Q26System13SystemManager, SystemManager_getRegionCode(sInstance__Q26System13SystemManager)[3]);
    int error = NWC24GetMsgAppId(message, &senderCode);
    if (error != 0) return fn_1_164CC8(error);
    if ((gameCode & ~0xFF) == (senderCode & ~0xFF)) {
        error = NWC24GetMsgType(message, &type);
        if (error != 0) return fn_1_164CC8(error);
        if (type == 1) {
            error = NWC24GetMsgTag(message, &tag);
            if (error != 0) return fn_1_164CC8(error);
            error = NWC24GetMsgNumAttached(message, &attachments);
            if (error != 0) return fn_1_164CC8(error);
            if (tag == 0 && attachments == 2) *kind = MESSAGE_CHALLENGE;
            else if (tag == 0 && attachments == 0) *kind = MESSAGE_CHALLENGE_SIGNAL;
            else if (tag == 0 && attachments == 1) *kind = MESSAGE_REPLY;
            else if (fn_1_165E74(unused, tag) && attachments == 1) *kind = MESSAGE_RECORDS;
            else *kind = MESSAGE_UNKNOWN;
        } else {
            *kind = MESSAGE_UNKNOWN;
        }
    } else {
        *kind = MESSAGE_FOREIGN;
    }
    return 0;
}

#pragma auto_inline off
int fn_1_15FBF0(Nwc24Manager* self, const NWC24MsgObj* message, SendRecordsRequest* request) {
    u32 id;
    int error = fn_1_160C4C(self, message, request->hash, 0x444, 0);
    if (error == 0) {
#ifdef __MWERKS__
        fn_1_1631B4(self, &request->records);
#else
        fn_1_1631B4(self, reinterpret_cast<FriendRecordsMessage*>(request->recordsBuf));
#endif
        int idError = NWC24GetMsgId(message, &id);
        if (idError != 0) {
            error = fn_1_164CC8(idError);
        } else {
            if (request->received->count < 100) {
                request->received->ids[request->received->count] = id;
                request->received->count++;
            }
            return 0;
        }
    }
    int deleteError = fn_1_16531C(self, message, 1);
    if (KeepErrorSuspendSched(deleteError)) return deleteError;
    return error;
}
#pragma auto_inline reset

// A Wii friend has accepted an invitation: registers them as a friend
int fn_1_15FE94(Nwc24Manager* self, const NWC24MsgObj* message, SendRecordsRequest* request) {

    u32 id;
    int error = fn_1_160C4C(self, message, request->hash, 0x444, 0);
    if (error == 0) {
        FriendKeys* keys = &request->keys;
        for (int i = 0; i < LICENSE_COUNT; i++) {
            SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
            if (manager->rawLicenses[(u8)i].magic == LICENSE_MAGIC) {
                License* license = manager->getLicense(i);
                if (DWC_CheckHasProfile(license->profile) && keys->receiver == fn_1_165D1C(license)) {
                    switch (fn_1_158D54(self, license, &keys->sender, 0)) {
                    case 0: goto end;
                    case 1:
                        error = NWC24GetMsgId(message, &id);
                        if (error != 0) {
                            error = fn_1_164CC8(error);
                            goto end;
                        }
                        if (request->received->count < 100) {
                            request->received->ids[request->received->count] = id;
                            request->received->count++;
                        }
                        return 0;
                    case 2: return 0;
                    }
                }
            }
        }
        error = 0;
    }
end:
    int deleteError = fn_1_16531C(self, message, 1);
    if (KeepErrorSuspendSched(deleteError)) return deleteError;
    return error;
}

#pragma auto_inline reset

// Finds a friend by the profile id, and also tells where the profiles and the records of the license are
static inline bool findFriendByProfile(License* license, int profileId, u32* index, FriendProfile*& profiles, FriendRecords*& records) {
    FriendRecord record;
    profiles = license->friendRecords.profiles;
    records = &license->friendRecords;
    for (u32 i = 0; i < FRIEND_COUNT; i++) {
        u16 slot = i;
        if (record.load(license->friendRecords.friends[slot])) {
            if (isFriendConfirmed(*records, record)) {
                if (profileId == (int)profiles[record.profileIndex].id) {
                    *index = i;
                    return true;
                }
            }
        }
    }
    return false;
}

// Checks that a challenge is for this Wii and comes from a friend. Sets the license that it is for, or checks the current one.
int fn_1_1602F8(Nwc24Manager* self, const NWC24MsgObj* message, ReadMessagesRequest* request, int* license) {
    License* data;
    FriendProfile* profiles;
    FriendProfile* currentProfiles;
    FriendRecords* currentRecords;
    FriendRecords* records;
    u64 receiver;
    u32 profileId;
    u32 index;
    NWC24GetMsgDWCId(message, &profileId);
    int error = fn_1_160C4C(self, message, &request->message, 0x2814, 0);
    if (error != 0) {
        int deleteError = fn_1_16531C(self, message, 1);
        if (KeepErrorSuspendSched(deleteError)) return deleteError;
        return error;
    }
    receiver = request->message.receiver;
    if (license) {
        for (int i = 0; i < LICENSE_COUNT; i++) {
            SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
            if (manager->rawLicenses[(u8)i].magic == LICENSE_MAGIC) {
                data = &manager->licenses[(u8)i];
                if (DWC_CheckHasProfile(data->profile) && receiver == fn_1_165D1C(data)) {
                    if (findFriendByProfile(data, profileId, &index, profiles, records)) {
                        *license = i;
                        return 0;
                    }
                }
            }
        }
        int deleteError = fn_1_16531C(self, message, 1);
        if (KeepErrorSuspendSched(deleteError)) return deleteError;
        return 1;
    }
    if (receiver == FriendMgr_createFriendCode(lbl_1_bss_4A30)) {
        License* current = spInstance__Q26System15SaveDataManager->findCurrentLicense();
        if (findFriendByProfile(current, profileId, &index, currentProfiles, currentRecords)) return 0;
    }
    return 1;
}

// Unpacks the ghost of a challenge
int fn_1_160854(Nwc24Manager* self, const NWC24MsgObj* message, ReadMessagesRequest* request) {
    FriendProfile* profiles;
    FriendRecords* records;
    u32 profileId;
    u32 index;
    NWC24GetMsgDWCId(message, &profileId);
    int error = fn_1_160C4C(self, message, &request->message, 0x2814, 1);
    if (error == 0) {
        if (!System::RawGhostFile::decompress(*(const System::RawGhostFile*)request->message.ghost, *request->ghost)) {
            error = 1;
            goto end;
        }
        License* license = spInstance__Q26System15SaveDataManager->findCurrentLicense();
        if (findFriendByProfile(license, profileId, &index, profiles, records)) {
            System::GhostFile ghost(*request->ghost);
            ghost.setType(index + 7);
            ghost.writeHeaderUncompressed(*request->ghost);
        } else {
            error = 1;
            goto end;
        }
        *request->hasNew = true;
        error = 0;
    }
end:
    int deleteError = fn_1_16531C(self, message, 1);
    if (KeepErrorSuspendSched(deleteError)) return deleteError;
    return error;
}

// Reads an attachment that starts with its hash, and checks it
int fn_1_160C4C(void* unused, const NWC24MsgObj* message, void* out, u32 size, int index) {
    u32 attachedSize;
    int error = NWC24GetMsgAttachedSize(message, index, &attachedSize);
    if (error != 0) return fn_1_164CC8(error);
    if (attachedSize <= 0x14) return NETWORK_GENERAL;
    error = NWC24ReadMsgAttached(message, index, out, size);
    if (error != 0) return fn_1_164CC8(error);
    if (!fn_1_162788(unused, (const u8*)out, (const u8*)out + 0x14, attachedSize - 0x14)) return NETWORK_GENERAL;
    return NETWORK_OK;
}

// Finds a friend by the profile id
bool fn_1_160E58(void* unused, License* license, int profileId, u32* index) {
    FriendRecord record;
    FriendProfile* profiles = license->friendRecords.profiles;
    FriendRecords* records = &license->friendRecords;
    for (u32 i = 0; i < FRIEND_COUNT; i++) {
        u16 slot = i;
        if (record.load(license->friendRecords.friends[slot])) {
            if (isFriendConfirmed(*records, record)) {
                if (profileId == (int)profiles[record.profileIndex].id) {
                    *index = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int fn_1_160F60(void* unused, License* license, const FriendRecord* record) {
    FriendProfile* profiles = license->friendRecords.profiles;
    int state;
    u32 flags = record->flags;
    if ((flags & 1) == 0) {
        state = 0;
    } else {
        state = 2;
        if (flags & 2) state = 1;
    }
    int result = 0;
    if (state == 2) {
        if (DWC_isBuddyFriendData(&profiles[record->profileIndex]) != 0) result = 1;
    }
    return result;
}

bool fn_1_160FDC(Nwc24Manager* self, u8 deletesAll) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->deletesAll = deletesAll;
    startThread(self, REQUEST_STOP_MESSAGES, fn_1_16108C);
    return true;
}

// Deletes the task that downloads the messages, or all tasks
void fn_1_16108C(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        if (self->deletesAll) {
            error = NWC24DeleteDlTasksForOptOut(*(u32*)SystemManager_getRegionCode(sInstance__Q26System13SystemManager), 1);
            if (error != 0) {
                self->networkError = fn_1_164CC8(error);
                self->result = RESULT_NETWORK_ERROR;
                goto end;
            }
        } else if (fn_1_168674(&self->downloadManager, 3) == DL_TASK_ERROR) {
            self->networkError = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
            self->result = RESULT_NETWORK_ERROR;
            goto end;
        }
        self->result = RESULT_OK;
    }
end:
    fn_1_1647AC(self);
}

bool fn_1_1611D4(Nwc24Manager* self) {
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    startThread(self, REQUEST_STOP_DOWNLOADS, fn_1_161258);
    return true;
}

// Deletes the game's three download tasks
void fn_1_161258(Nwc24Manager* self) {
    int tasks[3] = {2, 1, 3};
    int error;
    int* task;
    int i;
    error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        for (i = 0, task = tasks; i < 3; i++, task++) {
            if (fn_1_168674(&self->downloadManager, *task) == DL_TASK_ERROR) {
                error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
                if (KeepErrorSuspendSched(error)) {
                    self->networkError = error;
                    self->result = RESULT_NETWORK_ERROR;
                    goto end;
                }
            }
        }
        self->result = RESULT_OK;
    }
end:
    fn_1_1647AC(self);
}

bool fn_1_1613BC(Nwc24Manager* self) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    if (!spInstance__Q26System15SaveDataManager->sendsRecords) {
        self->networkError = NETWORK_GENERAL;
        self->nwc24Error = 0;
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    startThread(self, REQUEST_START_MESSAGES, fn_1_161494);
    return true;
}

// Creates the task that downloads the messages
void fn_1_161494(Nwc24Manager* self) {
    int error = fn_1_1648D4(self, 2);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        char url[0xEC];
        fn_1_165A94(url, 0xEB);
        DlTaskConfig config;
        config = messageTask;
        config.url = url;
        if (fn_1_16838C(&self->downloadManager, config, 3, 0, false) == DL_TASK_ERROR) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            self->result = RESULT_OK;
        }
    }
    fn_1_1647AC(self);
}

// Invites a Wii friend with a letter
bool fn_1_161798(Nwc24Manager* self, u64 wiiNumber, const wchar_t* text, LetterBuffer* buffer) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->letter.wiiNumber = wiiNumber;
    self->letter.text = text;
    self->letter.letter = 4;
    self->letter.kind = 2;
    self->letter.buffer = buffer;
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    u16 mii;
    if (RFLSearchOfficialData(&license->mii, &mii)) self->letter.mii = mii;
    else self->letter.mii = -1;
    self->letter.attachment.data = 0;
    startThread(self, REQUEST_SEND_INVITATION, ServerMgr_publishMsgBoardAsync);
    return true;
}

void ServerMgr_publishMsgBoardAsync(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        ServerMgr_initCHJObj(self, self->letter.buffer, self->letter.letter, self->letter.kind);
        const Attachment* picture = self->letter.attachment.data != 0 ? &self->letter.attachment : 0;
        error = ServerMgr_publishMsgBoard(self, self->letter.wiiNumber, self->letter.text, self->letter.buffer, self->letter.mii, picture, 0);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            if (self->letter.kind == 2) self->sentInvitations++;
            else if (self->letter.attachment.data != 0) self->sentLetters++;
            self->result = RESULT_OK;
        }
    }
    fn_1_1647AC(self);
}
}

extern "C" {
// Sends a letter to the message board of a Wii
int ServerMgr_publishMsgBoard(Nwc24Manager* self, u64 wiiNumber, const wchar_t* text, LetterBuffer* buffer, int mii, const Attachment* picture, u8 noReply) {
    int error;
    if (wiiNumber != self->wiiNumber) {
        error = fn_1_164818(self, 1);
        if (error != 0) return error;
    }
    NWC24MsgObj message;
    error = NWC24InitMsgObj(&message, NWC24_MESSAGE_BOARD);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgToId(&message, wiiNumber);
    if (error != 0) return fn_1_164CC8(error);
    if (buffer != 0) {
        error = NWC24SetMsgAttached(&message, buffer->archive, buffer->archiveSize, NWC24_ARCHIVE);
        if (error != 0) return fn_1_164CC8(error);
    }
    if (picture != 0) {
        error = NWC24SetMsgAttached(&message, picture->data, picture->size, NWC24_PICTURE);
        if (error != 0) return fn_1_164CC8(error);
    }
    int encoding = wiiNumber == self->wiiNumber ? 1 : 2;
    error = NWC24SetMsgText(&message, text, wcslen(text) * sizeof(wchar_t), NWC24_TEXT, encoding);
    if (error != 0) return fn_1_164CC8(error);
    if (wiiNumber != self->wiiNumber) {
        error = NWC24SetMsgTag(&message, fn_1_165E1C());
        if (error != 0) return fn_1_164CC8(error);
        error = NWC24SetMsgLedPatternRaw(&message, 0x2019);
        if (error != 0) return fn_1_164CC8(error);
        if (noReply) {
            error = NWC24SetMsgMBNoReply(&message, true);
            if (error != 0) return fn_1_164CC8(error);
        }
    }
    if (mii == -1) {
        error = NWC24CommitMsg(&message);
        if (error != 0) {
            self->nwc24Error = NWC24GetErrorCode();
            return fn_1_164CC8(error);
        }
    } else {
        error = RFLCommitNWC24Msg(&message, (u16)mii);
        if (error != 0) {
            if (error == 12) {
                int reason = RFLGetLastReason();
                self->nwc24Error = NWC24GetErrorCode();
                return fn_1_164CC8(reason);
            }
            return NETWORK_GENERAL;
        }
    }
    return NETWORK_OK;
}

// Packs the pictures of a letter, and the button that starts the game from it
void ServerMgr_initCHJObj(Nwc24Manager* self, LetterBuffer* buffer, int letter, int kind) {
    char __attribute__((aligned(8))) data[0x40];
    u32 length;
    NWC24InitCHJumpObj(buffer->button, sizeof(buffer->button));
    NWC24SetCHJumpTitleId(buffer->button, 0x00010004524D4341ULL); // the channel of the game
    if (kind == 2) {
        u64 friendKey = fn_1_165D1C(spInstance__Q26System15SaveDataManager->getCurrentLicense());
        length = snprintf(data, sizeof(data), "-w%llu -d%llu", self->wiiNumber, friendKey);
    } else {
        data[0] = 0;
        length = 0;
    }
    NWC24SetCHJumpBlockData(buffer->button, data, length, 0);
    int count = 3 + -(kind == 0);
    ArcEntry files[3];
    u32 offset;
    files[0].name = "letter_LZ.bin";
    if ((u32)(letter - 3) <= 1) {
        offset = letter * sizeof(ArchivePaths);
        files[0].data = getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, 2, *(const char**)((u8*)&lbl_1_data_E1C0[0].letter + offset), &files[0].size);
    } else {
        offset = letter * sizeof(ArchivePaths);
        loadToMainRAM__Q23EGG9DvdRipperFPCcPUcPQ23EGG4HeapQ33EGG9DvdRipper15EAllocDirectionUlPUlPUl(*(const char**)((u8*)&lbl_1_data_E1C0[0].letter + offset), (u8*)buffer, 0, 1, 0, 0, &files[0].size);
        files[0].data = buffer->letter;
    }
    files[1].name = "thumbnail_LZ.bin";
    if ((u32)(letter - 3) <= 1) {
        files[1].data = getFile__Q26System15ResourceManagerFlPCcPUl(spInstance__Q26System15ResourceManager, 2, *(const char**)((u8*)&lbl_1_data_E1C0[0].thumbnail + offset), &files[1].size);
    } else {
        loadToMainRAM__Q23EGG9DvdRipperFPCcPUcPQ23EGG4HeapQ33EGG9DvdRipper15EAllocDirectionUlPUlPUl(*(const char**)((u8*)&lbl_1_data_E1C0[0].thumbnail + offset), buffer->thumbnail, 0, 1, 0, 0, &files[1].size);
        files[1].data = buffer->thumbnail;
    }
    files[2].name = "chjump.bin";
    files[2].data = buffer->button;
    files[2].size = sizeof(buffer->button);
    u32 size = DARCHGetArcSize(files, count);
    buffer->archiveSize = size;
    DARCHCreate(buffer->archive, size, files, count);
}

const char* fn_1_161F70(int letter) { return lbl_1_data_E1C0[letter].letter; }

const char* fn_1_161F88(int letter) { return lbl_1_data_E1C0[letter].thumbnail; }

// Sends a letter to the player's own message board
bool ServerMgr_requestMsgBoardPublish(Nwc24Manager* self, const wchar_t* text, int letter, LetterBuffer* buffer, const Attachment* picture) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    self->letter.wiiNumber = self->wiiNumber;
    self->letter.text = text;
    self->letter.letter = letter;
    self->letter.kind = 0;
    self->letter.buffer = buffer;
    self->letter.mii = -1;
    if (letter == 4) {
        u16 mii;
        if (RFLSearchOfficialData(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->mii, &mii)) self->letter.mii = mii;
    }
    if (picture != 0) self->letter.attachment = *picture;
    else self->letter.attachment.data = 0;
    startThread(self, REQUEST_SEND_LETTER, ServerMgr_publishMsgBoardAsync);
    return true;
}

// Reads the friends that are registered on the Wii
int fn_1_1620EC(WiiFriendList* out) {
    u32 registered;
    u32 count;
    NWC24FriendInfo __attribute__((aligned(32))) info;
    u32 found = 0;
    if (out != 0) out->count = 0;
    int error = NWC24GetNumRegFriendInfos(&registered);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24GetNumFriendInfos(&count);
    if (error != 0) return fn_1_164CC8(error);
    for (u32 i = 0; i < count; i++) {
        if (found >= registered) break;
        int isThere = NWC24IsFriendInfoThere(i);
        if (isThere != 1) {
            if (isThere != 0) {
                int mapped = fn_1_164CC8(error);
                if (KeepErrorSuspendSched(mapped)) return mapped;
            }
        } else {
            found++;
            error = NWC24ReadFriendInfo(&info, i);
            if (error != 0) {
                int mapped = fn_1_164CC8(error);
                if (KeepErrorSuspendSched(mapped)) return mapped;
            } else if (info.type == 1 && info.status == 2) {
                fn_1_16226C(&out->friends[out->count], &info);
                out->count++;
            }
        }
    }
    return 0;
}

void fn_1_16226C(void* friendData, const void* friendInfo) {
    WiiFriend* out = (WiiFriend*)friendData;
    const NWC24FriendInfo* info = (const NWC24FriendInfo*)friendInfo;
    out->wiiNumber = info->wiiNumber;
    wcsncpy(out->name, info->name, 12);
    out->terminator = 0;
    out->mii = info->mii;
}

// Accepts an invitation of a Wii friend
bool fn_1_1622D8(Nwc24Manager* self, u64 wiiNumber, const MiiId* key, const wchar_t* text, LetterBuffer* buffer) {
    if (self->fileState == FILE_NONE) {
        self->result = RESULT_NOT_STARTED;
        return false;
    }
    if (KeepErrorSuspendSched(self->networkError)) {
        self->result = RESULT_NETWORK_ERROR;
        return false;
    }
    FriendKeys* keys = &self->reply.keys;
    *(u64*)&keys->sender = fn_1_165D1C(spInstance__Q26System15SaveDataManager->getCurrentLicense());
    keys->receiver = *(const u64*)key;
    {
        u64 context[0x1A];
        NETHMACInit(context, FUN_801d2724(), messageKey, sizeof(messageKey) - 1);
        NETHMACUpdate(context, keys, sizeof(FriendKeys));
        FUN_801d2d18(context, self->reply.hash);
    }
    self->reply.wiiNumber = wiiNumber;
    self->reply.text = text;
    self->reply.buffer = buffer;
    u16 mii;
    if (RFLSearchOfficialData(&spInstance__Q26System15SaveDataManager->getCurrentLicense()->mii, &mii)) self->reply.mii = mii;
    else self->reply.mii = -1;
    startThread(self, REQUEST_REPLY, fn_1_16248C);
    return true;
}

void fn_1_16248C(Nwc24Manager* self) {
    int error = fn_1_164730(self);
    if (error != 0) {
        self->networkError = error;
        self->result = RESULT_NETWORK_ERROR;
    } else {
        error = fn_1_164884(self, NWC24_BOX_SEND, wcslen(self->reply.text) * sizeof(wchar_t) + 0x24);
        if (error != 0) {
            self->networkError = error;
            self->result = RESULT_NETWORK_ERROR;
        } else {
            error = fn_1_16264C(self, self->reply.wiiNumber, self->reply.hash);
            if (error != 0) {
                self->networkError = error;
                self->result = RESULT_NETWORK_ERROR;
            } else {
                ServerMgr_initCHJObj(self, self->reply.buffer, 4, 1);
                error = ServerMgr_publishMsgBoard(self, self->reply.wiiNumber, self->reply.text, self->reply.buffer, self->reply.mii, 0, true);
                if (error != 0) {
                    self->networkError = error;
                    self->result = RESULT_NETWORK_ERROR;
                } else {
                    self->result = RESULT_OK;
                    self->sentInvitations++;
                }
            }
        }
    }
    fn_1_1647AC(self);
}

// Sends the reply to an invitation to the friend's game
int fn_1_16264C(Nwc24Manager* self, u64 wiiNumber, const void* reply) {
    const char* subject = "inv_reply";
    int error = fn_1_164818(self, 1);
    if (error != 0) return error;
    NWC24MsgObj message;
    error = NWC24InitMsgObj(&message, NWC24_MESSAGE_RKSYS);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgToId(&message, wiiNumber);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgSubject(&message, subject, strlen(subject));
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24SetMsgAttached(&message, reply, 0x24, NWC24_BINARY);
    if (error != 0) return fn_1_164CC8(error);
    error = NWC24CommitMsg(&message);
    if (error != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        return fn_1_164CC8(error);
    }
    return 0;
}

// Checks the hash of a received message
bool fn_1_162788(void* unused, const u8* hash, const void* data, u32 size) {
    u8 expected[20];
    HashContext context;
    NETHMACInit(&context, FUN_801d2724(), messageKey, sizeof(messageKey) - 1);
    NETHMACUpdate(&context, data, size);
    FUN_801d2d18(&context, expected);
    for (int i = 0; i < 20; i++) {
        if (expected[i] != hash[i]) return false;
    }
    return true;
}

// Is there space for the downloaded files?
int fn_1_162914(Nwc24Manager* self) {
    ScriptManager script[4];
    fn_1_168CB8(script);
    int error = fn_1_164730(self);
    if (error == 0) {
        if (fn_1_168AE0(&self->downloadManager, 0x16000) != 0) {
            error = fn_1_164CC8(fn_1_1682C4(&self->downloadManager));
        } else {
            switch (fn_1_168CD4(script)) {
            case 3: error = 3; break;
            case 4:
                if (fn_1_168CC4(script) == -4) error = NETWORK_DISK_FULL;
                else error = 3;
                break;
            default: error = 0; break;
            }
        }
    }
    fn_1_1647AC(self);
    return error;
}

// Sends the player's Mii, records and ghosts to the server
bool fn_1_162A60(Nwc24Manager* self, bool* wasSent) {
    FriendInfo* info = &self->playerInfo.info;
    self->playerInfo.wasSent = wasSent;
    *wasSent = false;
    self->playerInfo.sendsTimes = false;
    fn_1_162E64(self, &info->mii);
    info->wiiNumber = self->wiiNumber;
    info->gameCode = SystemManager_generateGameId(sInstance__Q26System13SystemManager, SystemManager_getRegionCode(sInstance__Q26System13SystemManager)[3]);
    info->location = fn_1_165E94();
    SaveDataManager_getLongitude(spInstance__Q26System15SaveDataManager, &info->versusRating);
    SaveDataManager_getLatitude(spInstance__Q26System15SaveDataManager, &info->battleRating);
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_162D30(self, info)) {
        self->playerInfo.step = PLAYER_INFO_SEND_MII;
        if (fn_1_1677B0(lbl_1_bss_4A60, info)) {
            startRequest(self, REQUEST_PLAYER_INFO);
            return true;
        }
        fn_1_165178(self);
        fn_1_166E68(lbl_1_bss_4A60);
        return false;
    }
    self->playerInfo.course = 0;
    self->playerInfo.step = PLAYER_INFO_FIND_GHOST;
    startRequest(self, REQUEST_PLAYER_INFO);
    return true;
}

// Has the Mii changed since it was sent?
bool fn_1_162D30(Nwc24Manager* self, const FriendInfo* info) {
    s16 license = spInstance__Q26System15SaveDataManager->currentLicense;
    int profileId = self->sentMiis[license].profileId;
    if (profileId == 0 || profileId != lbl_1_bss_4A30->profileId) return true;
    u32 differences;
    int result = fn_800CB3E0(0x79B, &differences, &info->mii, &self->sentMiis[license].mii);
    return result == 1 || result == 3;
}
}

extern "C" {
bool fn_1_162DBC(void* unused, int license, MiiData* out) {
    u16 index;
    const MiiId* id = spInstance__Q26System15SaveDataManager->licenses[license].getMii();
    if (RFLSearchOfficialData(id, &index)) {
        RFLGetStoreData(out, 0, index);
        return 1;
    }
    if (RFL_searchDefaultData(id, &index)) {
        RFLGetStoreData(out, 6, index);
        return 1;
    }
    return 0;
}

bool fn_1_162E64(void* unused, MiiData* out) {
    u16 index;
    SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
    const MiiId* id = &manager->licenses[(u8)manager->currentLicense].mii;
    if (RFLSearchOfficialData(id, &index)) {
        RFLGetStoreData(out, 0, index);
        return 1;
    }
    if (RFL_searchDefaultData(id, &index)) {
        RFLGetStoreData(out, 6, index);
        return 1;
    }
    return 0;
}

// Collects the records of a license for its friends
int fn_1_162F14(Nwc24Manager* self, FriendRecordsMessage* out, int license) {
    License* data = &spInstance__Q26System15SaveDataManager->licenses[license];
    memset(out, 0, sizeof(FriendRecordsMessage));
    int hasMii = fn_1_162DBC(self, license, &out->mii);
    if (!hasMii) return 0;
    for (int i = 0; i < COURSE_COUNT; i++) {
        const LicenseRecord* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(data, 0, i);
        if (record->time.isValid) {
            out->courses[i].time = record->time;
            out->courses[i].character = record->character;
            out->courses[i].vehicle = record->vehicle;
            out->courses[i].controller = record->controller;
        } else {
            out->courses[i].time.isValid = false;
        }
    }
    for (u32 i = 0; i < 10; i++) {
        const CompetitionBest& best = data->getCompetitionBest(i);
        if (best.time.isValid) {
            out->competitions[i].competition = best.competition;
            out->competitions[i].time = best.time;
            out->competitions[i].controller = best.controller;
        } else {
            out->competitions[i].competition = -1;
            out->competitions[i].time.isValid = false;
            out->competitions[i].controller = -1;
        }
    }
    out->friendKey = DWC_CreateFriendKey(data->profile);
    if (out->friendKey == 0) return 0;
    u32 location;
    out->location = SaveManager_getLocation(spInstance__Q26System15SaveDataManager, &location) ? location : 0;
    SaveDataManager_getLongitude(spInstance__Q26System15SaveDataManager, &out->unk424);
    SaveDataManager_getLatitude(spInstance__Q26System15SaveDataManager, &out->unk426);
    out->versusRating = data->versusRating;
    out->battleRating = data->battleRating;
    return 1;
}

static inline u16 clampRating(u16 rating) {
    u16 result = rating;
    if (result > 9999) result = 9999;
    if (result < 1) result = 1;
    return result;
}

static inline bool isFasterThan(const Time& time, const Time& other, u8 isOtherValid) {
    if (!time.isValid) return false;
    if (!isOtherValid) return true;
    if (time.minutes < other.minutes) return true;
    if (time.minutes == other.minutes) {
        if (time.seconds < other.seconds) return true;
        if (time.seconds == other.seconds && time.milliseconds < other.milliseconds) return true;
    }
    return false;
}

// Puts the records that a friend has sent into the save data
void fn_1_1631B4(Nwc24Manager* self, FriendRecordsMessage* records) {
    FriendRecord record;
    LicenseRecord sent;
    License* data;
    FriendRecords* friendRecords;
    FriendRecordsMessage::CourseRecord* result;
    u32 offset;
    u32 license;
    int i;
    memcpy(&sent.mii, &records->mii, sizeof(MiiData));
    for (license = 0; license < LICENSE_COUNT; license++) {
        SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
        if (manager->rawLicenses[(u8)license].magic == LICENSE_MAGIC) {
            data = &manager->licenses[(u8)license];
            friendRecords = &data->friendRecords;
            for (i = 0; i < FRIEND_COUNT; i++) {
                u16 slot = i; offset = slot * 0x1C0;
                if (record.load(data->friendRecords.friends[slot])) {
                    if (isFriendConfirmed(*friendRecords, record) && hasFriendCode__Q26System6FriendCFPCUx(&record, &records->friendKey)) {
                        result = records->courses;
                        for (int course = 0; course < COURSE_COUNT; course++, result++) {
                            if (result->time.isValid) {
                                LicenseRecord current;
                                getCourseTime__Q26System6FriendCFPQ36System7License16LeaderboardEntryQ26System8CourseId(&record, &current, course);
                                u8 isValid = current.time.isValid;
                                if (!isValid || isFasterThan(result->time, current.time, isValid)) {
                                    self->newRecords[license] |= 1u << course;
                                }
                                sent.time = result->time;
                                sent.character = result->character;
                                sent.vehicle = result->vehicle;
                                sent.controller = result->controller;
                                setCourseTime__Q26System6FriendFRCQ36System7License16LeaderboardEntryQ26System8CourseId(&record, &sent, course);
                            }
                        }
                        for (int j = 0; j < 10; j++) {
                            if (records->competitions[j].competition != -1) {
                                setCompetitionTime__Q26System6FriendFUlRCQ26System4TimeUl(&record, records->competitions[j].competition, records->competitions[j].time, records->competitions[j].controller);
                            }
                        }
                        record.mii = records->mii;
                        record.versusRating = clampRating(records->versusRating);
                        record.battleRating = clampRating(records->battleRating);
                        record.location = records->location;
                        record.unk74 = records->unk424;
                        record.unk76 = records->unk426;
                        store__Q26System6FriendCFPQ26System9RawFriend(&record, (u8*)data + offset + 0x59D0);
                    }
                }
            }
        }
    }
}

int fn_1_16351C(Nwc24Manager* self, int course, const Time* time, void* out) {
    self->ghostData.out = out;
    memset(self->ghostData.data, 0, sizeof(self->ghostData.data));
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1676D8(lbl_1_bss_4A60, (u8)course, time->toMilliseconds(), self->ghostData.data, &self->ghostData.size)) {
        startRequest(self, REQUEST_GHOST_DATA);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

void fn_1_16368C(Nwc24Manager* self) {
    if (self->state == STATE_RUNNING) {
        self->result = RESULT_NONE;
        stopStorage(self);
    }
}

int fn_1_1636E8(Nwc24Manager* self, int course, int mode, Ranking* out) {
    self->ranking.out = out;
    self->ranking.mode = mode;
    self->ranking.course = course;
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1672FC(lbl_1_bss_4A60, course, 0, mode, &self->ranking.raw)) {
        startRequest(self, REQUEST_RANKING);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

int fn_1_163838(Nwc24Manager* self, int competition, int mode, Ranking* out) {
    int course = competition + 0x3F;
    self->ranking.out = out;
    self->ranking.mode = mode;
    self->ranking.course = course;
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1672FC(lbl_1_bss_4A60, course, 0, mode, &self->ranking.raw)) {
        startRequest(self, REQUEST_RANKING);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

int fn_1_163988(Nwc24Manager* self, int course, int mode, Ranking* out) {
    self->ranking.out = out;
    self->ranking.mode = mode;
    self->ranking.course = course;
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1672FC(lbl_1_bss_4A60, course, 0, mode, &self->ranking.raw)) {
        startRequest(self, REQUEST_RANKING);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

int fn_1_163AD8(Nwc24Manager* self, int course, int mode, void* out) {
    self->ghost.ghost = out;
    int type = 2;
    if (!mode) type = 3;
    self->ghost.type = type;
    self->ghost.id = 0;
    memset(self->ghost.data, 0, sizeof(self->ghost.data));
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1673A4(lbl_1_bss_4A60, (u8)course, mode, self->ghost.data, &self->ghost.size)) {
        startRequest(self, REQUEST_GHOST);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

int fn_1_163C4C(Nwc24Manager* self, int index, void* out) {
    self->ghost.ghost = out;
    self->ghost.type = 5;
    self->ghost.id = self->specialGhosts.ghosts[index].id;
    memset(self->ghost.data, 0, sizeof(self->ghost.data));
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1674CC(lbl_1_bss_4A60, self->ghost.id, self->ghost.data, &self->ghost.size)) {
        startRequest(self, REQUEST_SPECIAL_GHOST);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}

int fn_1_163DA0(Nwc24Manager* self, int course, const Time* time, void* out) {
    self->ghost.ghost = out;
    self->ghost.type = 4;
    self->ghost.id = 0;
    memset(self->ghost.data, 0, sizeof(self->ghost.data));
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1675DC(lbl_1_bss_4A60, (u8)course, time->toMilliseconds(), self->ghost.data, &self->ghost.size)) {
        startRequest(self, REQUEST_RIVAL_GHOST);
        return 1;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return 0;
}
}

extern "C" {
// Asks for the Mii and the ratings of a friend
bool fn_1_163F20(Nwc24Manager* self, const MiiId* key, PlayerData* out, u8 addsFriend) {
    u32 profileId = DWC_getGsProfileId(lbl_1_bss_4A30->login, fn_1_164478(self, key));
    FriendInfoRequest* request = &self->friendInfo;
    self->friendInfo.out = out;
    self->friendInfo.addsFriend = addsFriend;
    self->friendInfo.profileId = profileId;
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_167840(lbl_1_bss_4A60, profileId, request)) {
        startRequest(self, REQUEST_FRIEND_INFO);
        return true;
    }
    fn_1_165178(self);
    fn_1_166E68(lbl_1_bss_4A60);
    return false;
}

// Asks for the rankings of the competitions that are still missing
bool fn_1_164164(Nwc24Manager* self, bool* isDone) {
    *isDone = false;
    if (!fn_1_15BDD4(self, &self->competitionRanking.competition, 1)) {
        self->result = RESULT_OK;
        return true;
    }
    self->competitionRanking.step = 0;
    self->competitionRanking.isDone = isDone;
    fn_1_167014(lbl_1_bss_4A60, lbl_1_bss_4A30->login, fn_1_164F50(), 1);
    if (fn_1_1642A4(self, self->competitionRanking.competition, 0, &self->competitionRanking.pair.regional)) return true;
    fn_1_166E68(lbl_1_bss_4A60);
    return false;
}

bool fn_1_1642A4(Nwc24Manager* self, int competition, int isWorldwide, RankingEntry* out) {
    int index = self->distributedFile.competition - competition;
    if (fn_1_15C650(self) != COMPETITION_NONE) index--;
    if (index < 0 || (index >= 10 ? 1 : 0)) {
        self->requestError = -10325;
        self->result = RESULT_DATA_ERROR;
        return false;
    }
    const char* url;
    if (isWorldwide == 0) url = self->distributedFile.worldwideUrls[index];
    else url = self->distributedFile.regionalUrls[index];
    if (!url) {
        self->requestError = -10323;
        self->result = RESULT_DATA_ERROR;
        return false;
    }
    if (fn_1_167558(lbl_1_bss_4A60, url, out)) {
        startRequest(self, REQUEST_COMPETITION_RANKING);
        return true;
    }
    fn_1_165178(self);
    return false;
}

// Finds an empty slot for a friend
bool fn_1_1643E0(License* license, u16* slot) {
    FriendRecord record;
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (!record.load(license->friendRecords.friends[(u16)i])) {
            *slot = (u16)i;
            return true;
        }
    }
    return false;
}

const FriendProfile* fn_1_164478(void* unused, const MiiId* key) {
    FriendRecord record;
    if (findFriend(unused, key, &record)) {
        if (FriendMgr_isBuddyFriend(lbl_1_bss_4A30, record.profileIndex)) return &lbl_1_bss_4A30->profiles[record.profileIndex];
        return 0;
    }
    return 0;
}

// Finds a friend of the current license
bool fn_1_1645A8(void* unused, const MiiId* key, FriendRecord* record) {
    License* license = spInstance__Q26System15SaveDataManager->getActiveLicense();
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (record->load(license->friendRecords.friends[(u16)i])) {
            MiiId other;
            memcpy(&other, &record->key, sizeof(other));
            if (memcmp(key, &other, sizeof(other)) == 0) return true;
        }
    }
    return false;
}

bool fn_1_164684(void* unused, License* license, const MiiId* key, FriendRecord* record) {
    for (int i = 0; i < FRIEND_COUNT; i++) {
        if (record->load(license->friendRecords.friends[(u16)i])) {
            u64 other;
            memcpy(&other, &record->key, sizeof(other));
            if (memcmp(key, &other, sizeof(other)) == 0) return true;
        }
    }
    return false;
}

int fn_1_164730(Nwc24Manager* self) {
    if (!self->isOpen) {
        self->nwc24Error = 0;
        if (self->handler->open() == 0) {
            self->isOpen = true;
        } else {
            self->nwc24Error = self->handler->error;
            return fn_80233184(self->handler);
        }
    }
    return 0;
}

int fn_1_1647AC(Nwc24Manager* self) {
    if (self->isOpen) {
        if (self->handler->close() == 0) self->isOpen = false;
        else return fn_80233184(self->handler);
    }
    return 0;
}

int fn_1_164818(Nwc24Manager* self, int mode) {
    int error = FUN_801dd044(mode);
    if (error != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        if (error == NWC24_BUSY) return NETWORK_BUSY;
        return fn_1_164CC8(error);
    }
    return 0;
}

int fn_1_164884(void* unused, int box, u32 size) {
    int error = NWC24CheckMsgBoxSpace(0, box, size);
    if (error != 0) {
        ((Nwc24Manager*)unused)->nwc24Error = -109106;
        return fn_1_164CC8(error);
    }
    return 0;
}

int fn_1_1648D4(Nwc24Manager* self, int mode) {
    int error = fn_1_164730(self);
    if (error == 0) {
        error = fn_1_164818(self, mode);
        if (error != 0) {
            int closeError = fn_1_1647AC(self);
            if (KeepErrorSuspendSched(closeError)) return closeError;
        }
    }
    return error;
}

// Runs a download task now. The library must be closed for that.
int fn_1_164A1C(Nwc24Manager* self, u16 id) {
    bool wasOpen = self->isOpen;
    if (wasOpen) {
        int error = fn_1_1647AC(self);
        if (error != 0) return error;
    }
    int result = NWC24ExecDownloadTask(2, id, 0);
    if (result != 0) {
        self->nwc24Error = NWC24GetErrorCode();
        return fn_1_164CC8(result);
    }
    if (wasOpen) {
        int openError = fn_1_164730(self);
        if (KeepErrorSuspendSched(openError)) return openError;
    }
    return 0;
}

int fn_1_164B54(Nwc24Manager* self, int task) {
    u16 id;
    DlTask data;
    if (fn_1_168C18(&self->downloadManager, &data, task) == DL_OK) {
        int error = NWC24SetDlId(&data, &id);
        if (error != 0) return fn_1_164CC8(error);
        return fn_1_164A1C(self, id);
    }
    return NETWORK_GENERAL;
}

int fn_1_164CC8(int nwc24Result) { return fn_8023318C(nwc24Result); }

int fn_1_164CCC(int networkError) { return KeepErrorSuspendSched(networkError); }

// Unpacks the friend's ghost for a profile from the downloaded file
int fn_1_164CD0(void* out, const GhostFileHeader* file, int size, int profileId) {
    for (int i = 0; i < 4; i++) {
        if (profileId == file->profileIds[i]) return fn_1_164D3C(out, file, size, i);
    }
    return 0;
}

int fn_1_164D3C(void* out, const GhostFileHeader* file, int size, int index) {
    int offset = file->ghosts[index].offset;
    if (offset == 0) return 0;
    if (offset >= size) return 0;
    return ServerMgr_createRKGFromRKG(out, (const u8*)file + offset, 6);
}

#pragma auto_inline off
int ServerMgr_createRKGFromRKG(void* out, const void* in, int type) {
    const System::RawGhostFile* source = (const System::RawGhostFile*)in;
    System::RawGhostFile* destination = (System::RawGhostFile*)out;
    if (source->isValid()) {
        if (System::RawGhostFile::decompress(*source, *destination)) {
            System::GhostFile ghost(*(const System::RawGhostFile*)out);
            if (ServerMgr_checkGhostDataValidity(&ghost)) {
                ghost.setType(type);
                ghost.writeHeaderUncompressed(*(System::RawGhostFile*)out);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

#pragma auto_inline reset
#pragma dont_inline on
bool ServerMgr_checkGhostDataValidity(const System::GhostFile* ghost) {
    if (!ghost->time.isValid) return 0;
    if (ghost->lapCount != 3) return 0;
    for (u8 i = 0; i < 3; i++) {
        if (!ghost->lapTimes[i].isValid) return 0;
    }
    if (!(0 <= ghost->course && ghost->course < COURSE_COUNT)) return 0;
    return RFL_checkValidRaw(&ghost->mii) != 0;
}
#pragma dont_inline reset

// The server's number for the region of the game
int fn_1_164F50() {
    switch (sInstance__Q26System13SystemManager->region) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    default: return 1;
    }
}

const char* fn_1_164FD8() {
    switch (sInstance__Q26System13SystemManager->region) {
    case 0: return "jp";
    case 1: return "us";
    case 2: return "eu";
    case 3: return "au";
    case 4: return "tw";
    case 5: return "kr";
    case 6: return "ch";
    default: return "jp";
    }
}

#pragma dont_inline on
const char* fn_1_1650A0() {
    switch (SCGetLanguage()) {
    case 0: return "ja";
    case 1: return "en";
    case 2: return "ge";
    case 3: return "fr";
    case 4: return "sp";
    case 5: return "it";
    case 6: return "du";
    default: return "ja";
    }
}
#pragma dont_inline reset

// Turns the error of the server request into a result, and ends the connection where it is lost
void fn_1_165178(Nwc24Manager* self) {
    switch (fn_1_166E7C(lbl_1_bss_4A60)) {
    case STORAGE_ERROR:
    case STORAGE_SERVICE_ERROR:
        self->requestError = fn_1_166E84(lbl_1_bss_4A60);
        self->result = RESULT_DATA_ERROR;
        break;
    case STORAGE_LOGIN_ERROR: {
        int error = fn_1_166E84(lbl_1_bss_4A60);
        self->requestError = error;
        self->result = RESULT_LOGIN_ERROR;
        setDisconnectInfo__Q23Net10NetManagerFQ23Net14DisconnectTypel(spInstance__Q23Net10NetManager, 5, error);
        if (isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(spInstance__Q23Net10NetManager)) {
            scheduleShutdown__Q23Net10NetManagerFv(spInstance__Q23Net10NetManager);
        }
        break;
    }
    case STORAGE_CONNECTION_ERROR: {
        int error = fn_1_166E84(lbl_1_bss_4A60);
        self->requestError = error;
        self->result = RESULT_CONNECTION_ERROR;
        setDisconnectInfo__Q23Net10NetManagerFQ23Net14DisconnectTypel(spInstance__Q23Net10NetManager, 1, error);
        if (isConnectionStateIdleOrInMM__Q23Net10NetManagerCFv(spInstance__Q23Net10NetManager)) {
            scheduleShutdown__Q23Net10NetManagerFv(spInstance__Q23Net10NetManager);
        }
        break;
    }
    }
}

// Is the version of a downloaded file recent enough?
bool fn_1_165270(const u8* version, int type) {
    if (version[2] == type) return fn_1_1652D8(version) >= fn_1_1652F0(type);
    return false;
}

u16 fn_1_1652D8(const u8* version) { return (u16)((version[0] << 8) + version[1]); }

u16 fn_1_1652F0(int type) {
    switch (type) {
    case 1: return 0;
    case 2: return 0;
    default: return 0;
    }
}

int fn_1_16531C(void* unused, const NWC24MsgObj* message, int box) {
    u32 id;
    NWC24GetMsgId(message, &id);
    int error = NWC24DeleteMsg(box, id);
    if (error != 0) {
        error = fn_1_164CC8(error);
        return error;
    }
    return 0;
}

void fn_1_165370(char* out, u32 size) {
    const char* region = fn_1_164FD8();
    const char* language = fn_1_1650A0();
    snprintf(out, size, lbl_1_data_E188, region, language);
}

// Asks for a ghost on a random course for each license
bool fn_1_165494(char* out, int size) {
    Util::Random random;
    int position = snprintf(out, size, lbl_1_data_E18C);
    if (position < 0 || position >= size) return false;
    int count = 0;
    for (int i = 0; i < LICENSE_COUNT; i++) {
        SaveDataManager* manager = spInstance__Q26System15SaveDataManager;
        if (manager->rawLicenses[(u8)i].magic == LICENSE_MAGIC) {
            License* license = &manager->licenses[(u8)i];
            if (DWC_CheckHasProfile(license->profile)) {
                int courses[COURSE_COUNT];
                u32 times[COURSE_COUNT];
                int courseCount = 0;
                for (int course = 0; course < COURSE_COUNT; course++) {
                    if (fn_1_1657CC(license, course)) {
                        const LicenseRecord* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 0, course);
                        courses[courseCount] = course;
                        if (record->time.isValid) {
                            s64 milliseconds = record->time.toMilliseconds();
                            times[courseCount] = (int)(1.04f * (float)(u64)milliseconds);
                        } else {
                            times[courseCount] = (int)(1.1f * (float)defaultTimes[course]);
                        }
                        courseCount++;
                    }
                }
                if (courseCount > 0) {
                    u32 index = random.nextU32(courseCount);
                    position += snprintf(out + position, size - position, lbl_1_data_E190, i, license->profileId, i, courses[index], i, times[index]);
                    if (position < 0 || position >= size) return false;
                    count++;
                }
            }
        }
    }
    return count > 0;
}

extern const int unusedNumbers[2] = {3, 10};

bool fn_1_165720(int course) {
    int cup = getCupForCourseId(course);
    return IsCupUnlocked(cup, 0, 0, 0) != 0 || IsCupUnlocked(cup, 1, 0, 0) != 0 || IsCupUnlocked(cup, 2, 0, 0) != 0 || IsCupUnlocked(cup, 2, 1, 0) != 0;
}
}

extern "C" {
static inline bool isAnyUnlocked(const u8* flags, int first, int second, int third, int fourth) {
    bool a, b, c;
    a = b = c = true;
    if (!get__Q26System11UnlockFlagsCFi(flags, first) && !get__Q26System11UnlockFlagsCFi(flags, second)) a = false;
    if (!a && !get__Q26System11UnlockFlagsCFi(flags, third)) b = false;
    if (!b && !get__Q26System11UnlockFlagsCFi(flags, fourth)) c = false;
    return c;
}

// Has the license unlocked the cup of a course?
#pragma auto_inline off
bool fn_1_1657CC(License* license, int course) {
    switch (getCupForCourseId(course)) {
    case 0:
    case 1:
    case 4:
    case 5: return 1;
    case 2: return isAnyUnlocked(license->unlockFlags, 0x0E, 0x0F, 0x10, 0x11);
    case 3: return isAnyUnlocked(license->unlockFlags, 0x12, 0x13, 0x14, 0x15);
    case 6: return isAnyUnlocked(license->unlockFlags, 0x16, 0x17, 0x18, 0x19);
    case 7: return isAnyUnlocked(license->unlockFlags, 0x1A, 0x1B, 0x1C, 0x1D);
    default: return 0;
    }
}

#pragma auto_inline reset

void fn_1_165A94(char* out, u32 size) {
    const char* region = fn_1_164FD8();
    const char* language = fn_1_1650A0();
    snprintf(out, size, lbl_1_data_E194, region, language);
}

struct RawSpecialGhost {
    int time;
    MiiData mii;
    u8 controller;
    u8 character;
    u8 vehicle;
    u8 country;
    u8 location;
    u8 pad55[0x2B];
};

// Reads the list of the special ghosts from the downloaded file
void fn_1_165BB8(SpecialGhosts* out, const u8* file) {
    int offset = *(const int*)(file + 0x7F0);
    if (offset == 0 || *(const int*)(file + 0x7F4) == 0 || (u32)(offset + *(const int*)(file + 0x7F4)) >= 0xBC00) {
        out->count = 0;
        return;
    }
    int count = *(const int*)(file + offset);
    int position = offset + 4;
    const int* ids = (const int*)(file + position);
    const RawSpecialGhost* ghosts = (const RawSpecialGhost*)(file + (position + count * 4));
    out->count = count;
    for (int i = 0; i < out->count; i++) {
        out->ghosts[i].country = ghosts[i].country;
        out->ghosts[i].id = ids[i];
        memcpy(&out->ghosts[i].mii, &ghosts[i].mii, sizeof(MiiData));
        int time = ghosts[i].time;
        out->ghosts[i].controller = ghosts[i].controller;
        out->ghosts[i].character = ghosts[i].character;
        out->ghosts[i].vehicle = ghosts[i].vehicle;
        out->ghosts[i].location = ghosts[i].location;
        fn_1_15C444(&out->ghosts[i].time, time);
    }
}

u64 fn_1_165D1C(const License* license) { return DWC_CreateFriendKey(license->profile); }

void fn_1_165D28(Nwc24Manager* self) {
    int result = NWC24SuspendScheduler();
    if (result < 0) {
        int error = fn_1_164CC8(result);
        if (KeepErrorSuspendSched(error)) self->networkError = error;
    }
}

void fn_1_165D7C(Nwc24Manager* self) {
    int result = NWC24ResumeScheduler();
    if (result < 0) {
        int error = fn_1_164CC8(result);
        if (KeepErrorSuspendSched(error)) self->networkError = error;
    }
}

// The tag for a message with the records of a license
u32 fn_1_165DD0(void* unused, int license) {
    switch (license) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    default: return 1;
    }
}

// The tag for a letter of the current license
u32 fn_1_165E1C() {
    switch (spInstance__Q26System15SaveDataManager->currentLicense) {
    case 0: return 5;
    case 1: return 6;
    case 2: return 7;
    case 3: return 8;
    default: return 5;
    }
}

bool fn_1_165E74(void* unused, u32 tag) { return (u32)(tag - 1) <= 3; }

u32 fn_1_165E94() {
    u32 location;
    if (SaveManager_getLocation(spInstance__Q26System15SaveDataManager, &location) != 0) return location;
    return 0;
}

// Checks the stack of the current thread
int fn_1_165ED4() {
    void* thread = OSGetCurrentThread();
    RKSystem* system = getStaticInstance__Q26System8RKSystemFv();
    if (thread != system->mainThread->thread) fn_8020FCC4(thread);
    return 1;
}

bool fn_1_165F20(void* unused, const RankingPair* pair, int competition, u8 flags) {
    RankingPair checked = *pair;
    SaveFile*& file = spInstance__Q26System15SaveDataManager->file;
    if (fn_1_166030(checked.regional) && fn_1_166030(checked.worldwide)) {
        checked.regional.flags = flags;
        checked.worldwide.flags = flags;
        return setCompetitionData__Q26System13RawGlobalSaveFPCvlUl(&file->rankings, &checked, competition, 0);
    }
    return 0;
}

bool fn_1_166030(const RankingEntry& entry) {
    return entry.time != 0 && entry.bestTime != 0 && RFL_checkValidRaw(&entry.mii) != 0;
}

// Ends the text of the current competition at its first empty line
void fn_1_166088(Nwc24Manager* self) {
    if (self->fileState != FILE_READY) return;
    for (int i = 0; i < 0x27C; i++) {
        if (self->distributedFile.text[i] == L'\r' && self->distributedFile.text[i + 1] == L'\n') {
            self->distributedFile.text[i] = 0;
            self->distributedFile.text[i + 1] = 0;
            if (self->distributedFile.text[i + 2] == L'\r' && self->distributedFile.text[i + 3] == L'\n') return;
        }
    }
}

// The place that a time gets in the license's records of the current competition, -1: none
int fn_1_166194(Nwc24Manager* self, const CompetitionRecord* record) {
    if (fn_1_15C650(self) != COMPETITION_NONE) {
        License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
        CompetitionRecord* records = license->competitionRecords;
        for (int i = 0; i < 5; i++) {
            if (!isCurrentCompetition(self, &records[i])) return i;
            if (isSlowerThan(records[i].time, record->time)) return i;
        }
    }
    return -1;
}

void fn_1_166300(Nwc24Manager* self, int index, LicenseRecord* out) {
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    if (fn_1_15C650(self) != COMPETITION_NONE) {
        CompetitionRecord* record = license->competitionRecords + index;
        if (isCurrentCompetition(self, record)) {
            out->time = record->time;
            out->character = record->character;
            out->vehicle = record->vehicle;
            out->controller = record->controller;
            fn_1_162E64(self, &out->mii);
        } else {
            out->time.isValid = false;
        }
    } else {
        out->time.isValid = false;
    }
}

int fn_1_1664AC(const Nwc24Manager* self) { return self->sentGhosts; }

// Copies the settings for the ratings, if the server has sent valid ones
bool fn_1_1664B8(Nwc24Manager* self, RatingTable* out) {
    if (self->fileState == FILE_READY) {
        RatingTable* tables = self->distributedFile.ratings;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 5; j++) {
                if (1 <= tables[i].pairs[j].second && tables[i].pairs[j].second <= 9999 && 1 <= tables[i].pairs[j].first && tables[i].pairs[j].first <= 9999) {
                    out[i].pairs[j] = tables[i].pairs[j];
                } else {
                    return false;
                }
            }
        }
        return true;
    }
    return false;
}

static inline void setDate(int year, int month, int day, SavedDate* date) {
    date->year = year;
    date->month = month;
    date->day = day;
}

void fn_1_166550() {
    SaveFile*& file = spInstance__Q26System15SaveDataManager->file;
    CalendarTime now;
    OSTicksToCalendarTime(OSGetTime(), &now);
    setDate(now.year - 2000, now.month + 1, now.day, &file->date);
}

int fn_1_1665BC(const Nwc24Manager* self) { return self->firstCompetition; }

u32 fn_1_1665C8(u32 course) { return defaultTimes[course]; }
}
