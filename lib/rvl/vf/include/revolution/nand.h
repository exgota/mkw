#ifndef VF_LOCAL_NAND_H
#define VF_LOCAL_NAND_H
#include "revolution/types.h"
#ifdef __cplusplus
extern "C" {
#endif
#define NAND_RESULT_OK 0
#define NAND_RESULT_ACCESS (-1)
#define NAND_RESULT_ALLOC_FAILED (-2)
#define NAND_RESULT_BUSY (-3)
#define NAND_RESULT_CORRUPT (-4)
#define NAND_RESULT_ECC_CRIT (-5)
#define NAND_RESULT_EXISTS (-6)
#define NAND_RESULT_INVALID (-8)
#define NAND_RESULT_MAXBLOCKS (-9)
#define NAND_RESULT_MAXFD (-10)
#define NAND_RESULT_MAXFILES (-11)
#define NAND_RESULT_NOEXISTS (-12)
#define NAND_RESULT_NOTEMPTY (-13)
#define NAND_RESULT_OPENFD (-14)
#define NAND_RESULT_AUTHENTICATION (-15)
#define NAND_RESULT_MAXDEPTH (-16)
#define NAND_RESULT_UNKNOWN (-64)
#define NAND_RESULT_FATAL_ERROR (-128)
#define NAND_MAX_PATH 64
#define NAND_ACCESS_READ 1
#define NAND_ACCESS_WRITE 2
#define NAND_ACCESS_RW 3
#define NAND_SEEK_SET 0
#define NAND_SEEK_CUR 1
#define NAND_SEEK_END 2
typedef struct NANDFileInfo {
    s32 fileDescriptor;
    s32 origFd;
    char origPath[NAND_MAX_PATH];
    char tmpPath[NAND_MAX_PATH];
    u8 accType;
    u8 stage;
    u8 mark;
} NANDFileInfo;
s32 NANDOpen(const char*, NANDFileInfo*, u8);
s32 NANDPrivateOpen(const char*, NANDFileInfo*, u8);
s32 NANDClose(NANDFileInfo*);
s32 NANDRead(NANDFileInfo*, void*, u32);
s32 NANDWrite(NANDFileInfo*, const void*, u32);
s32 NANDSeek(NANDFileInfo*, s32, s32);
s32 NANDGetLength(NANDFileInfo*, u32*);
#ifndef __MWERKS__
s32 NANDCreate(const char*, u8, u8);
s32 NANDCreateDir(const char*, u8, u8);
s32 NANDDelete(const char*);
#endif
s32 NANDPrivateCreate(const char*, u8, u8);
s32 NANDPrivateCreateDir(const char*, u8, u8);
s32 NANDPrivateDelete(const char*);
#ifdef __cplusplus
}
#endif
#endif
