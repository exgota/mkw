// One request to the online storage and ranking servers: times, ghosts and the player's own friend data.
// Requests run in the background. update() is called every frame until the state is no longer BUSY.
#include <rk_types.h>

extern "C" {
enum { GAME_ID = 0x697, FILE_SIZE_LIMIT = 0x2800, GHOST_FILE_SIZE_LIMIT = 0x2A00, TIMEOUT_SECONDS = 30 };
enum RequestState { STATE_NONE, STATE_READY, STATE_BUSY };
enum RequestResult { RESULT_NONE, RESULT_DONE, RESULT_FAILED, RESULT_TIMEOUT, RESULT_FATAL };
enum RequestType {
    REQUEST_UPLOAD_GHOST = 0,
    REQUEST_TOP_TEN = 1,
    REQUEST_FILE_E0 = 2,
    REQUEST_STORED_GHOST = 3,
    REQUEST_FILE = 4,
    REQUEST_FASTER_GHOST = 5,
    REQUEST_GHOST = 6,
    REQUEST_SUBMIT_TIMES = 7,
    REQUEST_OWN_FRIEND_INFO = 8,
    REQUEST_FRIEND_INFO = 9
};
enum RequestError { ERROR_NONE = 0, ERROR_NOT_FOUND = 1, ERROR_HTTP = 2, ERROR_TIMEOUT = 7, ERROR_SIZE = 8, ERROR_NETWORK_LIBRARY = 10 };
enum { FIELD_BINARY = 8 };

// A field of a database record
struct DatabaseField {
    const char* name;
    int type;
    union {
        int number;
        struct { void* data; int size; } binary;
    } value;
};
struct SearchCondition {
    const char* filter;
    const char* order;
    int offset;
    int limit;
    int unk10, unk14, unk18, unk1C, unk20;
};
struct FriendInfo {
    u8 mii[0x4C];
    u8 unk4C[8];
    u32 unk54, unk58;
    u16 unk5C, unk5E;
};
struct LoginData {
    u8 pad00[0x1C];
    u32 profileId;
    u8 pad20[0x1C];
};
struct RankingEntry { int time; u8 playerInfo[0x50]; };
struct RankingList { int count; RankingEntry entries[10]; };
struct Times { int count; int courseIds[32]; int times[32]; u8 playerInfos[32][0x50]; };

struct UploadRequest { void* post; int id; };
struct FileRequest { void* out; int* outSize; char filter[0x40]; SearchCondition condition; };
struct DownloadRequest { int id; void* out; int* outSize; };
struct FriendRequest { FriendInfo* info; char filter[0x40]; SearchCondition condition; };
struct OwnFriendRequest { FriendInfo* info; int unk1C; DatabaseField field; int recordId; };

struct Request {
    int state;
    int result;
    u32 error;
    bool region;
    int type;
    u32 unk14;
    union {
        UploadRequest upload;
        RankingList* rankings;
        void* playerInfos[32];
        FileRequest file;
        DownloadRequest download;
        FriendRequest friendInfo;
        OwnFriendRequest own;
    };
    u32 profileId;
    u64 startTime;
    bool secure;
};

void* memset(void* block, int value, u32 size);
void* memcpy(void* to, const void* from, u32 size);
int memcmp(const void* a, const void* b, u32 size);
int snprintf(char* out, u32 size, const char* format, ...);
void B64Encode(const void* data, char* out, u32 size, u32 mode);

void DWC_GHTTPNewPost(void** post);
int ghttpPostAddFileFromMemoryA(void* post, const char* name, const void* data, u32 size, const char* fileName, const char* type);
int DWC_PostGHTTPData(const char* url, void** post, void (*done)(void*, int, int, Request*), Request* request);
int DWC_GetGHTTPDataEx(const char* url, u32 size, int clear, void* progress, void (*done)(const void*, int, int, Request*), Request* request);
void* ghttpGetHeaders(int id);
int sakeGetFileResultFromHeaders(void* headers, int* result);
void DWC_ProcessGHTTP();
void DWC_ShutdownGHTTP();
void DWC_InitGHTTP(int mode);
int DWC_GetLastError(int* code);
void DWC_GetLastErrorEx(u32* code, int* type);
void DWC_ClearError();
u64 DWCi_Np_GetTimeInSeconds(); // time in seconds
void gsCoreThink(int unk);

void DWC_GdbInitialize(u32 gameId, const LoginData* login, bool secure);
void DWC_GdbShutdown(); // closes the database
void DWC_GdbProcess(); // processes database requests
int DWC_GdbGetState();  // state of the database: 1 idle, 3 error
typedef void (*RecordsCallback)(int count, DatabaseField** records, void* userData);
int DWC_GdbCreateRecordAsync(const char* table, DatabaseField* fields, int count, int* recordId);                  // creates a record
int DWC_GdbUpdateRecordAsync(const char* table, int recordId, DatabaseField* fields, int count);                   // updates a record
int DWC_GdbDownloadFileAsync(int fileId, u32 size, int unk, void (*done)(const void*, int, Request*), Request* request); // downloads a file
int DWC_GdbGetMyRecordsAsync(const char* table, const char** fields, int count, RecordsCallback done, Request* request); // finds the player's own records
int DWC_GdbSearchRecordsAsync(const char* table, const char** fields, int count, SearchCondition* condition, RecordsCallback done, Request* request);
int fn_800CB3E0(int unk, int* out, const FriendInfo* a, const FriendInfo* b);

struct RaceRankings {
    struct Entry { int ownerId, rank, time, unk0C, size; u8 playerInfo[0x50]; };
    int result;
    int responseCode;
    int count;
    Entry* entries;
};
char* fn_1_168FCC(const char* url);
int fn_1_169B40(int gameId, int region, int course, int unk, void (*done)(int, RaceRankings*, void*), void* request);
int fn_1_16A508(int gameId, int region, u32 profileId, void** playerInfos, int* courseIds, int* times, int count, int scoreMode, void (*done)(int, int*, Request*), Request* request);

void fn_1_167934(void*, int, int failed, Request* self);
void fn_1_1679CC(const void* data, int size, int failed, Request* self);
void fn_1_167AB0(int soapResult, RaceRankings* rankings, void* userData);
void fn_1_167BB0(int soapResult, int* result, Request* self);
void fn_1_167BFC(int count, DatabaseField** records, void* userData);
void fn_1_167CA8(int count, DatabaseField** records, void* userData);
void fn_1_167EE4(int count, DatabaseField** records, void* userData);
void fn_1_167F64(const void* data, int size, Request* self);
void fn_1_167FD0(const void* data, int size, Request* self);
int fn_1_167E28(const FriendInfo* a, const FriendInfo* b);
void fn_1_168034(Request* self, int type, int soapResult);
void fn_1_168048(Request* self, int type, int serviceResult);
void fn_1_1680F0(Request* self, int type, int error);
void fn_1_1681D8(Request* self) __attribute__((never_inline));
void fn_1_16828C(SearchCondition* self, const char* filter, const char* order, int offset, int limit);

#define TEXT static const char __attribute__((aligned(4)))
TEXT fileIdName[] = "fileid";
const char* lbl_1_data_E288[2] = {fileIdName};
TEXT profileName[] = "profile";
TEXT ghostFileIdName[] = "fileid";
const char* lbl_1_data_E290[] = {profileName, ghostFileIdName};
TEXT infoName[] = "info";
TEXT recordIdName[] = "recordid";
const char* lbl_1_data_E298[] = {infoName, recordIdName};
TEXT ghostDataTable[] = "GhostData";
const char* lbl_1_data_E2A0 = ghostDataTable;
TEXT friendInfoTable[0x10] = "FriendInfo";
const char* lbl_1_data_E2A4 = friendInfoTable;
TEXT storedGhostDataTable[] = "StoredGhostData";
const char* lbl_1_data_E2A8 = storedGhostDataTable;

// Constructor
Request* fn_1_166E44(Request* self) {
    self->state = STATE_NONE;
    self->result = RESULT_NONE;
    self->error = 0;
    self->type = -1;
    self->startTime = 0;
    return self;
}

void fn_1_166E68(Request* self) {
    self->state = STATE_NONE;
    DWC_GdbShutdown();
}

int fn_1_166E74(const Request* self) { return self->state; }
int fn_1_166E7C(const Request* self) { return self->result; }
u32 fn_1_166E84(const Request* self) { return self->error; }

// Runs every frame. A request that takes too long is stopped and the database is opened again.
void fn_1_166E8C(Request* self) {
    if (self->state != STATE_BUSY) return;
    if ((s64)(DWCi_Np_GetTimeInSeconds() - self->startTime) > TIMEOUT_SECONDS) {
        self->state = STATE_READY;
        DWC_GdbShutdown();
        LoginData login;
        login.profileId = self->profileId;
        DWC_GdbInitialize(GAME_ID, &login, self->secure);
        fn_1_1680F0(self, self->type, ERROR_TIMEOUT);
        self->result = RESULT_TIMEOUT;
        return;
    }
    switch (self->type) {
    case REQUEST_FILE_E0:
    case REQUEST_STORED_GHOST:
    case REQUEST_FILE:
    case REQUEST_FASTER_GHOST:
    case REQUEST_OWN_FRIEND_INFO:
    case REQUEST_FRIEND_INFO:
        DWC_GdbProcess();
        if (DWC_GdbGetState() == 3) {
            fn_1_1681D8(self);
            self->state = STATE_READY;
        } else if (self->result != RESULT_NONE) {
            self->state = STATE_READY;
        } else if (DWC_GdbGetState() == 1) {
            self->result = RESULT_DONE;
            self->state = STATE_READY;
        }
        break;
    default:
        gsCoreThink(0);
        DWC_ProcessGHTTP();
        if (self->result != RESULT_NONE) self->state = STATE_READY;
        break;
    }
}

// Starts the clock of a request
void fn_1_166FCC(Request* self, int type) {
    self->type = type;
    self->state = STATE_BUSY;
    self->result = RESULT_NONE;
    self->startTime = DWCi_Np_GetTimeInSeconds();
}

void fn_1_167014(Request* self, const LoginData* login, bool region, bool secure) {
    self->region = region;
    self->error = 0;
    self->profileId = login->profileId;
    self->state = STATE_READY;
    self->secure = secure;
    DWC_GdbInitialize(GAME_ID, login, secure);
    if (secure) fn_1_168FCC("https://mariokartwii.race.gs.nintendowifi.net/RaceService/NintendoRacingService.asmx");
    else fn_1_168FCC("http://mariokartwii.race.gs.nintendowifi.net/RaceService/NintendoRacingService.asmx");
}

bool fn_1_167090(Request* self, int courseId, int score, const void* ghost, u32 size, const void* playerInfo, int isContest) {
    UploadRequest* upload = &self->upload;
    char encodedInfo[0x80];
    char url[0x200];
    memset(encodedInfo, 0, sizeof(encodedInfo));
    B64Encode(playerInfo, encodedInfo, 0x50, 2);
    const char* suffix = isContest ? "&contest=1" : "";
    const char* protocol = self->secure ? "https" : "http";
    snprintf(url, sizeof(url), "%s://mariokartwii.sake.gs.nintendowifi.net/SakeFileServer/ghostupload.aspx?gameid=%d&regionid=%d&courseid=%d&score=%d&pid=%d&playerinfo=%s%s",
        protocol, GAME_ID, self->region, courseId, score, self->profileId, encodedInfo, suffix);
    DWC_GHTTPNewPost(&upload->post);
    if (upload->post == 0) {
        fn_1_1680F0(self, REQUEST_UPLOAD_GHOST, ERROR_NETWORK_LIBRARY);
        return false;
    }
    if (!ghttpPostAddFileFromMemoryA(upload->post, "ghost.bin", ghost, size, "ghost.bin", 0)) {
        fn_1_1680F0(self, REQUEST_UPLOAD_GHOST, 4);
        return false;
    }
    upload->id = DWC_PostGHTTPData(url, &upload->post, fn_1_167934, self);
    if (upload->id < 0) {
        fn_1_1680F0(self, REQUEST_UPLOAD_GHOST, ERROR_NETWORK_LIBRARY);
        return false;
    }
    fn_1_166FCC(self, REQUEST_UPLOAD_GHOST);
    return true;
}

bool fn_1_167230(Request* self, Times* times, int scoreMode) {
    void** playerInfos = self->playerInfos;
    for (int i = 0; i < times->count; i++) playerInfos[i] = times->playerInfos[i];
    int error = fn_1_16A508(GAME_ID, self->region, self->profileId, playerInfos, times->courseIds, times->times, times->count, scoreMode, fn_1_167BB0, self);
    if (error != 0) {
        fn_1_168048(self, REQUEST_SUBMIT_TIMES, error);
        return false;
    }
    fn_1_166FCC(self, REQUEST_SUBMIT_TIMES);
    return true;
}

bool fn_1_1672FC(Request* self, int courseId, int unk, int mode, RankingList* out) {
    self->rankings = out;
    int error = fn_1_169B40(GAME_ID, mode == 1 ? 0 : self->region, courseId, unk, fn_1_167AB0, self);
    if (error != 0) {
        fn_1_168048(self, REQUEST_TOP_TEN, error);
        return false;
    }
    fn_1_166FCC(self, REQUEST_TOP_TEN);
    return true;
}

// Downloads the ghost that is stored for a course, for the world or for the player's region
bool fn_1_1673A4(Request* self, int courseId, int mode, void* out, int* outSize) {
    self->file.out = out;
    self->file.outSize = outSize;
    if (mode == 1) snprintf(self->file.filter, sizeof(self->file.filter), "course = %d and gameid = 1687", courseId);
    else snprintf(self->file.filter, sizeof(self->file.filter), "course = %d and gameid = 1687 and region = %d", courseId, self->region);
    fn_1_16828C(&self->file.condition, self->file.filter, "time", 0, 1);
    if (DWC_GdbSearchRecordsAsync(lbl_1_data_E2A8, lbl_1_data_E290, 2, &self->file.condition, fn_1_167BFC, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_STORED_GHOST);
    return true;
}

bool fn_1_1674CC(Request* self, int fileId, void* out, int* outSize) {
    self->file.out = out;
    self->file.outSize = outSize;
    if (DWC_GdbDownloadFileAsync(fileId, FILE_SIZE_LIMIT, 1, fn_1_167F64, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_FILE);
    return true;
}

bool fn_1_167558(Request* self, int fileId, void* out) {
    self->file.out = out;
    if (DWC_GdbDownloadFileAsync(fileId, 0xE0, 1, fn_1_167FD0, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_FILE_E0);
    return true;
}

// Downloads the slowest ghost that is still faster than a time
bool fn_1_1675DC(Request* self, int courseId, int time, void* out, int* outSize) {
    self->file.out = out;
    self->file.outSize = outSize;
    snprintf(self->file.filter, sizeof(self->file.filter), "course = %d and gameid = 1687 and time < %d", courseId, time);
    fn_1_16828C(&self->file.condition, self->file.filter, "time desc", 0, 1);
    if (DWC_GdbSearchRecordsAsync(lbl_1_data_E2A0, lbl_1_data_E288, 1, &self->file.condition, fn_1_167BFC, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_FASTER_GHOST);
    return true;
}

bool fn_1_1676D8(Request* self, int courseId, int time, void* out, int* outSize) {
    char url[0x200];
    self->download.out = out;
    self->download.outSize = outSize;
    snprintf(url, sizeof(url), "%s://mariokartwii.sake.gs.nintendowifi.net/SakeFileServer/ghostdownload.aspx?gameid=1687&region=0&p0=%d&c0=%d&t0=%d",
        self->secure ? "https" : "http", self->profileId, courseId, time);
    self->download.id = DWC_GetGHTTPDataEx(url, GHOST_FILE_SIZE_LIMIT, 1, 0, fn_1_1679CC, self);
    if (self->download.id < 0) {
        fn_1_1680F0(self, REQUEST_GHOST, ERROR_NETWORK_LIBRARY);
        return false;
    }
    fn_1_166FCC(self, REQUEST_GHOST);
    return true;
}

// Finds the player's own friend info. The reply creates or updates the record if it is not up to date.
bool fn_1_1677B0(Request* self, FriendInfo* info) {
    self->own.info = info;
    if (DWC_GdbGetMyRecordsAsync(lbl_1_data_E2A4, lbl_1_data_E298, 2, fn_1_167CA8, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_OWN_FRIEND_INFO);
    return true;
}

bool fn_1_167840(Request* self, u32 profileId, FriendInfo* out) {
    self->friendInfo.info = out;
    snprintf(self->friendInfo.filter, sizeof(self->friendInfo.filter), "ownerid = %d", profileId);
    fn_1_16828C(&self->friendInfo.condition, self->friendInfo.filter, "recordid", 0, 1);
    if (DWC_GdbSearchRecordsAsync(lbl_1_data_E2A4, lbl_1_data_E298, 1, &self->friendInfo.condition, fn_1_167EE4, self) != 0) {
        fn_1_1681D8(self);
        return false;
    }
    fn_1_166FCC(self, REQUEST_FRIEND_INFO);
    return true;
}

// Reply to the ghost upload
void fn_1_167934(void*, int, int failed, Request* self) {
    if (failed) {
        fn_1_1680F0(self, self->type, ERROR_NETWORK_LIBRARY);
        return;
    }
    int result;
    if (sakeGetFileResultFromHeaders(ghttpGetHeaders(self->upload.id), &result) == 0) {
        fn_1_1680F0(self, self->type, 3);
        return;
    }
    if (result != 0) {
        fn_1_1680F0(self, self->type, ERROR_NOT_FOUND);
        return;
    }
    self->result = RESULT_DONE;
}

// Reply to the ghost download
void fn_1_1679CC(const void* data, int size, int failed, Request* self) {
    if (failed) {
        fn_1_1680F0(self, self->type, ERROR_NETWORK_LIBRARY);
        return;
    }
    int result;
    if (sakeGetFileResultFromHeaders(ghttpGetHeaders(self->download.id), &result) == 0) {
        fn_1_1680F0(self, self->type, 3);
        return;
    }
    if (result != 0) {
        fn_1_1680F0(self, self->type, ERROR_NOT_FOUND);
        return;
    }
    if (size > GHOST_FILE_SIZE_LIMIT) {
        fn_1_1680F0(self, self->type, ERROR_SIZE);
        return;
    }
    *self->download.outSize = size;
    memcpy(self->download.out, data, size);
    self->result = RESULT_DONE;
}

void fn_1_167AB0(int soapResult, RaceRankings* rankings, void* userData) {
    Request* self = (Request*)userData;
    if (self->state != STATE_BUSY) return;
    if (soapResult != 0) {
        fn_1_168034(self, self->type, soapResult);
        return;
    }
    if (rankings->result != 0) {
        fn_1_168048(self, self->type, rankings->result);
        return;
    }
    if (self->type == REQUEST_TOP_TEN) {
        int count = rankings->count;
        if (count > 10) count = 10;
        for (int i = 0; i < count; i++) {
            RankingEntry& entry = self->rankings->entries[i];
            entry.time = rankings->entries[i].time;
            memcpy(entry.playerInfo, rankings->entries[i].playerInfo, 0x50);
        }
        self->rankings->count = count;
    }
    self->result = RESULT_DONE;
}

void fn_1_167BB0(int soapResult, int* result, Request* self) {
    if (soapResult != 0) {
        fn_1_168034(self, self->type, soapResult);
        return;
    }
    if (*result != 0) {
        fn_1_168048(self, self->type, *result);
        return;
    }
    self->result = RESULT_DONE;
}

// Reply to a search for a ghost: starts the download of its file
void fn_1_167BFC(int count, DatabaseField** records, void* userData) {
    Request* self = (Request*)userData;
    if (count == 1) {
        int fileId;
        if (self->type == REQUEST_STORED_GHOST) {
            DatabaseField* fields = records[0];
            if (fields[0].value.number == -1) {
                fn_1_1680F0(self, self->type, ERROR_NOT_FOUND);
                return;
            }
            fileId = fields[1].value.number;
        } else {
            fileId = records[0][0].value.number;
        }
        if (DWC_GdbDownloadFileAsync(fileId, FILE_SIZE_LIMIT, 1, fn_1_167F64, self) != 0) fn_1_1681D8(self);
        return;
    }
    fn_1_1680F0(self, self->type, ERROR_NOT_FOUND);
}

void fn_1_167CA8(int count, DatabaseField** records, void* userData) {
    Request* self = (Request*)userData;
    if (count > 0) {
        DatabaseField* fields = records[0];
        int size = fields[0].value.binary.size;
        const FriendInfo* info; int same;
        const FriendInfo* stored = (const FriendInfo*)fields[0].value.binary.data;
        int recordId = fields[1].value.number;
        if (size == sizeof(FriendInfo)) {
            info = self->own.info;
            same = fn_1_167E28(stored, info);
            if (same) {
                self->result = RESULT_DONE;
                return;
            }
        }
        self->own.field.name = "info";
        self->own.field.type = FIELD_BINARY;
        self->own.field.value.binary.size = sizeof(FriendInfo);
        self->own.field.value.binary.data = self->own.info;
        if (DWC_GdbUpdateRecordAsync(lbl_1_data_E2A4, recordId, &self->own.field, 1) != 0) fn_1_1681D8(self);
    } else {
        self->own.field.name = "info";
        self->own.field.type = FIELD_BINARY;
        self->own.field.value.binary.size = sizeof(FriendInfo);
        self->own.field.value.binary.data = self->own.info;
        if (DWC_GdbCreateRecordAsync(lbl_1_data_E2A4, &self->own.field, 1, &self->own.recordId) != 0) fn_1_1681D8(self);
    }
}

int fn_1_167E28(const FriendInfo* a, const FriendInfo* b) {
    int difference;
    int same = 0;
    if (fn_800CB3E0(0x79B, &difference, a, b) == 0 && memcmp(a->unk4C, b->unk4C, 8) == 0 &&
        a->unk54 == b->unk54 && a->unk58 == b->unk58 && a->unk5C == b->unk5C && a->unk5E == b->unk5E) {
        same = 1;
    }
    return same;
}

void fn_1_167EE4(int count, DatabaseField** records, void* userData) {
    Request* self = (Request*)userData;
    if (count > 0) {
        DatabaseField* fields = records[0];
        int size = fields[0].value.binary.size;
        const void* data = fields[0].value.binary.data;
        if (size == sizeof(FriendInfo)) {
            memcpy(self->friendInfo.info, data, sizeof(FriendInfo));
            self->result = RESULT_DONE;
        } else {
            fn_1_1680F0(self, self->type, ERROR_SIZE);
        }
    } else {
        fn_1_1680F0(self, self->type, ERROR_NOT_FOUND);
    }
}

void fn_1_167F64(const void* data, int size, Request* self) {
    *self->file.outSize = size;
    if (size > FILE_SIZE_LIMIT) {
        fn_1_1680F0(self, self->type, ERROR_SIZE);
    } else {
        memcpy(self->file.out, data, size);
        self->result = RESULT_DONE;
    }
}

void fn_1_167FD0(const void* data, int size, Request* self) {
    if (size != 0xE0) {
        fn_1_1680F0(self, self->type, ERROR_SIZE);
    } else {
        memcpy(self->file.out, data, size);
        self->result = RESULT_DONE;
    }
}

void fn_1_168034(Request* self, int type, int soapResult) {
    fn_1_1680F0(self, type, soapResult == 1 ? 6 : ERROR_HTTP);
}

// Turns a result of the race service into a request error
void fn_1_168048(Request* self, int type, int serviceResult) {
    switch (serviceResult) {
    case 6: serviceResult = 9; break;
    case 7: serviceResult = 1; break;
    case 0x64: serviceResult = 2; break;
    case 0x65: serviceResult = 3; break;
    case 0x68: serviceResult = 4; break;
    case 0x69: serviceResult = 5; break;
    case 0x6A: serviceResult = 6; break;
    case 0x6B: serviceResult = 7; break;
    case 0x6C: serviceResult = 8; break;
    }
    fn_1_1680F0(self, type, serviceResult);
}

// Sets the error code that is shown to the player: 10300 + 10 * request type + error
void fn_1_1680F0(Request* self, int type, int error) {
    if (error == ERROR_NONE) return;
    if (error == ERROR_NETWORK_LIBRARY) {
        int kind;
        DWC_GetLastErrorEx(&self->error, &kind);
        DWC_ClearError();
        if (kind == 7) {
            self->result = RESULT_FATAL;
        } else {
            DWC_ShutdownGHTTP();
            DWC_InitGHTTP(0);
            self->result = RESULT_FAILED;
        }
        return;
    }
    int code = type * 10 + 10300;
    switch (error) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
    case 9:
        self->result = RESULT_FAILED;
        code += error;
        break;
    case 4:
    case 6:
        self->result = RESULT_FATAL;
        code += error;
        break;
    default:
        self->result = RESULT_FATAL;
        code += 8;
        break;
    }
    self->error = -code;
}

// Takes over the last error of the network library
void fn_1_1681D8(Request* self) {
    int code;
    int kind = DWC_GetLastError(&code);
    switch (kind) {
    case 7:
        fn_1_1680F0(self, -1, ERROR_NETWORK_LIBRARY);
        break;
    case 20:
        DWC_ClearError();
        self->error = code;
        self->result = RESULT_FAILED;
        break;
    case 9:
        self->error = code;
        self->result = RESULT_FATAL;
        break;
    default:
        self->error = code;
        self->result = RESULT_FATAL;
        break;
    }
}

int fn_1_168274(const Request* self, int mode) {
    if (mode == 1) return 0;
    return self->region;
}

// Constructor of a search condition
void fn_1_16828C(SearchCondition* self, const char* filter, const char* order, int offset, int limit) {
    self->filter = filter;
    self->order = order;
    self->offset = offset;
    self->limit = limit;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk20 = 0;
}
}
