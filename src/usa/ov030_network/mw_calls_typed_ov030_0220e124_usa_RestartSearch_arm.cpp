/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_SearchReStart ov030_0220e124_usa_RestartSearch
#define OS_GetTick target_02094654
#define SearchChannelAsync target_0220e770
#define gAnyBssid target_020ba8c8
#define DWCi_AC_GetMemPtr target_0220c9b8
#define gAnySsid target_020ba8d0
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick();
extern "C" void SearchChannelAsync(void *bssid, void *ssid, int channel, int options);
extern "C" AcSearchWork *DWCi_AC_GetMemPtr(int);
extern "C" u8 gAnyBssid[], gAnySsid[];

/* Goes on with one of the three searches after a connection that failed. */
extern "C" void DWCi_AC_SearchReStart(int phase) {
  AcSearchWork *search = DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  switch (phase) {
  case AC_PHASE_SEARCH_AROUND:
    search->startTick = OS_GetTick();
    SearchChannelAsync(gAnyBssid, gAnySsid, search->channel, 0x200000);
    break;
  case AC_PHASE_SEARCH_DIFFER_CHANNEL: {
    search->startTick = OS_GetTick();
    int offset = search->targetNo * sizeof(AcBeacon);
    SearchChannelAsync(search->beacons[0].bssid + offset, search->beacons[0].ssid + offset,
                       ((AcSearchWork *)((u8 *)search + offset))->beacons[0].channel - 1, 0x300000);
    break;
  }
  case AC_PHASE_SEARCH_STEALTH:
    search->startTick = OS_GetTick();
    SearchChannelAsync(gAnyBssid, search->targets[search->targetNo].ssid, search->channel, 0x300000);
    break;
  }
}
