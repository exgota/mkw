#include <rk_types.h>

// AX DSP microcode. The bytes are extracted from the original main.dol at
// build time by tools/extract_blobs.py.
u8 axDspSlave[] __attribute__((aligned(32))) = {
#include "rvlAxDspSlave.inc"
};
