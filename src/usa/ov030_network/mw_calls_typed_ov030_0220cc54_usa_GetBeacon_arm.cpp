/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetBeacon ov030_0220cc54_usa_GetBeacon
#define CompareList target_0220ce54
#define DWCi_AC_GetMemPtr target_0220c9b8
#define DWCi_AC_SetStealthChannel target_0220e088
#define SortList target_0220d0e0
#define DWCi_AC_GetPhase target_0220ca70
#define CompareListDiff target_0220ced0
#define dwc_ac_wcm_AddList target_0220cf60
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" void *DWCi_AC_GetMemPtr(int);
extern "C" void DWCi_AC_SetStealthChannel(int), SortList(int, AcSearchWork *);
extern "C" int DWCi_AC_GetPhase(), CompareList(AcBeacon *, int, AcTarget *),
    CompareListDiff(AcBeacon *, AcSearchWork *), dwc_ac_wcm_AddList(int, AcBeacon *, int, AcSearchWork *);

/* Takes a beacon heard while searching: if it belongs to one of the access
 * points looked for, it joins the candidates, sorted by signal. */
extern "C" void DWCi_AC_GetBeacon(AcBeacon *beacon) {
  int type = -1;
  u8 channel;
  AcSearchWork *search = (AcSearchWork *)DWCi_AC_GetMemPtr(AC_MEM_SEARCH);
  ((AcControl *)DWCi_AC_GetMemPtr(AC_MEM_CONTROL))->foundAny = 1;
  switch (DWCi_AC_GetPhase()) {
  case AC_PHASE_SEARCH_AROUND:
    channel = ((u8 *)&search->channel)[0];
    if (!beacon->ssidLength || !beacon->ssid[0]) {
      DWCi_AC_SetStealthChannel(beacon->channel);
    } else if (beacon->ssidLength == 1 && beacon->ssid[0] == ' ') {
      DWCi_AC_SetStealthChannel(beacon->channel);
      type = CompareList(beacon, search->targetCount, search->targets);
    } else
      type = CompareList(beacon, search->targetCount, search->targets);
    break;
  case AC_PHASE_SEARCH_DIFFER_CHANNEL:
    channel = search->beacons[search->targetNo].channel - 1;
    type = CompareListDiff(beacon, search);
    if (type >= 0)
      (&search->candidates[0].rssi + 1)[search->targetNo * 4] |= 0x80;  /* .found = 1 */
    break;
  case AC_PHASE_SEARCH_STEALTH:
    channel = ((u8 *)&search->channel)[0];
    type = CompareList(beacon, 1, &search->targets[search->targetNo]);
    if (type >= 0)
      search->targets[search->targetNo].found = 1;
    break;
  default:
    return;
  }
  if (type >= 0)
    SortList(dwc_ac_wcm_AddList(type, beacon, channel, search), search);
}
