#include "revolution/vf/pf_str.h"
#include "revolution/vf/pf_file.h"
#include "revolution/vf/vf_struct.h"
#include "revolution/vf/pf_api_util.h"

s32 fn_801F6BCC(PF_STR* p_path_str);

int fn_80207C1C(const char* path) {
    s32 err;
    PF_STR path_str;

    err = VFiPFSTR_InitStr(&path_str, (const s8*)path, 1);
    if (err == 0) {
        err = fn_801F6BCC(&path_str);
    } else {
        VFipf_vol_set.last_error = err;
    }

    return VFiPFAPI_convertReturnValue(err);
}
