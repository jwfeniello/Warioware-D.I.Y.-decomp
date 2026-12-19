/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveWifiUserData ov005_021fc5f8_usa_m2c
#define GetTransferContext_020263b8 target_020263b8
#define gSaveManagerHigh target_021cad24
#define WriteSaveAndWait target_0202c25c
#define CopyFriendFlags target_021ffffc
#define CopyWifiDataToSave target_02200088
#define gSaveManager target_021a2d24
#define Transfer_GetByte31F8 target_02026428
/* NAMES END */
#include "wwdiy/center_exchange.h"

 GetTransferContext_020263b8();
 WriteSaveAndWait();
 CopyFriendFlags();
 CopyWifiDataToSave();
extern int gSaveManager;
extern int gSaveManagerHigh;
int Transfer_GetByte31F8();            /* statusUserDataDirty */

/* Writes the Wi-Fi user data and the roster to the card if they changed or
 * `force` is set; the dialogue answers TRANSFER_EVENT_SAVE with it. Returns 2,
 * done. */
int SaveWifiUserData(CenterScene *scene, int force) {
    GetTransferContext_020263b8();
    CopyFriendFlags(scene);
    GetTransferContext_020263b8();
    if ((force != 0) || (Transfer_GetByte31F8() != 0)) {
        CopyWifiDataToSave(scene);
        ((SaveManagerHigh *) &gSaveManagerHigh)->dirty = 1U;
    }
    if (((SaveManagerHigh *) &gSaveManagerHigh)->dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
    }
    return 2;
}
