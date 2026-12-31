// Nwc24DlManager: creates and deletes the background download tasks of WiiConnect24 and reads the files they fetched.
#include <rk_types.h>

extern "C" {
enum DlResult { DL_OK = 0, DL_NOT_FOUND = 1, DL_BUFFER_TOO_SMALL = 2, DL_FILE_ERROR = 3, DL_TASK_ERROR = 4 };
enum { VF_NO_DRIVE = 0xB001, VF_NO_FILE = 2, NWC24_NOT_FOUND = -13, NAND_NOT_FOUND = -12 };
enum SecurityType { SECURITY_NONE, SECURITY_ENCRYPTED, SECURITY_SIGNED, SECURITY_ENCRYPTED_AND_SIGNED };

struct DlTask { u8 data[0x200]; };
struct Nwc24DlManager { u32 unk00; };
struct DlTaskConfig {
    int securityType;
    int type;
    const char* url;
    int unk0C;
    const void* encryptionKey;
    u32 fileSystemSize;
    u16 interval;
    u16 retryMargin;
    u16 serverInterval;
    s16 count;
    s16 subTask;
    s16 countryCode;
};

int VFMountDriveNANDFlashEx(const char* drive, const char* path);
int VFUnmountDrive(const char* drive);
void* VFOpenFile(const char* path, const char* mode, int attributes);
int VFCloseFile(void* file);
int VFReadFile(void* file, void* out, int size, int* read);
int VFDeleteFile(const char* path);
int VFGetFileSizeByFd(void* file);
int VFGetLastError();
int NANDGetType(const char* path, u64* type);
s64 OSGetTime();
void OSPanic(const char* file, int line, const char* message, ...);
int fn_1_1687C4(int* error, const DlTaskConfig& config, DlTask* task, const void* id, int isNew);
int NWC24GetDlTaskMine(DlTask* task);
int NWC24DeleteDlTask(DlTask* task);
int NWC24InitDlTask(DlTask* task, int type);
void NWC24GetDlVfPath(char* out, u32 size);
int NWC24CreateDlVf(DlTask* task, u32 size);
int NWC24AddDlTask(DlTask* task);
int NWC24UpdateDlTask(DlTask* task);
int NWC24GetDlTaskMineEx(DlTask* task, const void* id);
void NWC24GetDlLastUpdate(DlTask* task, u32* time);
// These names in the symbol list are shifted by one or more functions, so the arguments tell what they do
int NWC24SetDlOptOutFlags(DlTask* task, int flags);
int NWC24GetDlId(DlTask* task, u8 subTask);
int NWC24SetDlInterval(DlTask* task, u16 interval);
int NWC24GetDlInterval(DlTask* task, u16 retryMargin);
int NWC24SetDlServerInterval(DlTask* task, u16 interval);
int NWC24GetDlRetryMargin(DlTask* task, int unk);
int NWC24SetDlPublicKey(DlTask* task, const void* key);
int NWC24GetDlOptOutFlags(DlTask* task, u8 countryCode);
int NWC24SetDlRetryMargin(DlTask* task, int flags);
int NWC24SetDlFlags(DlTask* task, const void* id);
int NWC24SetDlUrl(DlTask* task, s16 count);
int NWC24GetDlServerInterval(DlTask* task, const char* url);
}

static const char driveName[8] = "D";
const char* lbl_1_data_E2B0 = driveName;

