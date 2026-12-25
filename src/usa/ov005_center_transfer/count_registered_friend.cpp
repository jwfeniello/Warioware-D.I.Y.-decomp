#include "wwdiy/center_exchange.h"
#include "wwdiy/save_access.h"

#define MAX_COUNTED_FRIENDS 9999
/* The medal for the first friend code. */
#define MEDAL_FIRST_FRIEND 107

extern "C" extern unsigned char gCenterFriendsChanged;

/* A friend was registered: marks the roster to be saved, counts the friend
 * for the D.I.Y. Data (at most 9999) and gives the medal of the first one. */
extern "C" void CountRegisteredFriend() {
  gCenterFriendsChanged = 1;
  ++gSaveManager.record.friendCodesRegistered;
  if (gSaveManager.record.friendCodesRegistered > MAX_COUNTED_FRIENDS)
    gSaveManager.record.friendCodesRegistered = MAX_COUNTED_FRIENDS;
  if (!gSaveManager.HasMedal(MEDAL_FIRST_FRIEND)) {
    gSaveManager.SetMedal(MEDAL_FIRST_FRIEND, 1);
    gSaveManager.SetDirty(1);
  }
}
