#include <rk_types.h>

// Font (RFNT) used by DvdErrorMessage. The bytes are extracted from the
// original main.dol at build time by tools/extract_blobs.py.
u8 lbl_802586A0[] __attribute__((aligned(32))) = {
#include "DvdErrorFont.inc"
};