extern "C" {
void Nwc24DlManager_construct(Nwc24DlManager* self) { self->unk00 = 0; }

u32 fn_1_1682C4(const Nwc24DlManager* self) { return self->unk00; }

// Creates the game's own task, or changes the one that exists
int fn_1_1682CC(int* error, const DlTaskConfig& config, int replace) {
    DlTask task;
    int isNew = 0;
    int r = NWC24GetDlTaskMine(&task);
    if (r == NWC24_NOT_FOUND) {
        isNew = 1;
    } else if (r != 0) {
        *error = r;
        return DL_TASK_ERROR;
    }
    if (replace && !isNew) {
        r = NWC24DeleteDlTask(&task);
        if (r != 0) {
            *error = r;
            return DL_TASK_ERROR;
        }
        isNew = 1;
    }
    return fn_1_1687C4(error, config, &task, 0, isNew);
}

int fn_1_168C18(int* error, DlTask* task, const void* id);

// The same for a task with an id. time receives when it last ran.
int fn_1_16838C(int* error, const DlTaskConfig& config, const void* id, u32* time, int replace) {
    DlTask task;
    int isNew = 0;
    if (time) {
        time[1] = 0;
        time[0] = 0;
    }
    int r = fn_1_168C18(error, &task, id);
    if (r == DL_NOT_FOUND) {
        isNew = 1;
    } else if (r != DL_OK) {
        return r;
    }
    if (replace && !isNew) {
        int d = NWC24DeleteDlTask(&task);
        if (d != 0) {
            *error = d;
            return DL_TASK_ERROR;
        }
        isNew = 1;
    }
    int result = fn_1_1687C4(error, config, &task, id, isNew);
    if (result == DL_OK && time) NWC24GetDlLastUpdate(&task, time);
    return result;
}

void fn_1_168498(char* out, u32 size) { NWC24GetDlVfPath(out, size); }

// Reads a downloaded file
int fn_1_16849C(int* error, void* out, int outSize, const char* name, int* fileSize) {
    char path[0x40];
    NWC24GetDlVfPath(path, sizeof(path));
    int r = VFMountDriveNANDFlashEx(lbl_1_data_E2B0, path);
    if (r != 0) {
        if (r == VF_NO_DRIVE) return DL_NOT_FOUND;
        *error = r;
        return DL_FILE_ERROR;
    }
    int size;
    int result;
    void* file = VFOpenFile(name, "r", 0);
    if (file == 0) {
        if (VFGetLastError() == VF_NO_FILE) {
            result = DL_NOT_FOUND;
        } else {
            *error = VFGetLastError();
            result = DL_FILE_ERROR;
        }
    } else {
        size = VFGetFileSizeByFd(file);
        if (size < 0) {
            *error = VFGetLastError();
            result = DL_FILE_ERROR;
        } else if (size > outSize) {
            return DL_BUFFER_TOO_SMALL;
        } else {
            r = VFReadFile(file, out, size, 0);
            if (r != 0) {
                *error = r;
                result = DL_FILE_ERROR;
            } else {
                r = VFCloseFile(file);
                if (r != 0) {
                    *error = r;
                    result = DL_FILE_ERROR;
                } else {
                    if (fileSize) *fileSize = size;
                    result = DL_OK;
                }
            }
        }
    }
    r = VFUnmountDrive(lbl_1_data_E2B0);
    if (r != 0) {
        *error = r;
        result = DL_FILE_ERROR;
    }
    return result;
}

int fn_1_168600(int* error) {
    DlTask task;
    int r = NWC24GetDlTaskMine(&task);
    if (r == NWC24_NOT_FOUND) return DL_OK;
    if (r != 0) {
        *error = r;
        return DL_TASK_ERROR;
    }
    r = NWC24DeleteDlTask(&task);
    if (r != 0) {
        *error = r;
        return DL_TASK_ERROR;
    }
    return DL_OK;
}

int fn_1_168674(int* error, const void* id) {
    DlTask task;
    int r = fn_1_168C18(error, &task, id);
    if (r != DL_OK) return r;
    r = NWC24DeleteDlTask(&task);
    if (r != 0) {
        *error = r;
        return DL_TASK_ERROR;
    }
    return DL_OK;
}

// Deletes a downloaded file
int fn_1_1686F8(int* error, const char* name) {
    char path[0x40];
    NWC24GetDlVfPath(path, sizeof(path));
    int r = VFMountDriveNANDFlashEx(lbl_1_data_E2B0, path);
    if (r != 0) {
        if (r == VF_NO_DRIVE) return DL_NOT_FOUND;
        *error = r;
        return DL_FILE_ERROR;
    }
    int result;
    r = VFDeleteFile(name);
    if (r != 0) {
        if (r == VF_NO_FILE) {
            result = DL_NOT_FOUND;
        } else {
            *error = VFGetLastError();
            result = DL_FILE_ERROR;
        }
    } else {
        result = DL_OK;
    }
    r = VFUnmountDrive(lbl_1_data_E2B0);
    if (r != 0) {
        *error = r;
        result = DL_FILE_ERROR;
    }
    return result;
}

int fn_1_168B98(DlTask* task, u32 size);

#define CHECK(call) r = call; if (r != 0) { *error = r; return DL_TASK_ERROR; }

// Fills in a task and adds or updates it
int fn_1_1687C4(int* error, const DlTaskConfig& config, DlTask* task, const void* id, int isNew) {
    if (config.securityType == SECURITY_NONE) {
#line 297
        OSPanic("Nwc24DlManager.cpp", __LINE__, "Nwc24DlManager: security type must not be SECURITY_NONE in release build.\n");
    }
    int r;
    if (isNew) {
        CHECK(NWC24InitDlTask(task, config.type));
        if (config.type == 2) { CHECK(NWC24SetDlOptOutFlags(task, 1)); }
        if (config.subTask != -1) { CHECK(NWC24GetDlId(task, (u8)config.subTask)); }
        CHECK(NWC24SetDlInterval(task, config.interval));
        if (config.retryMargin != 0) { CHECK(NWC24GetDlInterval(task, config.retryMargin)); }
        if (config.serverInterval != 0) { CHECK(NWC24SetDlServerInterval(task, config.serverInterval)); }
        if (config.unk0C != 0) { CHECK(NWC24GetDlRetryMargin(task, config.unk0C)); }
        int flags = 0;
        int security = config.securityType;
        if (security == SECURITY_NONE || security == SECURITY_ENCRYPTED) flags = 4;
        if (security == SECURITY_ENCRYPTED_AND_SIGNED) {
            flags += 2;
            CHECK(NWC24SetDlPublicKey(task, config.encryptionKey));
        }
        if (config.countryCode != -1) { CHECK(NWC24GetDlOptOutFlags(task, (u8)config.countryCode)); }
        if (flags != 0) { CHECK(NWC24SetDlRetryMargin(task, flags)); }
        if (id) { CHECK(NWC24SetDlFlags(task, id)); }
    }
    CHECK(fn_1_168B98(task, config.fileSystemSize));
    CHECK(NWC24SetDlUrl(task, config.count));
    CHECK(NWC24GetDlServerInterval(task, config.url));
    if (isNew) {
        CHECK(NWC24AddDlTask(task));
    } else {
        CHECK(NWC24UpdateDlTask(task));
    }
    return DL_OK;
}

int fn_1_168AE0(int* error, u32 size) {
    DlTask task;
    int r;
    CHECK(NWC24InitDlTask(&task, 3));
    CHECK(fn_1_168B98(&task, size));
    return DL_OK;
}

// Creates the file system for downloads if there is none
int fn_1_168B98(DlTask* task, u32 size) {
    char path[0x40];
    u64 type;
    NWC24GetDlVfPath(path, sizeof(path));
    int r = NANDGetType(path, &type);
    if (r == NAND_NOT_FOUND) {
        r = NWC24CreateDlVf(task, size);
        if (r != 0) return r;
    } else if (r != 0) {
        return -1;
    }
    return 0;
}

int fn_1_168C18(int* error, DlTask* task, const void* id) {
    int r = NWC24GetDlTaskMineEx(task, id);
    if (r != 0) {
        *error = r;
        if (r == NWC24_NOT_FOUND) return DL_NOT_FOUND;
        return DL_TASK_ERROR;
    }
    return DL_OK;
}

// Seconds since 1970, for a clock that is set to Japanese time (nine hours ahead)
s64 fn_1_168C70() {
    return OSGetTime() / (*(u32*)0x800000F8 / 4) + (946684800 - 9 * 60 * 60);
}
}
