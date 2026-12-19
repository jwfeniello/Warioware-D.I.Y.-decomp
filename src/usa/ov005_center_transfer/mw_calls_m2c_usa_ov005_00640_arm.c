/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveWifiUserData ov005_021fc5f8_usa_m2c
#define GetTransferHolder target_020263b8
#define gSaveManagerHigh target_021cad24
#define WriteSaveAndWait target_0202c25c
#define CopyFriendFlags target_021ffffc
#define CopyWifiDataToSave target_02200088
#define gSaveManager target_021a2d24
#define Transfer_IsUserDataDirty target_02026428
/* NAMES END */
#include "wwdiy/center_exchange.h"

 GetTransferHolder();
 WriteSaveAndWait();
 CopyFriendFlags();
 CopyWifiDataToSave();
extern int gSaveManager;
extern int gSaveManagerHigh;
int Transfer_IsUserDataDirty();            /* statusUserDataDirty */

/* Writes the Wi-Fi user data and the roster to the card if they changed or
 * `force` is set; the dialogue answers TRANSFER_EVENT_SAVE with it. Returns 2,
 * done. */
int SaveWifiUserData(CenterScene *scene, int force) {
    GetTransferHolder();
    CopyFriendFlags(scene);
    GetTransferHolder();
    if ((force != 0) || (Transfer_IsUserDataDirty() != 0)) {
        CopyWifiDataToSave(scene);
        ((SaveManagerHigh *) &gSaveManagerHigh)->dirty = 1U;
    }
    if (((SaveManagerHigh *) &gSaveManagerHigh)->dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
    }
    return 2;
}
