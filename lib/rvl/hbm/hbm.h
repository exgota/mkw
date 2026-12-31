// Structures and constants of the HOME button menu library, layout as in the public ogws project
#pragma once

#include <rk_types.h>

#include <rvl/kpad/kpad.h>
#include <rvl/wpad/wpad.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum HBMSelectBtnNum {
  HBM_SELECT_NULL = -1,
  HBM_SELECT_HOMEBTN,
  HBM_SELECT_BTN1, // Wii menu
  HBM_SELECT_BTN2, // reset
  HBM_SELECT_BTN3,
  HBM_SELECT_BTN4,
  HBM_SELECT_MAX
} HBMSelectBtnNum;

typedef int (*HBMSoundCallback)(int event, int argument);

typedef struct HBMDataInfo {
  void* layoutBuf;                // 0x00
  void* spkSeBuf;                 // 0x04
  void* msgBuf;                   // 0x08
  void* configBuf;                // 0x0c
  void* mem;                      // 0x10
  HBMSoundCallback soundCallback; // 0x14
  BOOL backFlag;                  // 0x18
  int region;                     // 0x1c
  BOOL cursor;                    // 0x20
  int messageFlag;                // 0x24
  u32 configBufSize;              // 0x28
  u32 memSize;                    // 0x2c
  f32 frameDelta;                 // 0x30
  Vec2 adjust;                    // 0x34
  void* allocator;                // 0x3c
} HBMDataInfo;

typedef struct HBMKPadData {
  KPADStatus* kpad; // 0x0
  Vec2 pos;         // 0x4
  u32 use_devtype;  // 0xc
} HBMKPadData;

typedef struct HBMControllerData {
  HBMKPadData wiiCon[4];
} HBMControllerData;

void HBMCreate(const HBMDataInfo* info);
void HBMInit(void);
HBMSelectBtnNum HBMCalc(const HBMControllerData* controllers);
void HBMDraw(void);
HBMSelectBtnNum HBMGetSelectBtnNum(void);
void HBMSetAdjustFlag(BOOL flag);
void HBMStartBlackOut(void);
void HBMCreateSound(void* data, void* memory, u32 memorySize);
void HBMUpdateSound(void);

#ifdef __cplusplus
}
#endif
