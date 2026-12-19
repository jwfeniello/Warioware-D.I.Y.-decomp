/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchStealth ov030_0220e468_usa_SearchStealth
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
#define NextSearchCheck target_0220e588
#define DWCi_AC_GetStealthChannel target_0220e0bc
#define SearchChannelAsync target_0220e770
#define gAnyBssid target_020ba8c8
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int NextSearchCheck(AcSearchWork *, int), DWCi_AC_GetStealthChannel(int);
extern "C" void SearchChannelAsync(void *bssid, void *ssid, int channel, int options);
extern "C" u8 gAnyBssid[];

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
