#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/ov030_network.h"

extern char str_ALLOC_intwork[];
extern SvlWork *gSvlWork;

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
