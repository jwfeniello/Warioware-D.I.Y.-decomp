/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchStart ov030_0220e204_usa_ghidra_dwarf_proto
#define OS_GetTick target_02094654_a0
#define gAnyBssid target_020ba8c8
#define gAnySsid target_020ba8d0
#define SearchChannelAsync target_0220e770_a4
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern u64 OS_GetTick(void);
extern u8 gAnyBssid[];
extern u8 gAnySsid[];
extern void SearchChannelAsync(u8 *, s32, s32, s32);

/* Begins the search for any access point at the first channel. */
u8 SearchStart(AcSearchWork *search)
{
  search->startTick = OS_GetTick();
  search->channel = 0;
  search->startTick = OS_GetTick();
  SearchChannelAsync(gAnyBssid,(s32)gAnySsid,search->channel,0x200000);
  return AC_PHASE_SEARCH_AROUND;
}
