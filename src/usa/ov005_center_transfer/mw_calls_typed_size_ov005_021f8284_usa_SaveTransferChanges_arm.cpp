/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFriendRoster ov005_021f8284_usa_SaveTransferChanges
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define CopyWifiDataToSave target_02200088
#define WriteSaveAndWait target_0202c25c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31F8 target_02026428
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char gCenterFriendsChanged, gCenterUserDataChanged;
extern SaveManagerHigh gSaveManagerHigh;
extern SaveManager gSaveManager;
void CopyWifiDataToSave(CenterScene *), WriteSaveAndWait(SaveManager *);
int GetTransferContext_020263b8(), Transfer_GetByte31F8(int worker);
}

/* Writes the friend roster and the Wi-Fi user data to the card if anything
 * of them changed. */
extern "C" void SaveFriendRoster(CenterScene *scene) {
  int worker = GetTransferContext_020263b8();
  if (gCenterFriendsChanged || gCenterUserDataChanged || Transfer_GetByte31F8(worker)) {
    gCenterFriendsChanged = 0;
    gCenterUserDataChanged = 0;
    CopyWifiDataToSave(scene);
    gSaveManagerHigh.dirty = 1;
    if (gSaveManagerHigh.dirty)
      WriteSaveAndWait(&gSaveManager);
  }
}
