#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_network.h"
#include "wwdiy/decls/ov030_network.h"

extern u8 SearchStart();
extern u8 SearchAround();
extern u8 SearchDifferChannel();
extern u8 SearchStealth();
extern u8 SearchEndCheck();

/* The phases that search. Returns the next phase: 7 once there is an access
 * point to connect to. */
int DWCi_AC_SearchAP(void)
{
  u8 next;
  AcSearchWork *search;
  int phase;
  int wcmPhase;

  search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  phase = DWCi_AC_GetPhase();
  wcmPhase = WCM_GetPhase();
  if (phase == AC_PHASE_SEARCH_START && wcmPhase == 3) {
    next = SearchStart(search);
    phase = (u32)next;
  }
  else if (phase == AC_PHASE_SEARCH_END) {
    next = SearchEndCheck(search,phase);
    phase = (u32)next;
  }
  else if (wcmPhase == 3 || wcmPhase == 6) {
    next = SearchEndCheck(search,phase);
    phase = (u32)next;
    if (phase != AC_PHASE_CONNECT_START) {
      if (phase == AC_PHASE_SEARCH_AROUND) {
        next = SearchAround(search);
        phase = (u32)next;
      }
      else if (phase == AC_PHASE_SEARCH_DIFFER_CHANNEL) {
        next = SearchDifferChannel(search);
        phase = (u32)next;
      }
      else if (phase == AC_PHASE_SEARCH_STEALTH) {
        next = SearchStealth(search);
        phase = (u32)next;
      }
    }
  }
  return phase;
}
