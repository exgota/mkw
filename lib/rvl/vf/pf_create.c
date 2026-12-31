#include "revolution/vf/pf_str.h"
#include "revolution/vf/pf_file.h"
#include "revolution/vf/vf_struct.h"
#include "revolution/vf/pf_api_util.h"

PF_FILE* VFipf2_create(const char* path, u32 attr) {
    s32 err;
    PF_STR path_str;
    PF_FILE* p_file;

    err = VFiPFSTR_InitStr(&path_str, (const s8*)path, 1);
    if (err == 0) {
        err = VFiPFFILE_fopen(&path_str, 0x19, &p_file);
    } else {
        p_file = NULL;
        VFipf_vol_set.last_error = err;
    }

    p_file = (PF_FILE*)VFiPFAPI_convertReturnValue2NULL(err, p_file);
    return p_file;
}
