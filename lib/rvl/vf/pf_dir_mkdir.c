#include "revolution/vf/pf_clib.h"
#include "revolution/vf/pf_dir.h"
#include "revolution/vf/pf_entry.h"
#include "revolution/vf/pf_fat.h"
#include "revolution/vf/pf_path.h"
#include "revolution/vf/pf_str.h"
#include "revolution/vf/pf_volume.h"
#include "revolution/vf/pf_w_clib.h"

void fn_802047F4(s8* p_short, u16* p_unicode, struct PF_STR* p_str);

typedef struct PF_DIR_MKDIR_INFO {
    u32 f00;
    u32 f04;
    PF_VOLUME* p_vol;
    u32 parent_start_cluster;
    u32 next_pos;
    u32 flag;
    u8 num_entry_LFNs;
    u8 has_lfn;
    u8 check_sum;
    u8 attr;
    s8 name_1c[0x208];
    u16 modify_time;
    u16 modify_date;
    u32 file_size;
    u8 attr2;
    s8 short_name[13];
    s8 long_name_s[0x20A];
    u16 name_w[0x104];
    u16 short_name_w[13];
    u16 long_name_w[261];
} PF_DIR_MKDIR_INFO;

s32 fn_801F6764(PF_VOLUME* p_vol, PF_STR* p_path_str, u32 unused, PF_DIR_MKDIR_INFO* p_info) {
    s32 err;
    PF_DIR_ENT ent;
    PF_DIR_ENT parent_ent;
    PF_FFD ffd;
    PF_STR parent_path;
    PF_STR dir_name;
    PF_FAT_HINT hint;
    u32 prev_chain[2];
    u32 pos;
    u32 sector;
    u16 len;

    sector = 0;
    err = VFiPFPATH_SplitPath(p_path_str, &parent_path, &dir_name);
    if (err != 0) {
        return err;
    }

    err = VFiPFENT_GetParentEntryOfPath(&parent_ent, p_vol, &parent_path);
    if (err != 0) {
        return err;
    }

    if (p_info != NULL) {
        p_info->parent_start_cluster = parent_ent.start_cluster;
    }

    VFiPFFAT_InitFFD(&ffd, &hint, p_vol, &parent_ent.start_cluster);
    err = VFiPFENT_findEntry(&ffd, &ent, 0, &dir_name, 0x77, 0, 0);
    if (err == 0) {
        return 8;
    }
    if (err != 3) {
        return err;
    }

    len = VFiPFSTR_StrNumChar(&dir_name, 1);
    if (len > 0xFF || len + parent_ent.path_len > 0x103) {
        return 2;
    }

    do {
        err = VFiPFENT_InitENT(&ent, &dir_name, 0x10, 1, &parent_ent, p_vol);
        if (err != 0) {
            break;
        }

        VFiPFFAT_InitFFD(&ffd, &hint, p_vol, &parent_ent.start_cluster);
        err = VFiPFENT_allocateEntry(&ent, ent.num_entry_LFNs + 1, &ffd, prev_chain, NULL, 0x77, &pos);
        if (err != 0) {
            break;
        }

        ent.start_cluster = 0;
        VFiPFFAT_InitFFD(&ffd, &hint, p_vol, &ent.start_cluster);
        err = VFiPFFAT_GetSectorSpecified(&ffd, 0, 1, &sector);
        if (sector == 0xFFFFFFFF) {
            err = 6;
        }
        if (err != 0) {
            break;
        }

        err = VFiPFENT_FillVoidEntryToSectors(p_vol, sector, p_vol->bpb.sectors_per_cluster, 1, &ent, &parent_ent);
        if (err == 0) {
            if (ent.long_name[0] != 0 && (VFipf_vol_set.setting & 2) == 2) {
                VFiPFPATH_AdjustExtShortName(ent.short_name, pos);
                ent.check_sum = VFiPFENT_CalcCheckSum(&ent);
            }
            err = VFiPFENT_UpdateEntry(&ent, prev_chain, 0);
        }

        if (err != 0) {
            VFiPFFAT_FreeChain(&ffd, ent.start_cluster, -1, -1);
        } else if (p_info != NULL) {
            p_info->p_vol = p_vol;
            p_info->f00 = 0;
            p_info->f04 = 0;
            p_info->next_pos = pos + 1;
            p_info->num_entry_LFNs = ent.num_entry_LFNs;
            p_info->attr = ent.attr;
            p_info->modify_time = ent.modify_time;
            p_info->modify_date = ent.modify_date;
            p_info->file_size = ent.file_size;
            p_info->attr2 = ent.attr;
            if (VFiPFSTR_GetCodeMode(&dir_name) == 1) {
                fn_802047F4(p_info->name_1c, NULL, &dir_name);
                p_info->flag |= 1;
            } else {
                fn_802047F4(p_info->name_1c, p_info->name_w, &dir_name);
                p_info->flag |= 2;
            }
            VFipf_strcpy(p_info->short_name, ent.short_name);
            if ((p_info->flag & 2) == 2) {
                VFiPFPATH_transformInUnicode(p_info->short_name_w, p_info->short_name);
            }
            if (ent.long_name[0] == 0) {
                p_info->has_lfn = 0;
                p_info->check_sum = 0;
                p_info->long_name_s[0] = 0;
                if ((p_info->flag & 2) == 2) {
                    p_info->long_name_w[0] = 0;
                }
            } else {
                p_info->has_lfn = 1;
                p_info->check_sum = ent.check_sum;
                if ((VFipf_vol_set.setting & 2) == 2) {
                    VFipf_vol_set.setting = (VFipf_vol_set.setting & ~3) | 1;
                    VFiPFPATH_transformFromUnicodeToNormal(p_info->long_name_s, ent.long_name);
                    VFipf_vol_set.setting = (VFipf_vol_set.setting & ~3) | 2;
                } else {
                    VFiPFPATH_transformFromUnicodeToNormal(p_info->long_name_s, ent.long_name);
                }
                if ((p_info->flag & 2) == 2) {
                    VFipf_w_strcpy(p_info->long_name_w, ent.long_name);
                }
            }
        }
    } while (0);

    return err;
}
