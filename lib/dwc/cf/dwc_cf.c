#include <dwc/common/dwc_memfunc.h>
#include <rk_types.h>

typedef struct DWCCfNode {
  u8 pad[0x18];
  struct DWCCfNode* next;
} DWCCfNode;

static DWCCfNode* s_cfList;

s32 DWCi_CfReset(void) {
  while (s_cfList != NULL) {
    DWCCfNode* next = s_cfList->next;
    DWC_Free(11, s_cfList, 0);
    s_cfList = next;
  }
  return 0;
}
