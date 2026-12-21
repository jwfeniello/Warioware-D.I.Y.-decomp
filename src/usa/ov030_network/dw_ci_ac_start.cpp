#include "wwdiy/dwc_core.h"

extern "C" int WCM_GetPhase(), WCM_StartupAsync(void *, void *);
extern "C" AcSearchWork *DWCi_AC_GetMemPtr(int);
extern "C" void DWCi_AC_SetError(int), DWCi_AC_MakeSearchList();
extern "C" u8 DWCi_AC_CallBackWCM[];

/* First phase: starts up the wireless hardware and makes the first list. */
extern "C" int DWCi_AC_Start() {
  int wcmPhase = WCM_GetPhase();
  AcSearchWork *search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  if (wcmPhase == 1) {
    int config[4];             /* the wireless manager's options */
    config[0] = search->dmaNo;
    config[1] = 0;
    config[2] = 0;
    config[3] = 0;
    DWCi_AC_MakeSearchList();
    int result = WCM_StartupAsync(config, DWCi_AC_CallBackWCM);
    if (result == 1 || result >= 4) {
      DWCi_AC_SetError(AC_ERROR_WCM_START);
      return AC_PHASE_ERROR;
    }
  } else
    return AC_PHASE_START;
  return AC_PHASE_SEARCH_START;
}
