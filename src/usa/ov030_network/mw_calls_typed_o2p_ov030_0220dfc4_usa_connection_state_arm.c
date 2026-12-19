/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_SearchAP ov030_0220dfc4_usa_connection_state
#define SearchEndCheck target_0220e64c
#define WCM_GetPhase target_020856c0
#define DWCi_AC_GetPhase target_0220ca70
#define SearchStart target_0220e204
#define SearchAround target_0220e254
#define SearchDifferChannel target_0220e340
#define SearchStealth target_0220e468
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern s32 WCM_GetPhase();
extern u32 DWCi_AC_GetPhase();
extern u8 SearchStart();
extern u8 SearchAround();
extern u8 SearchDifferChannel();
extern u8 SearchStealth();
extern u8 SearchEndCheck();
extern void *DWCi_AC_GetMemPtr();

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
