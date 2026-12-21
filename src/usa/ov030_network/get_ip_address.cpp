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
