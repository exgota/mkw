#ifndef NAND_DRV_H
#define NAND_DRV_H

#include "revolution/vf/vf_struct.h"

s32 VFi_nanddrv_init_drv_tbl(struct PDM_DISK_TBL* p_disk_tbl, u32 ui_ext);

s32 nanddrv_init(struct PDM_DISK* p_disk);
s32 nanddrv_mount(struct PDM_DISK* p_disk);
s32 nanddrv_format(struct PDM_DISK* p_disk, const u8* param);
s32 nanddrv_pread(struct PDM_DISK* p_disk, u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success);
s32 nanddrv_pwrite(struct PDM_DISK* p_disk, const u8* p_buf, u32 block, u32 num_blocks, u32* p_num_success);
s32 nanddrv_unmount(struct PDM_DISK* p_disk);
s32 nanddrv_finalize(struct PDM_DISK* p_disk);
s32 nanddrv_get_disk_info(struct PDM_DISK* p_disk, struct PDM_DISK_INFO* p_disk_info);

s32 nanddrv_physical_read(u32 num_blocks, u8* buf, u32 block, u32 bps, u32* p_num_success, struct PDM_DISK* p_disk);
s32 nanddrv_physical_write(u32 num_blocks, const u8* buf, u32 block, u32 bps, u32* p_num_success, struct PDM_DISK* p_disk);

#ifndef __MWERKS__
struct NANDFileInfo;
s32 VFi_NandClose(struct NANDFileInfo* info);
s32 VFi_NandFlushNANDFromHandleIdx(s32 i_handleIdx, int i_setLastDeviceError);
s32 VFi_NandGetLength(struct NANDFileInfo* info, u32* length);
s32 VFi_NandOpenSp(const char* path, void* info, u8 accType, u32 i_handleIdx);
s32 VFi_NandRead(struct NANDFileInfo* info, void* buf, u32 length);
#endif

#endif  // NAND_DRV_H
