/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectStart ov030_0220d2a0_usa_ConnectStart
#define GetConnectType target_0220d4d4
#define GetWepKey target_0220d6a8
#define MI_CpuFill8 target_0209561c
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" int GetConnectType(AcSearchWork *), GetWepKey(AcSearchWork *, int, AcWepKey *);
extern "C" void MI_CpuFill8(void *, int, int);

/* Finds the setting and the WEP key for the chosen candidate. One with a
 * key where it asks for none, or the other way round, is given up. */
extern "C" int ConnectStart(AcSearchWork *search) {
  AcBeacon *beacon = &search->beacons[search->candidateNo];
  search->connectType = GetConnectType(search);
  MI_CpuFill8(&search->wepKey, 0, sizeof(AcWepKey));
  if (GetWepKey(search, search->connectType, &search->wepKey)) {
    search->sharedKey = 1;
    if (((beacon->capability >> 4) & 1) == 0) {
      search->candidates[search->candidateNo].state = AC_RESULT_WRONG_KEY;
      return AC_PHASE_CONNECT_RETRY;
    }
    if (search->connectType == AC_TARGET_NWCUSBAP && beacon->ssid[9] == 0) {
      search->candidates[search->candidateNo].state = AC_RESULT_WRONG_KEY;
      return AC_PHASE_CONNECT_RETRY;
    }
  } else {
    search->sharedKey = 0;
    if (((beacon->capability >> 4) & 1) == 1) {
      search->candidates[search->candidateNo].state = AC_RESULT_WRONG_KEY;
      return AC_PHASE_CONNECT_RETRY;
    }
  }
  search->attempts = 0;
  search->failureReason = 0;
  return AC_PHASE_CONNECT;
}
