#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" int NextSearchCheck(AcSearchWork *, int);
extern "C" void SearchChannelAsync(void *bssid, void *ssid, int channel, int options);

/* Asks each candidate that was heard on a channel not its own on its own
 * one, 150 ms each. */
extern "C" int SearchDifferChannel(AcSearchWork *search) {
  if (UnsignedLongLongDivide((OS_GetTick() - search->startTick) << 6, DWC_TICKS_PER_MS) >= 150 ||
      search->candidates[search->targetNo].found == 1) {
    search->candidates[search->targetNo].found = 1;
    while (search->targetNo < search->candidateCount) {
      if (!search->candidates[search->targetNo].found)
        break;
      ++search->targetNo;
    }
    if (search->candidateCount <= search->targetNo) {
      search->targetNo = 0;
      return NextSearchCheck(search, AC_PHASE_SEARCH_DIFFER_CHANNEL);
    }
    search->startTick = OS_GetTick();
    int offset = search->targetNo * sizeof(AcBeacon);
    SearchChannelAsync(search->beacons[0].bssid + offset, search->beacons[0].ssid + offset,
                       ((AcSearchWork *)((u8 *)search + offset))->beacons[0].channel - 1, 0x300000);
  }
  return AC_PHASE_SEARCH_DIFFER_CHANNEL;
}
