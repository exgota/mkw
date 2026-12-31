#include "revolution/vf/pf_dir.h"
#include "revolution/vf/pf_cache.h"
#include "revolution/vf/pf_fat.h"
#include "revolution/vf/pf_path.h"
#include "revolution/vf/pf_str.h"
#include "revolution/vf/pf_volume.h"

extern s32 fn_801F6764(PF_VOLUME* p_vol, PF_STR* p_path_str, s32, s32);

static void VFiPFDIR_FinalizeUDD(PF_DIR* p_dir) {
    p_dir->stat &= ~1u;
}

static void VFiPFDIR_FinalizeSDD(PF_SDD* p_sdd) {
    p_sdd->stat &= 0xFFFFFFFC;
    VFiPFFAT_FinalizeFFD(&p_sdd->ffd);
}

void VFiPFDIR_FinalizeAllDirs(PF_VOLUME* p_vol) {
    u16 i;
    u16 j;

    for (i = 0; i < 3u; ++i) {
        VFiPFDIR_FinalizeSDD(&p_vol->sdds[i]);
    }

    for (j = 0; j < 3u; ++j) {
        VFiPFDIR_FinalizeUDD(&p_vol->udds[j]);
    }

    p_vol->num_opened_directories = 0;
}

s32 fn_801F6BCC(PF_STR* p_path_str) {
    s32 err;
    PF_VOLUME* p_vol;

    if (p_path_str == NULL) {
        VFipf_vol_set.last_error = 10;
        return 10;
    }

    if (VFiPFSTR_StrNCmp(p_path_str, (const s8*)"\0\0\0\0\0\0\0", 1, 0, 1) == 0) {
        VFipf_vol_set.last_error = 10;
        return 10;
    }

    p_vol = VFiPFPATH_GetVolumeFromPath(p_path_str);
    if (p_vol == NULL) {
        VFipf_vol_set.last_error = 9;
        return 9;
    }

    err = VFiPFVOL_CheckForWrite(p_vol);
    if (err != 0) {
        VFipf_vol_set.last_error = err;
        p_vol->last_error = err;
        return err;
    }

    p_vol->cache.signature = NULL;
    err = fn_801F6764(p_vol, p_path_str, 0, 0);
    if (err != 0) {
        VFipf_vol_set.last_error = err;
        p_vol->last_error = err;
    } else {
        err = VFiPFCACHE_FlushFATCache(p_vol);
        if (err != 0) {
            VFipf_vol_set.last_error = err;
            p_vol->last_error = err;
        } else {
            err = VFiPFCACHE_FlushDataCacheSpecific(p_vol, NULL);
            if (err != 0) {
                VFipf_vol_set.last_error = err;
                p_vol->last_error = err;
            }
        }
    }

    p_vol->cache.signature = NULL;
    return err;
}
