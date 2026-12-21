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
