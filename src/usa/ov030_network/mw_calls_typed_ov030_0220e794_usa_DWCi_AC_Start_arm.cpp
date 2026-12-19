/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_Start ov030_0220e794_usa_DWCi_AC_Start
#define WCM_GetPhase target_020856c0
#define WCM_StartupAsync target_02084c60
#define DWCi_AC_GetMemPtr target_0220c9b8
#define DWCi_AC_SetError target_0220ca8c
#define DWCi_AC_MakeSearchList target_0220dae0
#define DWCi_AC_CallBackWCM target_0220d1d0
/* NAMES END */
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
