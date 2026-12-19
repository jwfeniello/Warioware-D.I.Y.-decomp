/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_Create ov030_0220c300_usa_AccessPointCreate
#define gAcBlocks target_02252720
#define MIi_CpuClear32 target_02095524
#define DWCi_AC_Alloc target_0220c7f0
#define DWCi_BM_GetApInfo target_0221434c
#define DWCi_AC_FreeAll target_0220c894
#define WCM_Init target_02084af0
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" AcBlocks gAcBlocks;
extern "C" void MIi_CpuClear32(int value, void *out, int size), DWCi_BM_GetApInfo(), DWCi_AC_FreeAll();
extern "C" void *DWCi_AC_Alloc(int block, int size);
extern "C" int WCM_Init(void *work, int size);

/* Starts auto-connect: allocates its five blocks, reads the DS's connection
 * settings and starts the wireless manager. Returns 0 if that fails. */
extern "C" int DWC_AC_Create(AcConfig *config) {
  gAcBlocks.control = (AcControl *)config->alloc(AC_MEM_CONTROL, sizeof(AcControl));
  MIi_CpuClear32(0, gAcBlocks.control, sizeof(AcControl));
  AcControl *control = gAcBlocks.control;
  control->alloc = config->alloc;
  control->release = config->release;
  control->phase = AC_PHASE_START;
  control->endPhase = AC_PHASE_START;
  control->allocated = AC_MEM_CONTROL;
  gAcBlocks.search = (AcSearchWork *)DWCi_AC_Alloc(AC_MEM_SEARCH, sizeof(AcSearchWork));
  gAcBlocks.wcm = DWCi_AC_Alloc(AC_MEM_WCM, 0x2300);
  gAcBlocks.socConfig = (AcSocConfig *)DWCi_AC_Alloc(AC_MEM_SOC_CONFIG, sizeof(AcSocConfig));
  gAcBlocks.netcheck = (AcNetcheckParam *)DWCi_AC_Alloc(AC_MEM_NETCHECK, sizeof(AcNetcheckParam));
  MIi_CpuClear32(0, gAcBlocks.search, sizeof(AcSearchWork));
  MIi_CpuClear32(0, gAcBlocks.wcm, 0x2300);
  MIi_CpuClear32(0, gAcBlocks.socConfig, sizeof(AcSocConfig));
  MIi_CpuClear32(0, gAcBlocks.netcheck, sizeof(AcNetcheckParam));
  AcSearchWork *search = gAcBlocks.search;
  search->dmaNo = config->dmaNo;
  search->powerMode = config->powerMode;
  AcNetcheckParam *netcheck = gAcBlocks.netcheck;
  netcheck->alloc = (void *)config->alloc;
  netcheck->release = (void *)config->release;
  netcheck->backupWork = 0;
  search->mode = config->mode;
  search->skipConnectionTest = config->skipConnectionTest;
  DWCi_BM_GetApInfo();
  int result = WCM_Init(gAcBlocks.wcm, 0x2300);  /* starts the wireless manager */
  if (result == 1 || result > 4) {
    DWCi_AC_FreeAll();
    return 0;
  }
  return 1;
}
