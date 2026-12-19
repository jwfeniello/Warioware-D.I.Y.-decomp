/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetIPAddress ov030_0220e97c_usa_GetIPAddress
#define SOC_GetHostID target_0207a970
#define CheckSetDNS target_0220ec50
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" int SOC_GetHostID();   /* whether the DS has an IP address */
extern "C" void CheckSetDNS(AcSearchWork *);
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);

/* Waits up to 10 seconds for an IP address, then goes to the test. */
extern "C" int GetIPAddress(AcSearchWork *search) {
  if (SOC_GetHostID()) {
    CheckSetDNS(search);
    return search->skipConnectionTest == 1 ? AC_PHASE_TEST_END : AC_PHASE_TEST_CREATE;
  }
  u64 time = OS_GetTick() - search->startTick;
  if (UnsignedLongLongDivide(time << 6, DWC_TICKS_PER_SEC) < 10)
    return AC_PHASE_TEST_ADDRESS;
  search->candidates[search->candidateNo].state = AC_RESULT_GAVE_UP;
  return AC_PHASE_TEST_RETRY;
}
