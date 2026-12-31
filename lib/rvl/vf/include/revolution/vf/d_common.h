#ifndef D_COMMON_H
#define D_COMMON_H

#include "revolution/vf/vf_struct.h"

void dCommon_CopyPrfFileHeader(void* i_buff_p, u32 i_file_size, u16 i_version, u8 i_volatile);
s32 dCommon_FlushFromVol(PF_VOLUME* i_vol_p, int i_setLastDeviceError);

u32 dCommon_getResvSecNumFromDisk(struct PDM_DISK* p_disk);

#ifndef __MWERKS__
void dCommon_DevideBuff32(void* i_buf, u32 i_size, u32* i_1st_size_p, void* i_2nd_pp, u32* i_2nd_size_p, void* i_3rd_pp, u32* i_3rd_size_p);
enum FatType dCommon_GetNiceFatType(u32* spf, u32 SPU, u32 SPC, u32 BPS);
u32 dCommon_GetPhysicalOffset(u32 startBlock, u32 BPS, u32 reservedSecNum);
u32 dCommon_GetReservedSecFromFatType(enum FatType fatType);
u32 dCommon_GetRootEntNumFromFatType(enum FatType fatType);
int dCommon_IsPrfFile(void* i_buff_p);
void dCommon_MakeBootSector(u8* buf, enum FatType* type, u32 SPU, u32 SPC, u32 BPS, u8 jump0_1, u8 jump2, u32 secPerTrack, u32 reservedSecNum, u32 rootEntNum, u8 mediaDesc);
s32 dCommon_MakeFsInfoSec(u8* buf, u32 fsInfoSize);
void dCommon_PrintSignature(struct PR_BINHEADER* i_header_p);
int dCommon_ReadDummyBPB(u32 num_blocks, u8* buf, u32 block, u32* p_num_success, struct PDM_DISK* p_disk, s32* p_err, s32 (*makeBS)(struct PDM_DISK*, u8*, enum FatType*), s32 (*makeFS)(u8*));
int dCommon_WriteDummyBPB(u32 num_blocks, u32 block, u32* p_num_success, struct PDM_DISK* p_disk, s32* p_err);
u32 dCommon_getFileSizeFromDisk(struct PDM_DISK* p_disk);
s32 dCommon_getHandleIdxFromDisk(struct PDM_DISK* p_disk);
s32 dCommon_getLastDeviceErrorFromDisk(struct PDM_DISK* p_disk);
u32 dCommon_getRootEntNumFromDisk(struct PDM_DISK* p_disk);
void dCommon_initDriveInfo(void);
void dCommon_setFatTypeToDisk(struct PDM_DISK* p_disk, u32 i_fatType);
void dCommon_setFileSizeToDisk(struct PDM_DISK* p_disk, u32 i_fileSize);
void dCommon_setLastDeviceErrorToDisk(struct PDM_DISK* p_disk, s32 i_lastDevErr);
void dCommon_setLastDeviceErrorToDisk2(s32 i_handleIdx, s32 i_lastDevErr);
void dCommon_setResvSecNumToDisk(struct PDM_DISK* p_disk, u32 i_reservedSecNum);
void dCommon_setRootEntNumToDisk(struct PDM_DISK* p_disk, u32 i_rootEntNum);
#endif

#endif  // D_COMMON_H
