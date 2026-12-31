#ifndef PF_FCLOSE_H
#define PF_FCLOSE_H

#include "revolution/vf/vf_struct.h"

#ifndef __MWERKS__
s32 VFipf2_fclose(PF_FILE* p_file);
#else
s32 VFipf2_errnum(PF_FILE* p_file);
#endif

#endif
