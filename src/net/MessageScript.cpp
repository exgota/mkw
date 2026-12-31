// Installs the script that WiiConnect24 runs for incoming messages, together with its storage file.
#include <rk_types.h>

extern "C" {
enum ScriptResult { SCRIPT_OK = 0, SCRIPT_FILE_ERROR = 3, SCRIPT_NAND_ERROR = 4 };
enum { NAND_NOT_FOUND = -12, VF_FILE_EXISTS = 0x11, DRIVE_SIZE = 0x2800 };

struct MessageScriptManager { u32 unk00; };
struct ScriptFiles {
    const void* script;
    u32 scriptSize;
    const void* storage;
    u32 storageSize;
};
struct NandStatus {
    u32 owner;
    u16 group;
    u8 attribute;
    u8 permission;
};

int NANDGetType(const char* path, u64* type);
int NANDGetStatus(const char* path, NandStatus* status);
int NANDSetStatus(const char* path, const NandStatus* status);
int fn_80207F18(const char* path, u32 size);       // creates a drive file
int fn_80208C80(const char* drive);                // formats a drive
void* fn_802085CC(const char* path, int attributes); // creates a file
int VFMountDriveNANDFlashEx(const char* drive, const char* path);
int VFUnmountDrive(const char* drive);
void* VFOpenFile(const char* path, const char* mode, int attributes);
int VFCloseFile(void* file);
int VFWriteFile(void* file, const void* data, u32 size);
int VFGetLastError();
void NWC24GetScriptVfPath(char* out, u32 size);
void NWC24SetMsgExecScript();

int fn_1_168CE8(int* error, const ScriptFiles* files, int replaceScript, int replaceStorage, int onlyCreate);
int fn_1_168EC8(int* error, const char* name, const void* data, u32 size, int replace);
}

static const char driveName[4] = "S";
const char* lbl_1_data_E2B8 = driveName;

extern "C" {
void fn_1_168CB8(MessageScriptManager* self) { self->unk00 = 0; }

u32 fn_1_168CC4(const MessageScriptManager* self) { return self->unk00; }

int fn_1_168CCC(int* error, const ScriptFiles* files, int replaceScript, int replaceStorage) {
    return fn_1_168CE8(error, files, replaceScript, replaceStorage, 0);
}

// Creates the empty drive only
int fn_1_168CD4(int* error) { return fn_1_168CE8(error, 0, 0, 0, 1); }

int fn_1_168CE8(int* error, const ScriptFiles* files, int replaceScript, int replaceStorage, int onlyCreate) {
    char path[0x40];
    NandStatus status;
    u64 type;
    int result;
    int created = 0;
    NWC24GetScriptVfPath(path, sizeof(path));
    int r = NANDGetType(path, &type);
    if (r == NAND_NOT_FOUND) {
        r = fn_80207F18(path, DRIVE_SIZE);
        if (r != 0) { *error = r; return SCRIPT_NAND_ERROR; }
        r = NANDGetStatus(path, &status);
        if (r != 0) { *error = r; return SCRIPT_NAND_ERROR; }
        status.permission = 0x3F; // readable and writable for everyone
        r = NANDSetStatus(path, &status);
        if (r != 0) { *error = r; return SCRIPT_NAND_ERROR; }
        created = 1;
    } else if (r != 0) {
        *error = r;
        return SCRIPT_NAND_ERROR;
    }
    if (onlyCreate && !created) return SCRIPT_OK;

    r = VFMountDriveNANDFlashEx(lbl_1_data_E2B8, path);
    if (r != 0) {
        *error = r;
        return SCRIPT_FILE_ERROR;
    }
    if (created) {
        r = fn_80208C80(lbl_1_data_E2B8);
        if (r != 0) {
            *error = r;
            result = SCRIPT_FILE_ERROR;
            goto unmount;
        }
    }
    if (onlyCreate) {
        result = SCRIPT_OK;
    } else {
        r = fn_1_168EC8(error, "/onrecv.kwb", files->script, files->scriptSize, replaceScript);
        if (r != SCRIPT_OK) {
            result = SCRIPT_FILE_ERROR;
        } else {
            if (files->storage != 0 && files->storageSize != 0) {
                r = fn_1_168EC8(error, "/storage.bin", files->storage, files->storageSize, replaceStorage);
                if (r != SCRIPT_OK) {
                    result = SCRIPT_FILE_ERROR;
                    goto unmount;
                }
            }
            result = SCRIPT_OK;
        }
    }
unmount:
    r = VFUnmountDrive(lbl_1_data_E2B8);
    if (r != 0) {
        *error = r;
        return SCRIPT_FILE_ERROR;
    }
    return result;
}

// Writes a file. One that exists already is only replaced when asked to.
int fn_1_168EC8(int* error, const char* name, const void* data, u32 size, int replace) {
    void* file = fn_802085CC(name, 0);
    if (file == 0) {
        if (VFGetLastError() == VF_FILE_EXISTS) {
            if (replace) {
                file = VFOpenFile(name, "w", 0);
                if (file == 0) {
                    *error = VFGetLastError();
                    return SCRIPT_FILE_ERROR;
                }
            }
        } else {
            *error = VFGetLastError();
            return SCRIPT_FILE_ERROR;
        }
    }
    if (file != 0) {
        int result;
        int r = VFWriteFile(file, data, size);
        if (r != 0) {
            *error = r;
            result = SCRIPT_FILE_ERROR;
        } else {
            result = SCRIPT_OK;
        }
        r = VFCloseFile(file);
        if (r != 0) {
            *error = r;
            return SCRIPT_FILE_ERROR;
        }
        return result;
    }
    return SCRIPT_OK;
}

void fn_1_168FC8() { NWC24SetMsgExecScript(); }
}
