#include "revolution/vf/pf_str.h"
#include "revolution/vf/pf_file.h"
#include "revolution/vf/vf_struct.h"
#include "revolution/vf/pf_api_util.h"
#include "revolution/vf/pf_volume.h"

PF_FILE* VFipf2_fopen(const char* path, const char* mode) {
    s32 err;
    PF_STR path_str;
    PF_FILE* p_file;
    u32 open_mode;

    open_mode = VFiPFAPI_ParseOpenModeString(mode);
    if (open_mode == 0) {
        VFipf_vol_set.last_error = 10;
        p_file = NULL;
    } else {
        err = VFiPFSTR_InitStr(&path_str, (const s8*)path, 1);
        if (err == 0) {
            err = VFiPFFILE_fopen(&path_str, open_mode, &p_file);
        } else {
            p_file = NULL;
            VFipf_vol_set.last_error = err;
        }
        p_file = (PF_FILE*)VFiPFAPI_convertReturnValue2NULL(err, p_file);
    }
    return p_file;
}

s32 fn_80207B18(s8 drv_char, const u8* param) {
    s32 err = VFiPFVOL_format(drv_char, param);
    return VFiPFAPI_convertReturnValue(err);
}
