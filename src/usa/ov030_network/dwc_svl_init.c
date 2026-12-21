#include "wwdiy/dwc_core.h"

extern s32 DWCi_SetError();
extern char str_ALLOC_intwork[];
extern SvlWork *gSvlWork;
extern void MI_CpuFill8();

/* Allocates the service locator's work; 0 and error -24100 without memory. */
int DWC_Svl_Init(DwcAlloc alloc,DwcFree release)
{
  if (gSvlWork != 0) {
    DWCi_SetError(9,-24100);
    return 0;
  }
  gSvlWork = alloc(str_ALLOC_intwork,sizeof(SvlWork));
  if (gSvlWork == 0) {
    DWCi_SetError(9,-24100);
    return 0;
  }
  MI_CpuFill8(gSvlWork,0,sizeof(SvlWork));
  gSvlWork->alloc = alloc;
  gSvlWork->release = release;
  return 1;
}
