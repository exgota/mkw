// Source: ogws (CC0-1.0) - src/revolution/CNT/cnt.c (adapted for MKW Aug 8 2007 SDK)
#include <revolution/CNT.h>
#include <revolution/ESP.h>
#include <revolution/OS.h>
#include <stdio.h>

extern s32 NANDLoggingAddMessageAsync(void* callback, const char* fmt, ...);

static const char* __CNTVersion =
    "<< RVL_SDK - CNT \trelease build: Aug  8 2007 02:10:20 (0x4199_60831) >>";

static s32 __CNTConvertErrorCode(s32 error);

void CNTInit(void) {
    OSRegisterVersion(__CNTVersion);
}

s32 CNTInitHandle(CNTHandle* handle, s32 fd, s32 idx) {
    char dir[32];
    sprintf(dir, "/content%d", idx);
    OSReport("Warning: CNTInitHandle(): directory '%s' is not found under '/'\n", dir);
    return 0;
}

s32 contentFastOpenNAND(CNTHandle* handle, s32 entrynum, CNTFileInfo* info) {
    ARCFileInfo arcInfo;

    if (!ARCFastOpen(&handle->arcHandle, entrynum, &arcInfo)) {
        return -0x1391;
    }

    info->handle = handle;
    info->offset = arcInfo.startOffset;
    info->length = arcInfo.length;
    info->position = 0;

    return 0;
}

s32 CNTConvertPathToEntrynum(CNTHandle* handle, const char* path) {
    return ARCConvertPathToEntrynum(&handle->arcHandle, path);
}

u32 CNTGetLength(const CNTFileInfo* info) {
    return info->length;
}

s32 contentReadNAND(CNTFileInfo* info, void* dst, u32 len, s32 offset) {
    s32 pos = (s32)info->position + offset;
    s32 ret;

    if (pos < 0 || (u32)pos > info->length) {
        return -0x1391;
    }

    ret = ESP_SeekContentFile(info->handle->fd, info->offset + pos, IPC_SEEK_BEG);
    if (ret < 0) {
        return __CNTConvertErrorCode(ret);
    }

    return __CNTConvertErrorCode(ESP_ReadContentFile(info->handle->fd, dst, len));
}

s32 contentCloseNAND(CNTFileInfo* info) {
#pragma unused(info)

    return 0;
}

static s32 __CNTConvertErrorCode(s32 error) {
    int i;
    const s32 errorMap[] = {
        0, 0, -1001, -5063, -1002, -5063, -1003, -5063,
        -1004, -5063, -1005, -5063, -1006, -5063, -1007, -5063,
        -1008, -5063, -1009, -5063, -1010, -5063, -1011, -5063,
        -1012, -5063, -1013, -5063, -1014, -5063, -1015, -5063,
        -1016, -5000, -1017, -5009, -1018, -5063, -1019, -5063,
        -1020, -5063, -1021, -5063, -1022, -5063, -1023, -5063,
        -1024, -5008, -1025, -5063, -1026, -5010, -1027, -5063,
        -1028, -5063, -1029, -5063, -1030, -5063, -1031, -5063,
        -1032, -5063, -1033, -5063, -1034, -5063, -1035, -5063,
        -1036, -5063, -1037, -5063, -1038, -5063, 0, 0,
        -102, -5010, -103, -5011, -114, -5012, -105, -5063,
        -116, -5013, -101, -5009, -108, -5063, -109, -5000,
        -107, -5063, -106, -5009, -115, -5063, -104, -5063,
        -111, -5063, -117, -5063, -118, -5008, -119, -5127,
        -1, -5010, -2, -5063, -3, -5063, -4, -5009,
        -5, -5063, -6, -5009, -7, -5063, -8, -5008,
        -9, -5063, -10, -5063, -11, -5063, -12, -5012,
        -13, -5063, -14, -5063, -15, -5063, -16, -5063,
        -17, -5063, -18, -5063, -19, -5063, -20, -5063,
        -21, -5063, -22, -5008, -23, -5063,
    };

    i = 0;

    if (error >= 0) {
        return error;
    }

    for (; i < ARRAY_SIZE(errorMap); i += 2) {
        if (error == errorMap[i]) {
            if (error == -0x72 || error == -0x74 || error == -0x75 ||
                error == -0x9 || error == -0xC) {
                char msg[128] __attribute__((aligned(64)));
                sprintf(msg, "ES error code: %d", error);
                NANDLoggingAddMessageAsync(NULL, msg);
            }
            return errorMap[i + 1];
        }
    }

    OSReport("CAUTION!  Unexpected error code [%d] was found.\n", error);
    {
        char msg[128] __attribute__((aligned(64)));
        sprintf(msg, "ES unexpected error code: %d", error);
        NANDLoggingAddMessageAsync(NULL, msg);
    }
    return -0x13C7;
}
