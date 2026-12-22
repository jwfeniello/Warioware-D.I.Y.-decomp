#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov030_network.h"

extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int NextSearchCheck(AcSearchWork *, int);

/* Calls each target by its name, 150 ms each, on every channel where a
 * nameless access point was heard. */
extern "C" int SearchStealth(AcSearchWork *search) {
  if (UnsignedLongLongDivide((OS_GetTick() - search->startTick) << 6, DWC_TICKS_PER_MS) >= 150 ||
      search->targets[search->targetNo].found == 1) {
    search->targets[search->targetNo].found = 0;
    ++search->targetNo;
    if (search->targetCount <= search->targetNo) {
      ++search->attempts;
      search->targetNo = 0;
      search->channel = DWCi_AC_GetStealthChannel(search->attempts);
    }
    if (search->channel < 0) {
      search->attempts = 0;
      return NextSearchCheck(search, AC_PHASE_SEARCH_STEALTH);
    }
    {
      search->startTick = OS_GetTick();
      SearchChannelAsync(gAnyBssid, search->targets[search->targetNo].ssid, search->channel, 0x300000);
    }
  }
  return AC_PHASE_SEARCH_STEALTH;
}
