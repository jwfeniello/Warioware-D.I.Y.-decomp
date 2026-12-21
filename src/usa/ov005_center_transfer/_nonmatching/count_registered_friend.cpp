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
