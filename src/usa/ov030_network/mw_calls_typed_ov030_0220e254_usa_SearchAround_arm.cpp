/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchAround ov030_0220e254_usa_SearchAround
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
#define NextSearchCheck target_0220e588
#define SearchChannelAsync target_0220e770
#define gAnyBssid target_020ba8c8
#define gAnySsid target_020ba8d0
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int NextSearchCheck(AcSearchWork *, int);
extern "C" void SearchChannelAsync(void *bssid, void *ssid, int channel, int options);
extern "C" u8 gAnyBssid[], gAnySsid[];

/* Listens for any access point, 300 ms on every second channel. */
extern "C" int SearchAround(AcSearchWork *search) {
  if (UnsignedLongLongDivide((OS_GetTick() - search->startTick) << 6, DWC_TICKS_PER_MS) >= 300) {
    search->channel += 2;
    if (search->channel >= 13)
      return NextSearchCheck(search, AC_PHASE_SEARCH_AROUND);
    search->startTick = OS_GetTick();
    SearchChannelAsync(gAnyBssid, gAnySsid, search->channel, 0x200000);
  }
  return AC_PHASE_SEARCH_AROUND;
}
