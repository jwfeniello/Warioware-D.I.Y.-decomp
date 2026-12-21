#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char gCenterFriendsChanged, gCenterUserDataChanged;
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
void CopyWifiDataToSave(CenterScene *), WriteSaveAndWait(SaveManager *);
int GetTransferHolder(), Transfer_IsUserDataDirty(int worker);
}

/* Writes the friend roster and the Wi-Fi user data to the card if anything
 * of them changed. */
extern "C" void SaveFriendRoster(CenterScene *scene) {
  int worker = GetTransferHolder();
  if (gCenterFriendsChanged || gCenterUserDataChanged || Transfer_IsUserDataDirty(worker)) {
    gCenterFriendsChanged = 0;
    gCenterUserDataChanged = 0;
    CopyWifiDataToSave(scene);
    gSaveManagerHigh.dirty = 1;
    if (gSaveManagerHigh.dirty)
      WriteSaveAndWait(&gSaveManager);
  }
}
