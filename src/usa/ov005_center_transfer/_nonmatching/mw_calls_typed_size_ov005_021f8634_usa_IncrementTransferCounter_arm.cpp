/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountRegisteredFriend ov005_021f8634_usa_IncrementTransferCounter
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
#define CountRegisteredFriend_bss_021a59f8 target_021a59f8
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* gSaveManager.record.friendCodesRegistered */
#define gFriendCodesRegistered CountRegisteredFriend_bss_021a59f8
/* medalState[107], the medal for the first friend code, seen from
 * gSaveRecord2000. */
#define MEDAL_FIRST_FRIEND (0x2c31 + 107 - SAVE_RECORD_2000)
extern "C" {
extern unsigned gFriendCodesRegistered;
extern unsigned char gCenterFriendsChanged, gSaveRecord2000[];
extern SaveManagerHigh gSaveManagerHigh;
}

/* A friend was registered: counts it for the D.I.Y. Data (at most 9999),
 * gives the medal of the first one, and marks the roster to be saved. */
extern "C" void CountRegisteredFriend() {
  ++gFriendCodesRegistered;
  if (gFriendCodesRegistered > 9999)
    gFriendCodesRegistered = 9999;
  gCenterFriendsChanged = 1;
  if (!gSaveRecord2000[MEDAL_FIRST_FRIEND]) {
    gSaveRecord2000[MEDAL_FIRST_FRIEND] = 1;
    gSaveManagerHigh.dirty = 1;
  }
}
