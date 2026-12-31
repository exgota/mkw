#include <dwc/common/dwc_init.h>
#include <dwc/common/dwc_memfunc.h>
#include <dwc/common/dwci_memfunc.h>
#include <dwc/dwci_debug.h>
#include <gamespy/common/gsMemory.h>
#include <rvl/os/os.h>
#include <string.h>

extern void DWCi_Auth_InitInterface(DWC_AuthServer authSvr);
extern void DWCi_Np_SetInitFlag(int flag);
extern void DWCi_Np_GetConsoleid(void);
extern void DWCi_CfReset(void);
extern char lbl_802F3620[256];
extern char StatsServerHostname[64];

static u32 dwci_gamecode;

#define DWC_VERSION_STRING \
  "<< RVL_SDK - DWC \trelease build: Mar  1 2008 21:50:41 (0x4199_60831) >>"
#define DWC_SDKDEV_SERVER_HOSTNAME "sdkdev.gamespy.com"
#define DWC_GAMESTATS_SERVER_HOSTNAME "gamestats.gs.nintendowifi.net"

int DWC_Init(DWC_AuthServer authSvr, const char* gameName, u32 gameCode,
             DWCAllocEx allocator, DWCFreeEx freeer) {
  OSRegisterVersion(DWC_VERSION_STRING);

  DWCi_SetMemFunc(allocator, freeer);
  DWCi_Auth_InitInterface(authSvr);

  dwci_gamecode = gameCode;

  gsiMemoryCallbacksSet(&DWCi_GsMalloc, &DWCi_GsFree, &DWCi_GsRealloc,
                        &DWCi_GsMemalign);

  strcpy(lbl_802F3620, gameName);

  if (authSvr == DWC_SVR_DEV)
    strcpy(StatsServerHostname, DWC_SDKDEV_SERVER_HOSTNAME);
  else
    strcpy(StatsServerHostname, DWC_GAMESTATS_SERVER_HOSTNAME);

  DWCi_Np_SetInitFlag(1);
  DWCi_Np_GetConsoleid();

  return 0;
}

void DWC_Shutdown(void) {
  gsiMemoryCallbacksSet(&DWCi_GsMalloc, &DWCi_GsFree, &DWCi_GsRealloc,
                        &DWCi_GsMemalign);
  gethostbyname("clear");
  DWCi_CfReset();
  DWCi_Np_SetInitFlag(0);
}

u32 DWCi_GetGamecode(void) {
  return dwci_gamecode;
}
