/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectAP ov030_0220d398_usa_ConnectAP
#define WCM_GetPhase target_020856c0
#define GetPowerMode target_0220d670
#define GetAuthMode target_0220d68c
#define WCM_ConnectAsync target_02085190
#define OS_GetTick target_02094654
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
int WCM_GetPhase();
int GetPowerMode(AcSearchWork *);
int GetAuthMode(AcSearchWork *);
void WCM_ConnectAsync(u8 *beacon, AcWepKey *, int);
u64 OS_GetTick();
}

/* Tries up to three times to join the chosen candidate (the later tries
 * without shared-key authentication); goes on to the connection test once
 * the wireless manager is connected. */
extern "C" int ConnectAP(AcSearchWork *search) {
  int offset;
  u8 *beacons;
  int wcmPhase = WCM_GetPhase();
  beacons = (u8 *)search->beacons;
  offset = search->candidateNo * sizeof(AcBeacon);
  if (wcmPhase == 3) {
    int powerMode = GetPowerMode(search);
    if (++search->attempts > 3) {
      search->attempts = 0;
      search->candidates[search->candidateNo].state = AC_RESULT_GAVE_UP;
      return AC_PHASE_CONNECT_RETRY;
    }
    if (search->attempts != 1) {
      if (search->failureReason == AC_FAILURE_AUTH_ALG) {
        search->sharedKey = 0;
      } else if (search->failureReason == AC_FAILURE_CHALLENGE) {
        search->attempts = 0;
        search->candidates[search->candidateNo].state = AC_RESULT_WRONG_KEY;
        return AC_PHASE_CONNECT_RETRY;
      } else if (search->failureReason == AC_FAILURE_FULL) {
        search->attempts = 0;
        search->candidates[search->candidateNo].state = AC_RESULT_FULL;
        return AC_PHASE_CONNECT_RETRY;
      } else if (search->attempts == 3) {
        search->sharedKey = 0;
      }
    }
    WCM_ConnectAsync(beacons + offset, &search->wepKey, powerMode | GetAuthMode(search));
  } else if (wcmPhase == 9) {
    search->attempts = 0;
    search->startTick = OS_GetTick();
    return AC_PHASE_TEST_START;
  }
  return AC_PHASE_CONNECT;
}
